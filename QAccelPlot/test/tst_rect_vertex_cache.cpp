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
    void rectangle_takes72Bytes();
    void valid_beforeRebuild_isFalse();
    void rebuild_withoutSlotFunction_writesIdsCornersAndSlotZero();
    void rebuild_withSlotFunction_writesCategorySlots();
    void invalidate_keepsVertexCount();
    void copyTo_reallocatesGeometry();
    void rebuild_zeroRectangles_copiesEmptyGeometry();
};

namespace {

struct Vertex {
    float id;
    float corner;
    float slot;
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

}

void RectVertexCacheTest::rectangle_takes72Bytes()
{
    QCOMPARE(RectMaterial::attributeSet().stride, 12);
    QCOMPARE(RectVertexCache::kBytesPerRect, 72);
    auto cache = RectVertexCache{};
    cache.rebuild(1, {});
    QCOMPARE(copiedGeometry(cache)->sizeOfVertex() * cache.vertexCount(), 72);
}

void RectVertexCacheTest::valid_beforeRebuild_isFalse()
{
    const auto cache = RectVertexCache{};
    QVERIFY(!cache.valid());
    QCOMPARE(cache.vertexCount(), 0);
}

void RectVertexCacheTest::rebuild_withoutSlotFunction_writesIdsCornersAndSlotZero()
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
        QCOMPARE(vertex.slot, 0.0f);
    }
}

void RectVertexCacheTest::rebuild_withSlotFunction_writesCategorySlots()
{
    auto cache = RectVertexCache{};
    cache.rebuild(3, [](const int index) { return index == 1 ? 0 : 5 + index; });

    const auto geometry = copiedGeometry(cache);
    const auto expected = std::array<float, 3>{5.0f, 0.0f, 7.0f};
    for (auto i = 0; i < cache.vertexCount(); ++i) {
        QCOMPARE(vertexAt(*geometry, i).slot, expected[static_cast<size_t>(i / RectVertexCache::kVerticesPerRect)]);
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
