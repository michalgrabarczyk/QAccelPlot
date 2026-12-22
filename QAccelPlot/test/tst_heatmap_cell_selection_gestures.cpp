//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/inspection/HeatmapCellSelection.hpp"
#include "QAccelPlot/series/HeatmapSeries.hpp"

#include <QGuiApplication>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSignalSpy>
#include <QtTest/QtTest>

#include <cmath>
#include <memory>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

using Cells = std::vector<std::pair<int, int>>;

// Returns the selected cells as (row, column) pairs.
Cells selectedCells(const HeatmapCellSelection& selection)
{
    auto cells = Cells{};
    for (const auto& cell : selection.selectedCells()) {
        const auto fields = cell.toMap();
        cells.emplace_back(fields.value(QStringLiteral("row")).toInt(), fields.value(QStringLiteral("column")).toInt());
    }
    return cells;
}

// A heatmap of 4 columns by 3 rows on the grid [0, 4] x [0, 3], in a viewport of [-1, 5] x [-1, 4], with a cell
// selection attached, in a hidden window with rectangle zoom enabled. Row r spans y in [r, r + 1] and column c spans x in [c, c + 1].
struct SelectionWindow {
    QQmlEngine engine;
    QQuickWindow window;
    std::unique_ptr<QQuickItem> root;
    HeatmapSeries* heatmap{nullptr};
    HeatmapCellSelection* selection{nullptr};
    Axis* xAxis{nullptr};
    Axis* yAxis{nullptr};
    // Empty unless creating or showing the plot failed.
    QString error;

    SelectionWindow()
        : error{show()}
    {
    }

    /// Creates and shows the plot, and returns an error message on failure.
    QString show()
    {
        auto component = QQmlComponent{&engine};
        component.setData(R"(
            import QtQuick
            import QAccelPlot as QAccelPlot

            QAccelPlot.Plot {
                id: plot
                width: 400
                height: 300
                legendVisible: false
                rectangleZoom.enabled: true
                xAxis: QAccelPlot.Axis { objectName: "xAxis"; viewportMin: -1; viewportMax: 5 }
                yAxis: QAccelPlot.Axis { objectName: "yAxis"; viewportMin: -1; viewportMax: 4 }
                QAccelPlot.HeatmapSeries {
                    id: heatmap
                    objectName: "heatmap"
                    xAxis: plot.xAxis
                    yAxis: plot.yAxis
                    xMin: 0
                    xMax: 4
                    yMin: 0
                    yMax: 3
                }
                QAccelPlot.HeatmapCellSelection {
                    objectName: "selection"
                    series: heatmap
                }
            }
        )",
            QUrl{});
        root.reset(qobject_cast<QQuickItem*>(component.create()));
        if (!root) {
            return component.errorString();
        }
        heatmap = root->findChild<HeatmapSeries*>(QStringLiteral("heatmap"));
        selection = root->findChild<HeatmapCellSelection*>(QStringLiteral("selection"));
        xAxis = root->findChild<Axis*>(QStringLiteral("xAxis"));
        yAxis = root->findChild<Axis*>(QStringLiteral("yAxis"));
        if (!heatmap || !selection || !xAxis || !yAxis) {
            return QStringLiteral("missing object");
        }
        heatmap->setValuesF(std::vector<float>(12, 1.0f), 4, 3);

