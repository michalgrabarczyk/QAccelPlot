//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/BandEdgeMaterial.hpp"
#include "QAccelPlot/materials/BarMaterial.hpp"
#include "QAccelPlot/materials/CandlestickMaterial.hpp"
#include "QAccelPlot/materials/DataTextureMaterial.hpp"
#include "QAccelPlot/materials/ErrorBarMaterial.hpp"
#include "QAccelPlot/materials/GradientFillMaterial.hpp"
#include "QAccelPlot/materials/LineMaterial.hpp"
#include "QAccelPlot/materials/PointCloudMaterial.hpp"
#include "QAccelPlot/materials/PointMaterial.hpp"

#include <QSGTexture>
#include <QtTest/QtTest>

#include <functional>
#include <memory>

namespace QAccelPlot {

class TestTexture final : public QSGTexture {
public:
    explicit TestTexture(const qint64 key, bool* destroyed = nullptr)
        : key_(key)
        , destroyed_(destroyed)
    {
    }

    ~TestTexture() override
    {
        if (destroyed_) {
            *destroyed_ = true;
        }
    }

    qint64 comparisonKey() const override
    {
        return key_;
    }

    QSize textureSize() const override
    {
        return {1, 1};
    }

    bool hasAlphaChannel() const override
    {
        return false;
    }

