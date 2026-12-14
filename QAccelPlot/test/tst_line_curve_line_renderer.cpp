//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/GradientLineMaterial.hpp"
#include "QAccelPlot/renderers/LineCurveLineRenderer.hpp"

#include <QSGGeometryNode>
#include <QtTest/QtTest>

#include <cmath>
#include <memory>

namespace {
class TrackedRoot final : public QSGNode {
public:
    explicit TrackedRoot(bool& destroyed)
        : destroyed_(destroyed)
    {
    }

    ~TrackedRoot() override
    {
        destroyed_ = true;
    }

private:
    bool& destroyed_;
};
}

class LineCurveLineRendererTest : public QObject {
    Q_OBJECT
private slots:
    void gradientChangesPreserveOwnedRoot();
    void decimatedFillKeepsPeaks();
    void fillDoesNotOverlapAtBaselineCrossing();
    void fillFollowsDataChangedWhileHidden_data();
    void fillFollowsDataChangedWhileHidden();
};

void LineCurveLineRendererTest::gradientChangesPreserveOwnedRoot()
{
    using namespace QAccelPlot;
    const auto data = std::vector<float>{0, 0, 1, 1};
    auto gradient = GradientColorPayload{};
    const auto fill = GradientFillPayload{};
    const auto params = LineCurveRenderParams{nullptr, data, {data.data(), nullptr}, 2, false, Qt::red, false, 1, {0, 0}, {1, 1}, {100, 100}, nullptr, nullptr,
        false, false, true, 1, gradient, fill, nullptr, nullptr};
    const auto renderer = LineCurveLineRenderer{};
    auto initial = std::unique_ptr<QSGNode>{renderer.paint(nullptr, params)};
    auto destroyed = false;
    auto* tracked = new TrackedRoot{destroyed};
    while (auto* child = initial->firstChild()) {
        initial->removeChildNode(child);
        tracked->appendChildNode(child);
    }
    auto root = std::unique_ptr<QSGNode>{tracked};
    gradient.stops = {{0, Qt::red}, {1, Qt::blue}};
    gradient.gradientValueMin = 0;
    gradient.gradientValueMax = 1;

    for (const auto enabled : {true, false, true}) {
        gradient.enabled = enabled;
        root.reset(renderer.paint(root.release(), params));
        QVERIFY(!destroyed);
        QCOMPARE(root.get(), tracked);
        auto* stroke = static_cast<QSGGeometryNode*>(root->lastChild());
        QCOMPARE(dynamic_cast<GradientLineMaterial*>(stroke->material()) != nullptr, enabled);
        QCOMPARE(root->childCount(), 2);
    }
}

