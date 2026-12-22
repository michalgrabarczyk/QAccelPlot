//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Compares the image of a HeatmapSeries built by appending rows or columns with one given the kept cells at once.
//
#include "WindowPlacement.hpp"

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/effects/Colormap.hpp"
#include "QAccelPlot/effects/ColormapExtremes.hpp"
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QSet>
#include <QtTest/QtTest>

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kWidth = 300;
constexpr auto kHeight = 200;
constexpr auto kEpochSeconds = 1'789'032'600.0;

// A shown window with one heatmap, whose scene graph lives from frame to frame.
class HeatmapScene {
public:
    HeatmapScene()
    {
        window_.setColor(Qt::black);
        window_.resize(kWidth, kHeight);
        QAccelPlotTest::moveAwayFromCursor(window_);
        xAxis_.setOrientation(Qt::Horizontal);
        yAxis_.setOrientation(Qt::Vertical);
        heatmap_.setParentItem(window_.contentItem());
        heatmap_.setXAxis(&xAxis_);
        heatmap_.setYAxis(&yAxis_);
        heatmap_.setPlotRect({0, 0, kWidth, kHeight});
        heatmap_.colormap()->extremes()->setInvalidColor(Qt::magenta);
    }

    ~HeatmapScene()
    {
        heatmap_.setParentItem(nullptr);
    }

    HeatmapScene(const HeatmapScene&) = delete;
    HeatmapScene& operator=(const HeatmapScene&) = delete;

    bool show()
    {
        window_.show();
        return QTest::qWaitForWindowExposed(&window_);
    }

    void setView(const double xMin, const double xMax, const double yMin, const double yMax)
    {
        xAxis_.setViewportMin(xMin);
        xAxis_.setViewportMax(xMax);
        yAxis_.setViewportMin(yMin);
        yAxis_.setViewportMax(yMax);
    }

    // Shows exactly the grid.
    void fitGrid()
    {
        setView(heatmap_.xMin(), heatmap_.xMax(), heatmap_.yMin(), heatmap_.yMax());
    }

    HeatmapSeries& heatmap()
    {
        return heatmap_;
    }

    QImage render()
    {
        return window_.grabWindow();
    }

private:
    QQuickWindow window_;
    Axis xAxis_;
    Axis yAxis_;
    HeatmapSeries heatmap_;
};

// What a test streams: rows or columns, each of cellsEach cells, as floats or doubles.
struct Stream {
    bool rows;
    bool doubles;
    int cellsEach;
};

// Returns the value of a cell from its row or column number in the stream and its place in it.
double cellValue(const Stream& stream, const int number, const int place)
{
    if ((number + 3 * place) % 41 == 0) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    const auto value = std::sin(number * 1.7) + std::cos(place * 0.9 + number);
    // Floats could not tell these doubles apart.
    return stream.doubles ? 1e6 + value * 1e-3 : value;
}

// Appends the rows or columns with numbers from first on.
void append(HeatmapSeries& heatmap, const Stream& stream, const int first, const int count)
{
    auto values = std::vector<double>{};
    for (auto number = first; number < first + count; ++number) {
        for (auto place = 0; place < stream.cellsEach; ++place) {
            values.push_back(cellValue(stream, number, place));
        }
    }
    const auto floats = std::vector<float>(values.cbegin(), values.cend());
    if (stream.rows) {
        stream.doubles ? heatmap.appendRows(values, count) : heatmap.appendRowsF(floats, count);
    } else {
        stream.doubles ? heatmap.appendColumns(values, count) : heatmap.appendColumnsF(floats, count);
    }
}

// Gives heatmap the rows or columns with numbers [first, last) at once, between the edges of streamed.
void setAtOnce(HeatmapSeries& heatmap, const HeatmapSeries& streamed, const Stream& stream, const int first, const int last)
{
    const auto columns = stream.rows ? stream.cellsEach : last - first;
    const auto rows = stream.rows ? last - first : stream.cellsEach;
    auto values = std::vector<double>{};
    for (auto row = 0; row < rows; ++row) {
        for (auto column = 0; column < columns; ++column) {
            values.push_back(stream.rows ? cellValue(stream, first + row, column) : cellValue(stream, first + column, row));
        }
    }
    if (stream.doubles) {
        heatmap.setValues(std::move(values), columns, rows);
    } else {
        heatmap.setValuesF({values.cbegin(), values.cend()}, columns, rows);
    }
    heatmap.setXMin(streamed.xMin());
    heatmap.setXMax(streamed.xMax());
    heatmap.setYMin(streamed.yMin());
    heatmap.setYMax(streamed.yMax());
}