    bool hasMipmaps() const override
    {
        return false;
    }

private:
    qint64 key_;
    bool* destroyed_;
};

namespace {

/// \brief Returns \c true when \a field orders by color value, ignoring the color spec.
template <typename Material> bool comparesColorValues(QColor Material::* field)
{
    const auto rgbRed = QColor::fromRgb(255, 0, 0);
    const auto hsvRed = QColor::fromHsv(0, 255, 255);
    const auto hslBlue = QColor::fromHsl(240, 255, 128);

    auto rgb = Material{};
    auto hsv = Material{};
    rgb.*field = rgbRed;
    hsv.*field = hsvRed;
    if (rgbRed.rgba() != hsvRed.rgba() || rgb.compare(&hsv) != 0 || hsv.compare(&rgb) != 0) {
        return false;
    }

    auto blue = Material{};
    blue.*field = hslBlue;
    const auto order = rgb.compare(&blue);
    return order != 0 && blue.compare(&rgb) == -order;
}

} // namespace

class MaterialComparisonTest : public QObject {
    Q_OBJECT

private slots:
    void identicalLineMaterialsCompareEqual();
    void lineMaterialsCompareCommonUniforms();
    void lineMaterialsCompareTextureIdentity();
    void bandEdgesUseTheirOwnMaterialTypes();
    void lineMaterialsCompareCompleteDashState();
    void pointMaterialsCompareMappingUniforms();
    void pointMaterialsCompareMarkerStyleUniforms();
    void dataTextureIsDestroyedWithMaterial();
    void identicalPointCloudMaterialsCompareEqual();
    void pointCloudMaterialsCompareMarkerAndColorUniforms();
    void pointCloudMaterialsCompareDataTextureIdentity();
    void barMaterialsCompareRectangleAndBarUniforms();
    void errorBarMaterialsCompareAntialiasing();
    void candlestickMaterialsCompareStyleAndColors();
    void gradientFillMaterialsCompareLogMapping();
    void materialsCompareColorValuesAcrossSpecs();
};

void MaterialComparisonTest::identicalLineMaterialsCompareEqual()
{
    auto left = LineMaterial{};
    auto right = LineMaterial{};

    QCOMPARE(left.compare(&right), 0);
    QCOMPARE(right.compare(&left), 0);
}

void MaterialComparisonTest::lineMaterialsCompareCommonUniforms()
{
    auto left = LineMaterial{};
    auto differentDomain = LineMaterial{};

    differentDomain.domainMin.setX(-1.0f);
    QVERIFY(left.compare(&differentDomain) != 0);

    auto differentViewport = LineMaterial{};
    differentViewport.viewportSize.setY(720.0f);
    QVERIFY(left.compare(&differentViewport) != 0);

    auto differentScale = LineMaterial{};
    differentScale.logScaleX = 1.0f;
    QVERIFY(left.compare(&differentScale) != 0);
}

void MaterialComparisonTest::lineMaterialsCompareTextureIdentity()
{
    auto left = LineMaterial{};
    auto right = LineMaterial{};
    left.dataTexture = std::make_shared<DataTexture>(std::make_unique<TestTexture>(1));
    right.dataTexture = std::make_shared<DataTexture>(std::make_unique<TestTexture>(2));

    QVERIFY(left.compare(&right) != 0);
    QVERIFY(right.compare(&left) != 0);

    // Materials sharing one data texture sample the same texture.
    right.dataTexture = left.dataTexture;
    QCOMPARE(left.compare(&right), 0);
    QCOMPARE(right.sampledTexture(), left.sampledTexture());
}

void MaterialComparisonTest::bandEdgesUseTheirOwnMaterialTypes()
{
    // The scene graph compares and batches only materials of the same type, and each edge
    // reads a different sample value in its vertex shader.
    const auto lowerEdge = BandEdgeMaterial{BandEdgeMaterial::Edge::Lower};
    const auto otherLowerEdge = BandEdgeMaterial{BandEdgeMaterial::Edge::Lower};
    const auto upperEdge = BandEdgeMaterial{BandEdgeMaterial::Edge::Upper};
    const auto curve = LineMaterial{};

    QCOMPARE(lowerEdge.type(), otherLowerEdge.type());
    QVERIFY(lowerEdge.type() != upperEdge.type());
    QVERIFY(lowerEdge.type() != curve.type());
    QVERIFY(upperEdge.type() != curve.type());
}

void MaterialComparisonTest::lineMaterialsCompareCompleteDashState()
{
    auto left = LineMaterial{};
    auto right = LineMaterial{};
    left.dashPatternSize = 2;
    right.dashPatternSize = 2;
    left.dashPeriod = right.dashPeriod = 5.0f;
    left.dashPattern[0] = 2.0f;
    left.dashPattern[1] = 3.0f;
    right.dashPattern[0] = 1.0f;
    right.dashPattern[1] = 4.0f;

    QVERIFY(left.compare(&right) != 0);

    right.dashPattern[0] = left.dashPattern[0];
    right.dashPattern[1] = left.dashPattern[1];
    right.dashOffset = 1.0f;
    QVERIFY(left.compare(&right) != 0);
}

void MaterialComparisonTest::pointMaterialsCompareMappingUniforms()
{
    auto left = PointMaterial{};
    auto differentDomain = PointMaterial{};

    differentDomain.domainMax.setY(2.0f);
    QVERIFY(left.compare(&differentDomain) != 0);

    auto differentColorMode = PointMaterial{};
    differentColorMode.useVertexColor = 1.0f;
    QVERIFY(left.compare(&differentColorMode) != 0);

    auto differentGradient = PointMaterial{};
    differentGradient.gradientDirection = 1.0f;
    QVERIFY(left.compare(&differentGradient) != 0);
    QVERIFY(differentGradient.compare(&left) == -left.compare(&differentGradient));
}

void MaterialComparisonTest::pointMaterialsCompareMarkerStyleUniforms()
{
    const auto left = PointMaterial{};

    auto differentShape = PointMaterial{};
    differentShape.shapeType = 9;
    QVERIFY(left.compare(&differentShape) != 0);

    auto differentStrokeWidth = PointMaterial{};
    differentStrokeWidth.markerStrokeWidth = 2.0f;
    QVERIFY(left.compare(&differentStrokeWidth) != 0);

    auto hollow = PointMaterial{};
    hollow.markerFilled = 0.0f;
    QVERIFY(left.compare(&hollow) != 0);
    QVERIFY(hollow.compare(&left) == -left.compare(&hollow));
}

void MaterialComparisonTest::dataTextureIsDestroyedWithMaterial()
{
    auto destroyed = false;
    {
        auto material = LineMaterial{};
        material.dataTexture = std::make_shared<DataTexture>(std::make_unique<TestTexture>(1, &destroyed));
        {
            // A shared texture lives until the last material using it is destroyed.
            auto sharing = LineMaterial{};
            sharing.dataTexture = material.dataTexture;
        }
        QVERIFY(!destroyed);
    }

    QVERIFY(destroyed);
}

void MaterialComparisonTest::identicalPointCloudMaterialsCompareEqual()
{
    auto left = PointCloudMaterial{};
    auto right = PointCloudMaterial{};

    QCOMPARE(left.compare(&right), 0);
    QCOMPARE(right.compare(&left), 0);
}

void MaterialComparisonTest::pointCloudMaterialsCompareMarkerAndColorUniforms()
{
    const auto left = PointCloudMaterial{};
    const auto differsFrom = [&left](const std::function<void(PointCloudMaterial&)>& change) {
        auto other = PointCloudMaterial{};
        change(other);
        return left.compare(&other) != 0 && other.compare(&left) == -left.compare(&other);
    };

    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.markerSize = 7.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.antialiasingEnabled = 0.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.antialiasingFeather = 2.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.valueMin.setX(-1.0f); }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.valueMin.setY(1e-3f); }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.valueMax.setX(5.0f); }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.valueMax.setY(1e-3f); }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.splitValues = true; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.stride = 3.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.shapeType = 4; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.markerFilled = 0.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.markerStrokeWidth = 2.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.useVertexColor = 1.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.domainMax.setX(3.0f); }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.hoveredIndex = 2.0f; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.hoverColor = Qt::yellow; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.extremes.invalidColor = Qt::magenta; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.extremes.invalidColor = Qt::transparent; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.extremes.underColor = Qt::blue; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.extremes.overColor = Qt::red; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.extremes.underThreshold = QVector2D{1.0f, 0.0f}; }));
    QVERIFY(differsFrom([](PointCloudMaterial& m) { m.extremes.overThreshold = QVector2D{1.0f, 1e-8f}; }));
}

