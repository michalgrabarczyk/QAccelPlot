//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include <QAccelPlot/series/BarSeries.hpp>

#include <QQmlComponent>
#include <QQmlEngine>
#include <QtTest>

#include <memory>

using namespace QAccelPlot;

class TestIndexLookupQml : public QObject {
    Q_OBJECT
private slots:
    void indexLookupsAreCallableFromQml();
};

void TestIndexLookupQml::indexLookupsAreCallableFromQml()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        QAccelPlot.Plot {
            id: root
            width: 800; height: 400
            property alias bars: bars
            xAxis: QAccelPlot.Axis { viewportMin: 0; viewportMax: 10 }
            yAxis: QAccelPlot.Axis { viewportMin: 0; viewportMax: 10 }
            QAccelPlot.BarSeries {
                id: bars; xAxis: root.xAxis; yAxis: root.yAxis
                Component.onCompleted: setData([{ position: 2, value: 5 }])
            }
            QAccelPlot.RectangleSeries {
                id: rectangles; xAxis: root.xAxis; yAxis: root.yAxis
                Component.onCompleted: setData([{ x1: 1, x2: 3, y1: 6, y2: 8 }])
            }
            QAccelPlot.PointCloud {
                id: points; xAxis: root.xAxis; yAxis: root.yAxis
                Component.onCompleted: setData([Qt.point(5, 5), Qt.point(4, 4)])
            }
            QAccelPlot.CandlestickSeries {
                id: candles; xAxis: root.xAxis; yAxis: root.yAxis
                Component.onCompleted: { appendData(6, 3, 5, 2, 4); appendData(7, 3, 5, 2, 4) }
            }
            QAccelPlot.ErrorBarSeries {
                id: errorBars; xAxis: root.xAxis; yAxis: root.yAxis
                Component.onCompleted: { appendData(8, 5, 4, 6); appendData(9, 5, 4, 6) }
            }
            // Maps a data position to a position in the series item.
            function at(series, x, y) {
                return Qt.point(root.xAxis.coordToPixel(x, series.width), root.yAxis.coordToPixel(y, series.height));
            }
            function lookups() {
                return [bars.barIndexAt(at(bars, 2, 2.5)), bars.barIndexAt(at(bars, 5, 2.5)),
                    rectangles.rectangleIndexAt(at(rectangles, 2, 7)), rectangles.rectangleIndexAt(at(rectangles, 2, 2)),
                    points.pointIndexAt(at(points, 4, 4)), points.pointIndexAt(at(points, 8, 8)),
                    candles.candleIndexAt(at(candles, 7, 3.5)), candles.candleIndexAt(at(candles, 1, 9)),
                    errorBars.errorBarIndexAt(at(errorBars, 9, 5)), errorBars.errorBarIndexAt(at(errorBars, 1, 9))].join("|");
            }
        }
    )",
        QUrl{});
    const auto object = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(object != nullptr, qPrintable(component.errorString()));
    auto* bars = object->property("bars").value<BarSeries*>();
    QVERIFY(bars);
    QTRY_VERIFY(bars->width() > 0);
    auto result = QVariant{};
    QVERIFY(QMetaObject::invokeMethod(object.get(), "lookups", Q_RETURN_ARG(QVariant, result)));
    QCOMPARE(result.toString(), QStringLiteral("0|-1|0|-1|1|-1|1|-1|1|-1"));
}

QTEST_MAIN(TestIndexLookupQml)
#include "tst_index_lookup_qml.moc"