        window.resize(400, 300);
        root->setParentItem(window.contentItem());
        // The window stays hidden, so the real cursor and other windows can't interfere; grabbing it lays out the
        // plot.
        if (window.grabWindow().isNull()) {
            return QStringLiteral("window not rendered");
        }
        return {};
    }

    /// Returns the window position of the data point (\a x, \a y).
    QPoint at(const qreal x, const qreal y) const
    {
        const auto local = QPointF{xAxis->coordToPixel(x, heatmap->width()), yAxis->coordToPixel(y, heatmap->height())};
        return heatmap->mapToScene(local).toPoint();
    }

    /// Returns the window position of the center of the cell at \a row and \a column.
    QPoint cell(const int row, const int column) const
    {
        return at(column + 0.5, row + 0.5);
    }

    void click(const QPoint& position, const Qt::KeyboardModifiers modifiers = Qt::NoModifier, const Qt::MouseButton button = Qt::LeftButton)
    {
        QTest::mouseClick(&window, button, modifiers, position);
    }

    /// Returns the color drawn at the window position \a position.
    QColor pixel(const QPoint& position)
    {
        return window.grabWindow().pixelColor(position);
    }

    /// Presses at \a first, moves to each of \a path, and releases at the last position.
    void drag(const QPoint& first, const std::vector<QPoint>& path, const Qt::KeyboardModifiers modifiers = Qt::ShiftModifier)
    {
        QTest::mousePress(&window, Qt::LeftButton, modifiers, first);
        for (const auto& position : path) {
            mouseMove(position, modifiers);
        }
        QTest::mouseRelease(&window, Qt::LeftButton, modifiers, path.empty() ? first : path.back());
    }

    /// Moves the mouse to \a position with the left button held.
    void mouseMove(const QPoint& position, const Qt::KeyboardModifiers modifiers = Qt::ShiftModifier)
    {
        // QTest::mouseMove() reports no buttons, so send the move directly.
        auto event = QMouseEvent{QEvent::MouseMove, position, window.mapToGlobal(QPointF{position}), Qt::NoButton, Qt::LeftButton, modifiers};
        QCoreApplication::sendEvent(&window, &event);
    }
};

} // namespace

#define REQUIRE_WINDOW(rig)                                                                                                                                    \
    do {                                                                                                                                                       \
        if (!(rig).error.isEmpty()) {                                                                                                                          \
            QSKIP(qPrintable((rig).error));                                                                                                                    \
        }                                                                                                                                                      \
    } while (false)

class HeatmapCellSelectionGesturesTest : public QObject {
    Q_OBJECT

private slots:
    void clickReplacesTheSelectionWithTheCell();
    void clickOutsideTheGridClearsTheSelection();
    void clickOnTheSoleSelectedCellClearsTheSelection();
    void plainDragPansAndKeepsTheSelection();
    void toggleClickAddsAndRemovesACellWithoutZooming();
    void controlDragStillZooms();
    void dragPreviewsTheBlockAndCommitsItOnRelease();
    void dragWithToggleModifiersAddsTheBlock();
    void dragFromOutsideTheGridClampsToTheGrid();
    void disablingCancelsADragAndKeepsTheSelection();
    void disabledSelectionIgnoresClicks();
    void buttonIsConfigurable();
    void modifiersAreConfigurable();
    void reversedAxisMapsClicksToCells();
    void logSpacingMapsClicksToCells();
    void logSpacingDragOnALinearAxisClampsPastZero();
    void dragOnALogAxisSelectsTheBlock();
    void appendingKeepsTheAnchorOfADrag();
    void droppingTheAnchorCancelsADrag();
    void destroyingTheSeriesEndsADrag();
};

void HeatmapCellSelectionGesturesTest::clickReplacesTheSelectionWithTheCell()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.click(rig.cell(1, 2));
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 2}}));
    rig.click(rig.cell(0, 3));
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 3}}));
    QCOMPARE(changes.count(), 2);
}

void HeatmapCellSelectionGesturesTest::clickOutsideTheGridClearsTheSelection()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->select(0, 0);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.click(rig.at(-0.5, -0.5));
    QCOMPARE(rig.selection->count(), 0);
    QCOMPARE(changes.count(), 1);
}

void HeatmapCellSelectionGesturesTest::clickOnTheSoleSelectedCellClearsTheSelection()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->selectBlock(0, 0, 1, 1);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};

    // A selected cell of a larger selection becomes the whole selection.
    rig.click(rig.cell(1, 1));
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 1}}));
    rig.click(rig.cell(1, 1));
    QCOMPARE(rig.selection->count(), 0);
    QCOMPARE(changes.count(), 2);
}

