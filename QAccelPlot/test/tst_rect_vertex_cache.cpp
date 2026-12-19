//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/materials/RectMaterial.hpp"
#include "QAccelPlot/series/internal/RectVertexCache.hpp"

#include <QSGGeometry>
#include <QtTest/QtTest>

#include <array>
#include <memory>

namespace QAccelPlot {

using Internal::RectVertexCache;

class RectVertexCacheTest : public QObject {
    Q_OBJECT

private slots:
    void valid_beforeRebuild_isFalse();
    void rebuild_withoutColorFunction_writesIdsCornersAndWhite();
    void rebuild_withColorFunction_writesFillAndBorderColors();
    void invalidate_keepsVertexCount();
    void copyTo_reallocatesGeometry();
    void rebuild_zeroRectangles_copiesEmptyGeometry();
};

namespace {

struct Vertex {
    float id;
    float corner;
    unsigned char r, g, b, a;
    unsigned char borderR, borderG, borderB, borderA;
};

std::unique_ptr<QSGGeometry> copiedGeometry(const RectVertexCache& cache, const int initialVertexCount = 0)
{
    auto geometry = std::make_unique<QSGGeometry>(RectMaterial::attributeSet(), initialVertexCount);
    cache.copyTo(*geometry);
    return geometry;
}

const Vertex& vertexAt(const QSGGeometry& geometry, const int index)
{
    return static_cast<const Vertex*>(geometry.vertexData())[index];
}

QColor vertexColor(const Vertex& vertex)
{
    return QColor{vertex.r, vertex.g, vertex.b, vertex.a};
}

QColor vertexBorderColor(const Vertex& vertex)
{
    return QColor{vertex.borderR, vertex.borderG, vertex.borderB, vertex.borderA};
}

}

void RectVertexCacheTest::valid_beforeRebuild_isFalse()
{
    const auto cache = RectVertexCache{};
    QVERIFY(!cache.valid());
    QCOMPARE(cache.vertexCount(), 0);
}

void RectVertexCacheTest::rebuild_withoutColorFunction_writesIdsCornersAndWhite()
{
    auto cache = RectVertexCache{};
    cache.rebuild(2, {});
    QVERIFY(cache.valid());
    QCOMPARE(cache.vertexCount(), 2 * RectVertexCache::kVerticesPerRect);

    const auto geometry = copiedGeometry(cache);
    for (auto i = 0; i < cache.vertexCount(); ++i) {
        const auto& vertex = vertexAt(*geometry, i);
        const auto rectIndex = i / RectVertexCache::kVerticesPerRect;
        QCOMPARE(vertex.id, static_cast<float>(rectIndex));
        QCOMPARE(vertex.corner, static_cast<float>(i % RectVertexCache::kVerticesPerRect));
        QCOMPARE(vertexColor(vertex), QColor{Qt::white});
    }
}

void RectVertexCacheTest::rebuild_withColorFunction_writesFillAndBorderColors()
{
    const auto fills = std::array<QColor, 2>{QColor{10, 20, 30, 40}, QColor::fromHsv(120, 255, 255)};
    const auto borders = std::array<QColor, 2>{QColor{50, 60, 70, 80}, QColor::fromHsv(240, 255, 255)};
    auto cache = RectVertexCache{};
    cache.rebuild(2, [&](const int index) {
        const auto rect = static_cast<size_t>(index);
        return RectVertexCache::Colors{fills[rect], borders[rect]};
    });

    const auto geometry = copiedGeometry(cache);
    for (auto i = 0; i < cache.vertexCount(); ++i) {
        const auto rect = static_cast<size_t>(i / RectVertexCache::kVerticesPerRect);
        QCOMPARE(vertexColor(vertexAt(*geometry, i)), fills[rect].toRgb());
        QCOMPARE(vertexBorderColor(vertexAt(*geometry, i)), borders[rect].toRgb());
    }
}

void RectVertexCacheTest::invalidate_keepsVertexCount()
{
    auto cache = RectVertexCache{};
    cache.rebuild(3, {});
    cache.invalidate();
    QVERIFY(!cache.valid());
    QCOMPARE(cache.vertexCount(), 3 * RectVertexCache::kVerticesPerRect);
}

void RectVertexCacheTest::copyTo_reallocatesGeometry()
{
    auto cache = RectVertexCache{};
    cache.rebuild(1, {});
    const auto geometry = copiedGeometry(cache, 100);
    QCOMPARE(geometry->vertexCount(), RectVertexCache::kVerticesPerRect);
}

void RectVertexCacheTest::rebuild_zeroRectangles_copiesEmptyGeometry()
{
    auto cache = RectVertexCache{};
    cache.rebuild(4, {});
    cache.rebuild(0, {});
    QVERIFY(cache.valid());
    QCOMPARE(copiedGeometry(cache, 6)->vertexCount(), 0);
}

} // namespace QAccelPlot

using QAccelPlot::RectVertexCacheTest;
QTEST_GUILESS_MAIN(RectVertexCacheTest)
#include "tst_rect_vertex_cache.moc"