void LineCurveLineRendererTest::decimatedFillKeepsPeaks()
{
    using namespace QAccelPlot;
    // More samples than the fill's vertex budget, flat at 0 except two one-sample spikes to 1.
    constexpr auto kPointCount = 100'000;
    constexpr auto kWidth = 1000.0;
    constexpr auto kHeight = 100.0;
    const auto spikes = {1, 50'002};
    auto data = std::vector<float>(static_cast<std::size_t>(kPointCount) * 2);
    for (auto i = 0; i < kPointCount; ++i) {
        data[static_cast<std::size_t>(i) * 2] = static_cast<float>(i);
    }
    for (const auto spike : spikes) {
        data[static_cast<std::size_t>(spike) * 2 + 1] = 1.0f;
    }
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    xAxis.setViewportMin(0);
    xAxis.setViewportMax(kPointCount - 1);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    yAxis.setViewportMin(0);
    yAxis.setViewportMax(1);
    const auto gradient = GradientColorPayload{};
    auto fill = GradientFillPayload{};
    fill.enabled = true;
    fill.stops = {{0, Qt::red}, {1, Qt::blue}};
    fill.gradientValueMin = 0;
    fill.gradientValueMax = 1;
    const auto params = LineCurveRenderParams{nullptr, data, {data.data(), nullptr}, kPointCount, true, Qt::red, false, 1, {0, 0}, {kPointCount - 1, 1},
        {kWidth, kHeight}, &xAxis, &yAxis, false, false, true, 1, gradient, fill, nullptr, nullptr};

    const auto root = std::unique_ptr<QSGNode>{LineCurveLineRenderer{}.paint(nullptr, params)};
    const auto* geometry = static_cast<const QSGGeometryNode*>(root->firstChild())->geometry();
    QVERIFY(geometry->vertexCount() > 0);
    QVERIFY(geometry->vertexCount() < kPointCount);

    // Fill vertices are {x, y, gradientCoordinate} in pixels; a spike reaches pixel row 0.
    const auto* vertices = static_cast<const float*>(geometry->vertexData());
    for (const auto spike : spikes) {
        const auto spikeX = static_cast<float>(spike * kWidth / (kPointCount - 1));
        auto reached = false;
        for (auto v = 0; v < geometry->vertexCount() && !reached; ++v) {
            reached = std::abs(vertices[v * 3] - spikeX) < 0.5f && vertices[v * 3 + 1] < 0.5f;
        }
        QVERIFY2(reached, qPrintable(QStringLiteral("fill misses the spike at sample %1").arg(spike)));
    }
}

void LineCurveLineRendererTest::fillDoesNotOverlapAtBaselineCrossing()
{
    using namespace QAccelPlot;
    // The curve runs from (0, 1) to (1, -1) and crosses the baseline 0 halfway, so the fill is two
    // triangles of 50 x 50 / 2 pixels each in a 100 x 100 viewport.
    constexpr auto kSize = 100.0;
    constexpr auto kFilledArea = 2500.0;
    const auto data = std::vector<float>{0, 1, 1, -1};
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    xAxis.setViewportMin(0);
    xAxis.setViewportMax(1);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    yAxis.setViewportMin(-1);
    yAxis.setViewportMax(1);
    const auto gradient = GradientColorPayload{};
    auto fill = GradientFillPayload{};
    fill.enabled = true;
    fill.stops = {{0, Qt::red}, {1, Qt::blue}};
    fill.direction = Qt::Horizontal;
    fill.gradientValueMin = 0;
    fill.gradientValueMax = 1;
    fill.baselineValue = 0.0;
    const auto params = LineCurveRenderParams{nullptr, data, {data.data(), nullptr}, 2, true, Qt::red, false, 1, {0, -1}, {1, 1}, {kSize, kSize}, &xAxis,
        &yAxis, false, false, true, 1, gradient, fill, nullptr, nullptr};

    const auto root = std::unique_ptr<QSGNode>{LineCurveLineRenderer{}.paint(nullptr, params)};
    const auto* geometry = static_cast<const QSGGeometryNode*>(root->firstChild())->geometry();
    QCOMPARE(geometry->drawingMode(), QSGGeometry::DrawTriangleStrip);

    // Overlapping triangles cover pixels twice, which the blended fill shows as a darker area.
    const auto* vertices = static_cast<const float*>(geometry->vertexData());
    auto coveredArea = 0.0;
    for (auto v = 2; v < geometry->vertexCount(); ++v) {
        const auto* a = vertices + (v - 2) * 3;
        const auto* b = vertices + (v - 1) * 3;
        const auto* c = vertices + v * 3;
        coveredArea += std::abs((b[0] - a[0]) * (c[1] - a[1]) - (c[0] - a[0]) * (b[1] - a[1])) / 2.0;
    }
    QCOMPARE(coveredArea, kFilledArea);

    // The strip passes through the crossing at x = 0.5, where the horizontal gradient is halfway.
    auto crossingFound = false;
    for (auto v = 0; v < geometry->vertexCount() && !crossingFound; ++v) {
        const auto* vertex = vertices + v * 3;
        crossingFound = qFuzzyCompare(vertex[0], 50.0f) && qFuzzyCompare(vertex[1], 50.0f) && qFuzzyCompare(vertex[2], 0.5f);
    }
    QVERIFY(crossingFound);
}

void LineCurveLineRendererTest::fillFollowsDataChangedWhileHidden_data()
{
    QTest::addColumn<bool>("hideByDisabling");
    QTest::newRow("opacity 0") << false;
    QTest::newRow("disabled") << true;
}

void LineCurveLineRendererTest::fillFollowsDataChangedWhileHidden()
{
    using namespace QAccelPlot;
    QFETCH(const bool, hideByDisabling);
    constexpr auto kPointCount = 3;
    constexpr auto kHeight = 100.0f;
    // The data is replaced in place, so only the data-changed flag tells the renderer.
    auto data = std::vector<float>{0, 0, 1, 0, 2, 0};
    auto xAxis = Axis{};
    xAxis.setOrientation(Qt::Horizontal);
    xAxis.setViewportMin(0);
    xAxis.setViewportMax(2);
    auto yAxis = Axis{};
    yAxis.setOrientation(Qt::Vertical);
    yAxis.setViewportMin(0);
    yAxis.setViewportMax(1);
    const auto gradient = GradientColorPayload{};
    auto fill = GradientFillPayload{};
    fill.enabled = true;
    fill.stops = {{0, Qt::red}, {1, Qt::blue}};
    fill.baselineValue = 0;
    const auto renderer = LineCurveLineRenderer{};
    auto root = std::unique_ptr<QSGNode>{};
    const auto paint = [&](const bool dataChanged, const bool shown) {
        fill.enabled = shown || !hideByDisabling;
        fill.opacity = shown || hideByDisabling ? 1.0f : 0.0f;
        const auto params = LineCurveRenderParams{nullptr, data, {data.data(), nullptr}, kPointCount, dataChanged, Qt::red, false, 1, {0, 0}, {2, 1},
            {100, kHeight}, &xAxis, &yAxis, false, false, true, 1, gradient, fill, nullptr, nullptr};
        root.reset(renderer.paint(root.release(), params));
    };

    paint(true, true);
    // The fill is hidden while the data rises from the baseline to the top of the plot.
    for (auto i = 0; i < kPointCount; ++i) {
        data[static_cast<std::size_t>(i) * 2 + 1] = 1;
    }
    paint(true, false);
    paint(false, true);

    // Fill vertices are {x, y, gradientCoordinate} in pixels and alternate baseline and curve.
    const auto* geometry = static_cast<const QSGGeometryNode*>(root->firstChild())->geometry();
    QCOMPARE(geometry->vertexCount(), kPointCount * 2);
    const auto* vertices = static_cast<const float*>(geometry->vertexData());
    for (auto i = 0; i < kPointCount; ++i) {
        QCOMPARE(vertices[(i * 2 + 1) * 3 + 1], 0.0f);
    }
}

QTEST_MAIN(LineCurveLineRendererTest)
#include "tst_line_curve_line_renderer.moc"