void MaterialComparisonTest::pointCloudMaterialsCompareDataTextureIdentity()
{
    auto left = PointCloudMaterial{};
    auto right = PointCloudMaterial{};
    left.dataTexture = std::make_shared<DataTexture>(std::make_unique<TestTexture>(10));
    right.dataTexture = std::make_shared<DataTexture>(std::make_unique<TestTexture>(11));

    QVERIFY(left.compare(&right) != 0);
}

void MaterialComparisonTest::barMaterialsCompareRectangleAndBarUniforms()
{
    const auto left = BarMaterial{};
    QCOMPARE(left.compare(&left), 0);

    auto differentBorder = BarMaterial{};
    differentBorder.borderWidth = 2.0f;
    QVERIFY(left.compare(&differentBorder) != 0);

    auto differentWidth = BarMaterial{};
    differentWidth.barWidth = 0.5f;
    QVERIFY(left.compare(&differentWidth) != 0);
    QVERIFY(differentWidth.compare(&left) == -left.compare(&differentWidth));

    auto differentBaseline = BarMaterial{};
    differentBaseline.baseline = -1.0f;
    QVERIFY(left.compare(&differentBaseline) != 0);

    auto horizontal = BarMaterial{};
    horizontal.horizontal = 1.0f;
    QVERIFY(left.compare(&horizontal) != 0);

    auto antialiased = BarMaterial{};
    antialiased.antialiasing = 1.0f;
    QVERIFY(left.compare(&antialiased) != 0);
    QVERIFY(antialiased.compare(&left) == -left.compare(&antialiased));

    auto magentaInvalid = BarMaterial{};
    magentaInvalid.extremes.invalidColor = Qt::magenta;
    QVERIFY(left.compare(&magentaInvalid) != 0);
    QVERIFY(magentaInvalid.compare(&left) == -left.compare(&magentaInvalid));
    auto grayInvalid = BarMaterial{};
    grayInvalid.extremes.invalidColor = Qt::gray;
    QVERIFY(magentaInvalid.compare(&grayInvalid) != 0);
    auto redOver = BarMaterial{};
    redOver.extremes.overColor = Qt::red;
    QVERIFY(left.compare(&redOver) != 0);
    auto blueUnder = BarMaterial{};
    blueUnder.extremes.underColor = Qt::blue;
    QVERIFY(left.compare(&blueUnder) != 0);
    QVERIFY(redOver.compare(&blueUnder) == -blueUnder.compare(&redOver));
    auto overThreshold = BarMaterial{};
    overThreshold.extremes.overThreshold = QVector2D{17.0f, 0.0f};
    QVERIFY(left.compare(&overThreshold) != 0);
    QVERIFY(overThreshold.compare(&left) == -left.compare(&overThreshold));
}