// Returns the smallest rectangle holding all pixels of image that have exactly color.
QRect colorBounds(const QImage& image, const QColor& color)
{
    auto bounds = QRect{};
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = 0; x < image.width(); ++x) {
            if (image.pixelColor(x, y) == color) {
                bounds |= QRect{x, y, 1, 1};
            }
        }
    }
    return bounds;
}

int colorCount(const QImage& image)
{
    auto colors = QSet<QRgb>{};
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = 0; x < image.width(); ++x) {
            colors.insert(image.pixel(x, y));
        }
    }
    return static_cast<int>(colors.size());
}

void addStreamRows()
{
    QTest::addColumn<bool>("rows");
    QTest::addColumn<bool>("doubles");
    QTest::newRow("rows, floats") << true << false;
    QTest::newRow("rows, doubles") << true << true;
    QTest::newRow("columns, floats") << false << false;
    QTest::newRow("columns, doubles") << false << true;
}

} // namespace

class HeatmapAppendRenderingTest : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void streamedGridLooksLikeOneSetAtOnce_data();
    void streamedGridLooksLikeOneSetAtOnce();
    void otherChangesBetweenAppendsKeepTheImage_data();
    void otherChangesBetweenAppendsKeepTheImage();
    void selectionStaysOnItsCells_data();
    void selectionStaysOnItsCells();
    void cellsStaySharpAtEpochTimestamps();
};

void HeatmapAppendRenderingTest::initTestCase()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
}

void HeatmapAppendRenderingTest::streamedGridLooksLikeOneSetAtOnce_data()
{
    addStreamRows();
}

// Growing in small and large steps, then several times around the ring, with some frames skipped.
void HeatmapAppendRenderingTest::streamedGridLooksLikeOneSetAtOnce()
{
    constexpr auto kCapacity = 40;
    // Not a divisor of the texture width, so rows and columns of the heatmap cross the borders of texture rows.
    constexpr auto kCellsEach = 700;
    QFETCH(const bool, rows);
    QFETCH(const bool, doubles);
    const auto stream = Stream{rows, doubles, kCellsEach};
    auto streamed = HeatmapScene{};
    auto reference = HeatmapScene{};
    streamed.heatmap().setCapacity(kCapacity);
    streamed.heatmap().setCellSpan(0.05);
    QVERIFY(streamed.show());
    QVERIFY(reference.show());

    auto total = 0;
    for (const auto count : {1, 2, 4, 9, 1, 20, 3, 1, 1, 7, 30, 39, 40, 5, 90, 6, 1}) {
        append(streamed.heatmap(), stream, total, count);
        total += count;
        if (count == 4 || count == 30) {
            continue;
        }
        setAtOnce(reference.heatmap(), streamed.heatmap(), stream, std::max(total - kCapacity, 0), total);
        streamed.fitGrid();
        reference.fitGrid();
        const auto image = streamed.render();
        QVERIFY(colorCount(image) > 50);
        QVERIFY2(image == reference.render(), qPrintable(QStringLiteral("after %1").arg(total)));
    }
}

void HeatmapAppendRenderingTest::otherChangesBetweenAppendsKeepTheImage_data()
{
    addStreamRows();
}

void HeatmapAppendRenderingTest::otherChangesBetweenAppendsKeepTheImage()
{
    QFETCH(const bool, rows);
    QFETCH(const bool, doubles);
    const auto stream = Stream{rows, doubles, 30};
    auto streamed = HeatmapScene{};
    auto reference = HeatmapScene{};
    auto& heatmap = streamed.heatmap();
    QVERIFY(streamed.show());
    QVERIFY(reference.show());
    auto total = 0;
    const auto appendAndCompare = [&](const int count, const int kept) {
        append(heatmap, stream, total, count);
        total += count;
        setAtOnce(reference.heatmap(), heatmap, stream, total - kept, total);
        streamed.fitGrid();
        reference.fitGrid();
        return streamed.render() == reference.render();
    };

    heatmap.setCapacity(10);
    QVERIFY(appendAndCompare(13, 10));
    QVERIFY(appendAndCompare(4, 10));
    heatmap.setCapacity(25);
    QVERIFY(appendAndCompare(3, 13));
    QVERIFY(appendAndCompare(20, 25));
    heatmap.setCapacity(7);
    QVERIFY(appendAndCompare(2, 7));

    heatmap.setVisible(false);
    append(heatmap, stream, total, 2);
    total += 2;
    (void)streamed.render();
    heatmap.setVisible(true);
    QVERIFY(appendAndCompare(1, 7));

    // Without cells, nothing is drawn and the texture is gone.
    heatmap.clearData();
    QCOMPARE(colorCount(streamed.render()), 1);
    QVERIFY(appendAndCompare(3, 3));
    QVERIFY(appendAndCompare(6, 7));

    // Values set in between are stored row by row again.
    setAtOnce(heatmap, reference.heatmap(), stream, total - 5, total);
    QVERIFY(appendAndCompare(1, 6));
    QVERIFY(appendAndCompare(4, 7));
}

