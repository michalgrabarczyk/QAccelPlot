//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/materials/DataTexture.hpp"
#include "QAccelPlot/materials/internal/DataTextureLayout.hpp"
#include "QAccelPlot/materials/internal/DataTextureUpload.hpp"
#include "QAccelPlot/materials/internal/DataTextureUploadTotals.hpp"
#include "QAccelPlot/series/CandlestickSeries.hpp"
#include "QAccelPlot/series/ErrorBarSeries.hpp"
#include "QAccelPlot/series/PointCloud.hpp"

#include <QGuiApplication>
#include <QImage>
#include <QQuickItem>
#include <QQuickWindow>
#include <QSGNode>
#include <QSGRendererInterface>
#include <QSGSimpleTextureNode>
#include <QtTest/QtTest>

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <functional>
#include <utility>
#include <vector>

namespace QAccelPlot {

namespace {

// Set as QACCELPLOT_MAX_TEXTURE_SIZE in main(): the minimum OpenGL ES 3.0 guarantees.
constexpr auto kTextureLimit = 2048;
constexpr auto kSize = 100;
constexpr auto kFirstUploadFloats = 5000;
constexpr auto kSecondUploadFloats = 9000;

struct UploadNode : QSGNode {
    DataTexture texture;
};

// Uploads twice in one sync, so the second upload takes the in-place path.
class UploadProbe : public QQuickItem {
public:
    UploadProbe()
    {
        setFlag(ItemHasContents);
        setSize({kSize, kSize});
    }

    QSize firstSize;
    QSize secondSize;

protected:
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) override
    {
        auto* node = oldNode ? static_cast<UploadNode*>(oldNode) : new UploadNode;
        const auto data = std::vector<float>(kSecondUploadFloats, 1.0f);
        node->texture.upload(window(), data.data(), kFirstUploadFloats);
        firstSize = node->texture.texture()->textureSize();
        node->texture.upload(window(), data.data(), kSecondUploadFloats);
        secondSize = node->texture.texture()->textureSize();
        return node;
    }
};

constexpr auto kRed = std::uint32_t{0xFF0000FF};
constexpr auto kGreen = std::uint32_t{0xFF00FF00};

// Floats whose bytes are the RGBA \a color, so that drawing the data texture as an image shows it.
std::vector<float> colorFloats(const std::uint32_t color, const int count)
{
    auto value = 0.0f;
    std::memcpy(&value, &color, sizeof(value));
    return std::vector<float>(static_cast<std::size_t>(count), value);
}

struct TextureImageNode : QSGSimpleTextureNode {
    DataTexture data;
};

// Draws the first kSize texels of the first kSize rows of a data texture, one texel per pixel.
class TextureImage : public QQuickItem {
public:
    using Update = std::function<void(DataTexture&, QQuickWindow*)>;

    explicit TextureImage(QQuickWindow& window)
    {
        setFlag(ItemHasContents);
        setSize({kSize, kSize});
        setParentItem(window.contentItem());
    }

    // Applies \a change to the data texture in the next frame.
    void change(Update change)
    {
        change_ = std::move(change);
        update();
    }

protected:
    QSGNode* updatePaintNode(QSGNode* oldNode, UpdatePaintNodeData*) override
    {
        auto* node = oldNode ? static_cast<TextureImageNode*>(oldNode) : new TextureImageNode;
        change_(node->data, window());
        node->setTexture(node->data.texture());
        node->setFiltering(QSGTexture::Nearest);
        node->setSourceRect(0, 0, kSize, kSize);
        node->setRect(0, 0, kSize, kSize);
        node->markDirty(QSGNode::DirtyMaterial);
        return node;
    }

private:
    Update change_;
};

// The rows of \a image whose first pixel is green.
std::vector<int> greenRows(const QImage& image)
{
    auto rows = std::vector<int>{};
    for (auto y = 0; y < image.height(); ++y) {
        if (image.pixelColor(0, y) == QColor{0, 255, 0}) {
            rows.push_back(y);
        }
    }
    return rows;
}

// Whether \a series draws its last record, the only one in view, in a hidden window.
bool drawsLastRecord(PlotSeries& series, std::vector<float>&& data, const int count)
{
    auto window = QQuickWindow{};
    window.setColor(Qt::black);
    window.resize(kSize, kSize);
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    series.setParentItem(window.contentItem());
    series.setXAxis(&xAxis);
    series.setYAxis(&yAxis);
    series.setPlotRect({0, 0, kSize, kSize});
    series.setDataF(std::move(data), count);
    const auto image = window.grabWindow();
    series.setParentItem(nullptr);
    return qGray(image.pixel(kSize / 2, kSize / 2)) > 200;
}

// \a count records of \a stride floats: all left of the view except a last one given by \a last.
std::vector<float> recordsEndingWith(const int count, const int stride, const std::vector<float>& last)
{
    auto data = std::vector<float>(static_cast<size_t>(count - 1) * stride, 0.5f);
    for (auto index = 0; index < count - 1; ++index) {
        data[static_cast<size_t>(index) * stride] = static_cast<float>(index - 2 * count);
    }
    data.insert(data.end(), last.begin(), last.end());
    return data;
}

} // namespace

class DataTextureLimitTest : public QObject {
    Q_OBJECT

private slots:
    void capacityFitsTextureLimit_data();
    void capacityFitsTextureLimit();
    void uploadFitsTextureLimit();
    void recordsPastFirstRowsAreDrawn();
    void writeUploadsTheRowsItTouches();
    void writeOutsideTheTextureIsRefused();
};