void HeatmapCellSelectionGesturesTest::plainDragPansAndKeepsTheSelection()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->select(1, 1);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};
    const auto viewportMin = rig.xAxis->viewportMin();

    const auto start = rig.cell(1, 2);
    rig.drag(start, {start + QPoint{20, 0}, start + QPoint{40, 0}}, Qt::NoModifier);
    QVERIFY(rig.xAxis->viewportMin() < viewportMin);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 1}}));
    QCOMPARE(changes.count(), 0);
}

void HeatmapCellSelectionGesturesTest::toggleClickAddsAndRemovesACellWithoutZooming()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.click(rig.cell(0, 0));
    rig.click(rig.cell(2, 3), Qt::ControlModifier);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 0}, {2, 3}}));
    rig.click(rig.cell(0, 0), Qt::ControlModifier);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{2, 3}}));
    QCOMPARE(changes.count(), 3);
    QCOMPARE(rig.xAxis->viewportMin(), -1.0);
    QCOMPARE(rig.xAxis->viewportMax(), 5.0);
    QCOMPARE(rig.yAxis->viewportMin(), -1.0);
    QCOMPARE(rig.yAxis->viewportMax(), 4.0);
}

void HeatmapCellSelectionGesturesTest::controlDragStillZooms()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.drag(rig.cell(0, 0), {rig.cell(1, 1), rig.cell(2, 3)}, Qt::ControlModifier);
    QVERIFY(rig.xAxis->viewportMin() > -1.0);
    QVERIFY(rig.xAxis->viewportMax() < 5.0);
    QCOMPARE(rig.selection->count(), 0);
    QCOMPARE(changes.count(), 0);
}

void HeatmapCellSelectionGesturesTest::dragPreviewsTheBlockAndCommitsItOnRelease()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->select(0, 3);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};
    auto selecting = QSignalSpy{rig.selection, &HeatmapCellSelection::selectingChanged};
    const auto unselected = rig.pixel(rig.cell(1, 1));
    const auto selected = rig.pixel(rig.cell(0, 3));
    QVERIFY(selected != unselected);

    QTest::mousePress(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(0, 1));
    rig.mouseMove(rig.cell(2, 2));
    QVERIFY(rig.selection->selecting());
    QCOMPARE(selecting.count(), 1);
    QCOMPARE(changes.count(), 0);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 3}}));
    // The preview replaces the selection.
    QCOMPARE(rig.pixel(rig.cell(1, 1)), selected);
    QCOMPARE(rig.pixel(rig.cell(0, 3)), unselected);

    QTest::mouseRelease(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(2, 2));
    QVERIFY(!rig.selection->selecting());
    QCOMPARE(selecting.count(), 2);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 1}, {0, 2}, {1, 1}, {1, 2}, {2, 1}, {2, 2}}));
    QCOMPARE(changes.count(), 1);
    QCOMPARE(rig.xAxis->viewportMin(), -1.0);
}

void HeatmapCellSelectionGesturesTest::dragWithToggleModifiersAddsTheBlock()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->select(0, 3);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};

    rig.drag(rig.cell(2, 1), {rig.cell(1, 0)}, Qt::ShiftModifier | Qt::ControlModifier);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 3}, {1, 0}, {1, 1}, {2, 0}, {2, 1}}));
    QCOMPARE(changes.count(), 1);
}

void HeatmapCellSelectionGesturesTest::dragFromOutsideTheGridClampsToTheGrid()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);

    rig.drag(rig.at(-0.5, -0.5), {rig.cell(1, 0), rig.at(0.5, 3.5)});
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 0}, {1, 0}, {2, 0}}));
}