void HeatmapAppendRenderingTest::selectionStaysOnItsCells_data()
{
    addStreamRows();
}

// A cell selected after the ring wrapped is drawn at its new place after every append, until it is dropped.
void HeatmapAppendRenderingTest::selectionStaysOnItsCells()
{
    constexpr auto kCapacity = 10;
    constexpr auto kCellsEach = 20;
    constexpr auto kPlace = 7;
    constexpr auto kAcross = 300 / kCellsEach;
    const auto selectedColor = QColor{Qt::red};
    QFETCH(const bool, rows);
    QFETCH(const bool, doubles);
    const auto stream = Stream{rows, doubles, kCellsEach};
    auto scene = HeatmapScene{};
    auto selection = HeatmapCellSelection{};
    selection.setFillColor(selectedColor);
    selection.border()->setWidth(0.0);
    selection.setSeries(&scene.heatmap());
    scene.heatmap().setCapacity(kCapacity);
    QVERIFY(scene.show());
    auto total = 0;
    for (const auto count : {8, 5}) {
        append(scene.heatmap(), stream, total, count);
        total += count;
        (void)scene.render();
    }

    auto number = kCapacity - 1;
    rows ? selection.select(number, kPlace) : selection.select(kPlace, number);
    for (const auto count : {0, 1, 3, 1, 4, 1}) {
        if (count > 0) {
            append(scene.heatmap(), stream, total, count);
            total += count;
            number -= count;
        }
        scene.fitGrid();
        // Row 0 is at the bottom.
        constexpr auto kColumnWidth = kWidth / kCapacity;
        constexpr auto kRowHeight = kHeight / kCapacity;
        constexpr auto kPlaceHeight = kHeight / kCellsEach;
        const auto expected = number < 0 ? QRect{}
            : rows                       ? QRect{kPlace * kAcross, kHeight - (number + 1) * kRowHeight, kAcross, kRowHeight}
                                         : QRect{number * kColumnWidth, kHeight - (kPlace + 1) * kPlaceHeight, kColumnWidth, kPlaceHeight};
        QCOMPARE(colorBounds(scene.render(), selectedColor), expected);
    }
    QCOMPARE(selection.count(), 0);
}

// Columns of 1 ms at an epoch time in seconds, a million of them after the start.
void HeatmapAppendRenderingTest::cellsStaySharpAtEpochTimestamps()
{
    constexpr auto kColumns = 30;
    constexpr auto kAppended = 1'000'000;
    constexpr auto kCellSpan = 1e-3;
    auto scene = HeatmapScene{};
    auto& heatmap = scene.heatmap();
    heatmap.setCapacity(kColumns);
    heatmap.setCellSpan(kCellSpan);
    heatmap.setXMin(kEpochSeconds);
    heatmap.colormap()->setPreset(Colormap::Preset::Grayscale);
    QVERIFY(scene.show());
    // White and black columns take turns, so that any shift shows.
    auto values = std::vector<float>(kAppended);
    for (auto i = std::size_t{0}; i < values.size(); i += 2) {
        values[i] = 1.0F;
    }
    heatmap.appendColumnsF(values, kAppended);

    // The timestamps give the viewport, not the edges of the grid.
    const auto end = kEpochSeconds + kAppended * kCellSpan;
    scene.setView(end - kColumns * kCellSpan, end, 0.0, 1.0);
    const auto image = scene.render();
    constexpr auto kCellPixels = kWidth / kColumns;
    for (auto column = 0; column < kColumns; ++column) {
        const auto expected = column % 2 == 0 ? QColor{Qt::white} : QColor{Qt::black};
        // One pixel inside either border of the cell.
        QCOMPARE(image.pixelColor(column * kCellPixels + 1, kHeight / 2), expected);
        QCOMPARE(image.pixelColor((column + 1) * kCellPixels - 2, kHeight / 2), expected);
    }
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel lookups use logical coordinates, so render one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::HeatmapAppendRenderingTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_heatmap_append_rendering.moc"
