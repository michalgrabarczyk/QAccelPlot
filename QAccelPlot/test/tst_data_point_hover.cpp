//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/RectangleSeries.hpp"
#include "QAccelPlot/series/internal/DataPointHover.hpp"

#include <QtTest/QtTest>

using QAccelPlot::Internal::DataPointHover;

class DataPointHoverTest : public QObject {
    Q_OBJECT
private slots:
    void settingTheIndexHoversTheSeries();
    void unchangedIndexIsNotReported();
    void dataChangeClearsARemovedDataPoint();
    void invalidColorHighlightsNoDataPoint();
    void settingTheColorReportsChangesOnly();
};

void DataPointHoverTest::settingTheIndexHoversTheSeries()
{
    auto series = QAccelPlot::RectangleSeries{};
    auto reports = 0;
    auto hover = DataPointHover{series, [&reports] { ++reports; }};
    QCOMPARE(hover.index(), -1);

    hover.setIndex(2);
    QCOMPARE(hover.index(), 2);
    QVERIFY(series.hovered());
    QCOMPARE(reports, 1);

    hover.setIndex(-1);
    QCOMPARE(hover.index(), -1);
    QVERIFY(!series.hovered());
    QCOMPARE(reports, 2);
}

void DataPointHoverTest::unchangedIndexIsNotReported()
{
    auto series = QAccelPlot::RectangleSeries{};
    auto reports = 0;
    auto hover = DataPointHover{series, [&reports] { ++reports; }};

    hover.setIndex(1);
    hover.setIndex(1);
    QCOMPARE(reports, 1);
}

void DataPointHoverTest::dataChangeClearsARemovedDataPoint()
{
    auto series = QAccelPlot::RectangleSeries{};
    auto reports = 0;
    auto hover = DataPointHover{series, [&reports] { ++reports; }};
    hover.setIndex(3);

    hover.keepWithin(4);
    QCOMPARE(hover.index(), 3);
    QCOMPARE(reports, 1);

    hover.keepWithin(3);
    QCOMPARE(hover.index(), -1);
    QVERIFY(!series.hovered());
    QCOMPARE(reports, 2);
}

void DataPointHoverTest::invalidColorHighlightsNoDataPoint()
{
    auto series = QAccelPlot::RectangleSeries{};
    auto hover = DataPointHover{series, [] { }};
    hover.setIndex(5);

    QCOMPARE(hover.index(), 5);
    QCOMPARE(hover.shaderIndex(), -1.0f);
    QCOMPARE(hover.shaderColor(), QColor{Qt::transparent});

    hover.setColor(Qt::red);
    QCOMPARE(hover.shaderIndex(), 5.0f);
    QCOMPARE(hover.shaderColor(), QColor{Qt::red});
}

void DataPointHoverTest::settingTheColorReportsChangesOnly()
{
    auto series = QAccelPlot::RectangleSeries{};
    auto hover = DataPointHover{series, [] { }, Qt::blue};
    QCOMPARE(hover.color(), QColor{Qt::blue});

    QVERIFY(!hover.setColor(Qt::blue));
    QVERIFY(hover.setColor(Qt::red));
    QCOMPARE(hover.color(), QColor{Qt::red});
    QVERIFY(hover.setColor(QColor{}));
    QVERIFY(!hover.color().isValid());
}

QTEST_MAIN(DataPointHoverTest)
#include "tst_data_point_hover.moc"