void DataTextureLimitTest::capacityFitsTextureLimit_data()
{
    QTest::addColumn<int>("limit");
    QTest::addColumn<qint64>("floats");

    QTest::newRow("OpenGL ES 3.0 minimum") << 2048 << qint64{2048} * 2048;
    QTest::newRow("Vulkan minimum") << 4096 << qint64{4096} * 4096;
    QTest::newRow("full row width") << 8192 << qint64{8192} * 8192;
    QTest::newRow("rows beyond the row width") << 16384 << qint64{8192} * 16384;
}

void DataTextureLimitTest::capacityFitsTextureLimit()
{
    QFETCH(const int, limit);
    QFETCH(const qint64, floats);

    QCOMPARE(Internal::dataTextureItemCapacity(limit, 1), floats);
    QCOMPARE(Internal::dataTextureItemCapacity(limit, 4), floats / 4);
}

void DataTextureLimitTest::uploadFitsTextureLimit()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Data textures require a hardware scene graph backend");
    }
    window.resize(kSize, kSize);
    auto probe = UploadProbe{};
    probe.setParentItem(window.contentItem());

    window.grabWindow();

    QCOMPARE(probe.firstSize, QSize(kTextureLimit, 3));
    QCOMPARE(probe.secondSize, QSize(kTextureLimit, 5));
    probe.setParentItem(nullptr);
}

void DataTextureLimitTest::recordsPastFirstRowsAreDrawn()
{
    if (QQuickWindow{}.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Custom materials require a hardware scene graph backend");
    }
    constexpr auto kCount = 3000;

    auto cloud = PointCloud{};
    cloud.setColor(Qt::white);
    QVERIFY(drawsLastRecord(cloud, recordsEndingWith(kCount, 2, {0.5f, 0.5f}), kCount));

    auto errorBars = ErrorBarSeries{};
    errorBars.setColor(Qt::white);
    errorBars.setLineWidth(6.0);
    QVERIFY(drawsLastRecord(errorBars, recordsEndingWith(kCount, 4, {0.5f, 0.5f, 0.2f, 0.8f}), kCount));

    auto candles = CandlestickSeries{};
    candles.setUpColor(Qt::white);
    candles.setCandleWidth(0.4);
    QVERIFY(drawsLastRecord(candles, recordsEndingWith(kCount, 5, {0.5f, 0.3f, 0.8f, 0.2f, 0.7f}), kCount));
}

void DataTextureLimitTest::writeUploadsTheRowsItTouches()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Data textures require a hardware scene graph backend");
    }
    if (!Internal::partialDataTextureUploads()) {
        QSKIP("Partial uploads require the private Qt API");
    }
    window.setColor(Qt::black);
    window.resize(kSize, kSize);
    auto item = TextureImage{window};
    constexpr auto kRowBytes = std::int64_t{kTextureLimit} * 4;

    item.change([](DataTexture& texture, QQuickWindow* target) {
        const auto red = colorFloats(kRed, kTextureLimit * kSize);
        texture.upload(target, red.data(), static_cast<int>(red.size()));
    });
    // Only a shown window keeps its scene graph from one frame to the next.
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    const auto before = window.grabWindow();
    QCOMPARE(before.pixelColor(0, 0), QColor(255, 0, 0));
    QCOMPARE(greenRows(before), std::vector<int>{});

    // Two writes in one frame, as at both ends of a ring: one inside row 7, one from the last texels of row 20 to row 22.
    Internal::resetDataTextureUploadTotals();
    item.change([](DataTexture& texture, QQuickWindow* target) {
        const auto green = colorFloats(kGreen, kTextureLimit + 60);
        QVERIFY(texture.write(target, 7 * kTextureLimit, green.data(), 10));
        QVERIFY(texture.write(target, 21 * kTextureLimit - 30, green.data(), kTextureLimit + 60));
    });
    const auto after = window.grabWindow();
    QCOMPARE(greenRows(after), (std::vector<int>{7, 21, 22}));
    QCOMPARE(after.pixelColor(9, 7), QColor(0, 255, 0));
    QCOMPARE(after.pixelColor(10, 7), QColor(255, 0, 0));
    QCOMPARE(after.pixelColor(29, 22), QColor(0, 255, 0));
    QCOMPARE(after.pixelColor(30, 22), QColor(255, 0, 0));
    QCOMPARE(Internal::dataTextureUploadTotals().bytes, 4 * kRowBytes);
    item.setParentItem(nullptr);
}

void DataTextureLimitTest::writeOutsideTheTextureIsRefused()
{
    auto window = QQuickWindow{};
    if (window.rendererInterface()->graphicsApi() == QSGRendererInterface::Software) {
        QSKIP("Data textures require a hardware scene graph backend");
    }
    window.resize(kSize, kSize);
    auto item = TextureImage{window};
    auto accepted = std::vector<bool>{};

    item.change([&accepted](DataTexture& texture, QQuickWindow* target) {
        const auto data = std::vector<float>(kTextureLimit, 1.0f);
        accepted.push_back(texture.write(target, 0, data.data(), 1));
        texture.upload(target, data.data(), kTextureLimit, 2 * kTextureLimit);
        accepted.push_back(texture.write(target, kTextureLimit, data.data(), kTextureLimit));
        accepted.push_back(texture.write(target, kTextureLimit + 1, data.data(), kTextureLimit));
    });
    window.grabWindow();

    QCOMPARE(accepted, (std::vector<bool>{false, Internal::partialDataTextureUploads(), false}));
    item.setParentItem(nullptr);
}

} // namespace QAccelPlot

int main(int argc, char* argv[])
{
    qputenv("QACCELPLOT_MAX_TEXTURE_SIZE", QByteArray::number(QAccelPlot::kTextureLimit));
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    auto app = QGuiApplication{argc, argv};
    auto test = QAccelPlot::DataTextureLimitTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_data_texture_limit.moc"