void HeatmapCellSelectionGesturesTest::disablingCancelsADragAndKeepsTheSelection()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->select(2, 3);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};
    auto selecting = QSignalSpy{rig.selection, &HeatmapCellSelection::selectingChanged};

    QTest::mousePress(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(0, 0));
    rig.mouseMove(rig.cell(1, 1));
    rig.selection->setEnabled(false);
    QVERIFY(!rig.selection->selecting());
    QCOMPARE(selecting.count(), 2);
    rig.mouseMove(rig.cell(2, 2));
    QTest::mouseRelease(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(2, 2));
    QCOMPARE(selectedCells(*rig.selection), (Cells{{2, 3}}));
    QCOMPARE(changes.count(), 0);
}

void HeatmapCellSelectionGesturesTest::disabledSelectionIgnoresClicks()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->setEnabled(false);

    rig.click(rig.cell(1, 1));
    rig.drag(rig.cell(0, 0), {rig.cell(1, 1)});
    QCOMPARE(rig.selection->count(), 0);
}

void HeatmapCellSelectionGesturesTest::buttonIsConfigurable()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->setButton(Qt::RightButton);

    rig.click(rig.cell(1, 1));
    QCOMPARE(rig.selection->count(), 0);
    rig.click(rig.cell(1, 1), Qt::NoModifier, Qt::RightButton);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 1}}));
    rig.click(rig.cell(2, 2), Qt::ControlModifier, Qt::RightButton);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 1}, {2, 2}}));
}

void HeatmapCellSelectionGesturesTest::modifiersAreConfigurable()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->setToggleModifiers(Qt::AltModifier);
    rig.selection->setDragModifiers(Qt::ControlModifier | Qt::ShiftModifier);

    rig.click(rig.cell(0, 0));
    rig.click(rig.cell(1, 1), Qt::AltModifier);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 0}, {1, 1}}));
    rig.drag(rig.cell(2, 2), {rig.cell(2, 3)}, Qt::ControlModifier | Qt::ShiftModifier);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{2, 2}, {2, 3}}));
    rig.drag(rig.cell(0, 2), {rig.cell(0, 3)}, Qt::ControlModifier | Qt::ShiftModifier | Qt::AltModifier);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 2}, {0, 3}, {2, 2}, {2, 3}}));
}

void HeatmapCellSelectionGesturesTest::reversedAxisMapsClicksToCells()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.xAxis->setViewportRange(5.0, -1.0);
    QVERIFY(rig.cell(0, 0).x() > rig.cell(0, 3).x());

    rig.click(rig.cell(2, 0));
    QCOMPARE(selectedCells(*rig.selection), (Cells{{2, 0}}));
}

void HeatmapCellSelectionGesturesTest::logSpacingMapsClicksToCells()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    // Column c spans [10^c, 10^(c + 1)].
    rig.heatmap->setXMin(1.0);
    rig.heatmap->setXMax(10000.0);
    rig.heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    rig.xAxis->setLogScale(true);
    rig.xAxis->setViewportRange(0.5, 20000.0);

    rig.click(rig.at(std::pow(10.0, 2.5), 1.5));
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 2}}));
}

void HeatmapCellSelectionGesturesTest::logSpacingDragOnALinearAxisClampsPastZero()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    // Column c spans [10^c, 10^(c + 1)] on a linear axis that also shows x <= 0.
    rig.heatmap->setXMin(1.0);
    rig.heatmap->setXMax(10000.0);
    rig.heatmap->setXSpacing(HeatmapSeries::Spacing::Log);
    rig.xAxis->setViewportRange(-2000.0, 12000.0);

    rig.drag(rig.at(5000.0, 1.5), {rig.at(-1000.0, 1.5)});
    QCOMPARE(selectedCells(*rig.selection), (Cells{{1, 0}, {1, 1}, {1, 2}, {1, 3}}));

    rig.drag(rig.at(-1000.0, 0.5), {rig.at(500.0, 2.5)});
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 0}, {0, 1}, {0, 2}, {1, 0}, {1, 1}, {1, 2}, {2, 0}, {2, 1}, {2, 2}}));
}