void MaterialComparisonTest::errorBarMaterialsCompareAntialiasing()
{
    const auto left = ErrorBarMaterial{};
    QCOMPARE(left.compare(&left), 0);

    auto aliased = ErrorBarMaterial{};
    aliased.antialiasing = 0.0f;
    QVERIFY(left.compare(&aliased) != 0);
    QVERIFY(aliased.compare(&left) == -left.compare(&aliased));
}

void MaterialComparisonTest::candlestickMaterialsCompareStyleAndColors()
{
    const auto left = CandlestickMaterial{};
    QCOMPARE(left.compare(&left), 0);

    auto ohlc = CandlestickMaterial{};
    ohlc.ohlc = 1.0f;
    QVERIFY(left.compare(&ohlc) != 0);
    QVERIFY(ohlc.compare(&left) == -left.compare(&ohlc));

    auto down = CandlestickMaterial{};
    down.downColor = Qt::blue;
    QVERIFY(left.compare(&down) != 0);
    QVERIFY(down.compare(&left) == -left.compare(&down));

    auto glowDown = CandlestickMaterial{};
    glowDown.glowDownColor = Qt::blue;
    QVERIFY(left.compare(&glowDown) != 0);
}

void MaterialComparisonTest::gradientFillMaterialsCompareLogMapping()
{
    const auto left = GradientFillMaterial{};
    auto logGradient = GradientFillMaterial{};
    logGradient.logGradient = true;
    QVERIFY(left.compare(&logGradient) != 0);
    QCOMPARE(logGradient.compare(&left), -left.compare(&logGradient));

    auto scale = GradientFillMaterial{};
    scale.logGradientScale = 2.0f;
    QVERIFY(left.compare(&scale) != 0);

    auto offset = GradientFillMaterial{};
    offset.logGradientOffset = 0.5f;
    QVERIFY(left.compare(&offset) != 0);
}

void MaterialComparisonTest::materialsCompareColorValuesAcrossSpecs()
{
    QVERIFY(comparesColorValues<LineMaterial>(&LineMaterial::color));
    QVERIFY(comparesColorValues<ErrorBarMaterial>(&ErrorBarMaterial::hoverColor));
    QVERIFY(comparesColorValues<BarMaterial>(&BarMaterial::borderColor));
    QVERIFY(comparesColorValues<BarMaterial>(&BarMaterial::hoverColor));
    QVERIFY(comparesColorValues<CandlestickMaterial>(&CandlestickMaterial::downColor));
    QVERIFY(comparesColorValues<CandlestickMaterial>(&CandlestickMaterial::hoverColor));
    QVERIFY(comparesColorValues<CandlestickMaterial>(&CandlestickMaterial::glowDownColor));
    QVERIFY(comparesColorValues<PointCloudMaterial>(&PointCloudMaterial::hoverColor));
}

} // namespace QAccelPlot

using QAccelPlot::MaterialComparisonTest;
QTEST_GUILESS_MAIN(MaterialComparisonTest)
#include "tst_material_comparison.moc"