void HeatmapCellSelectionGesturesTest::dragOnALogAxisSelectsTheBlock()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    // Column c spans [c + 1, c + 2].
    rig.heatmap->setXMin(1.0);
    rig.heatmap->setXMax(5.0);
    rig.xAxis->setLogScale(true);
    rig.xAxis->setViewportRange(0.5, 10.0);

    rig.drag(rig.at(2.5, 0.5), {rig.at(4.5, 1.5)});
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 1}, {0, 2}, {0, 3}, {1, 1}, {1, 2}, {1, 3}}));

    rig.drag(rig.at(2.5, 1.5), {rig.at(0.7, 0.5)});
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 0}, {0, 1}, {1, 0}, {1, 1}}));
}

void HeatmapCellSelectionGesturesTest::appendingKeepsTheAnchorOfADrag()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.selection->setFillColor(Qt::red);
    auto changes = QSignalSpy{rig.selection, &HeatmapCellSelection::selectionChanged};
    auto selecting = QSignalSpy{rig.selection, &HeatmapCellSelection::selectingChanged};

    // The cells stay at their position on screen while their rows are renumbered.
    QTest::mousePress(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(1, 1));
    rig.heatmap->appendRowsF(std::vector<float>(4, 1.0f), 1);
    QVERIFY(rig.selection->selecting());
    rig.heatmap->setCapacity(4);
    rig.heatmap->appendRowsF(std::vector<float>(4, 1.0f), 1);
    QVERIFY(rig.selection->selecting());
    QCOMPARE(rig.pixel(rig.cell(1, 1)), QColor{Qt::red});
    QVERIFY(rig.pixel(rig.cell(2, 1)) != QColor{Qt::red});
    QCOMPARE(changes.count(), 0);

    const auto end = rig.cell(2, 2);
    rig.mouseMove(end);
    QTest::mouseRelease(&rig.window, Qt::LeftButton, Qt::ShiftModifier, end);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{0, 1}, {0, 2}, {1, 1}, {1, 2}}));
    QCOMPARE(changes.count(), 1);
    QCOMPARE(selecting.count(), 2);
}

void HeatmapCellSelectionGesturesTest::droppingTheAnchorCancelsADrag()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    rig.heatmap->setCapacity(4);
    rig.selection->select(2, 3);
    auto selecting = QSignalSpy{rig.selection, &HeatmapCellSelection::selectingChanged};

    const auto end = rig.cell(1, 2);
    QTest::mousePress(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(1, 0));
    rig.mouseMove(end);
    rig.heatmap->appendColumnsF(std::vector<float>(3, 1.0f), 1);
    QVERIFY(!rig.selection->selecting());
    QCOMPARE(selecting.count(), 2);
    QTest::mouseRelease(&rig.window, Qt::LeftButton, Qt::ShiftModifier, end);
    QCOMPARE(selectedCells(*rig.selection), (Cells{{2, 2}}));
}

void HeatmapCellSelectionGesturesTest::destroyingTheSeriesEndsADrag()
{
    auto rig = SelectionWindow{};
    REQUIRE_WINDOW(rig);
    auto selecting = QSignalSpy{rig.selection, &HeatmapCellSelection::selectingChanged};

    const auto end = rig.cell(1, 1);
    QTest::mousePress(&rig.window, Qt::LeftButton, Qt::ShiftModifier, rig.cell(0, 0));
    rig.mouseMove(end);
    QVERIFY(rig.selection->selecting());
    delete rig.heatmap;
    QVERIFY(!rig.selection->selecting());
    QCOMPARE(selecting.count(), 2);
    QCOMPARE(rig.selection->series(), nullptr);
    QCOMPARE(rig.selection->count(), 0);
    QTest::mouseRelease(&rig.window, Qt::LeftButton, Qt::ShiftModifier, end);
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    // Pixel positions are logical, so map one device pixel per logical pixel.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::HeatmapCellSelectionGesturesTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_heatmap_cell_selection_gestures.moc"
