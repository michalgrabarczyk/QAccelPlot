//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include <QAccelPlot/series/BarSeries.hpp>
#include <QAccelPlot/series/RectangleSeries.hpp>

#include <QQmlComponent>
#include <QQmlEngine>
#include <QtTest>

#include <memory>

using namespace QAccelPlot;

namespace {

// 2024-01-01 and 2024-01-02, at 00:00 UTC.
constexpr auto kFirstDayMs = 1'704'067'200'000.0;
constexpr auto kSecondDayMs = 1'704'153'600'000.0;

double field(const QVariantMap& dataPoint, const char* name)
{
    return dataPoint.value(QString::fromLatin1(name)).toDouble();
}

}

// Passes real JavaScript dates, because the C++ type they arrive as is up to Qt.
class TestDateCoordinatesQml : public QObject {
    Q_OBJECT
private slots:
    void setDataTakesJavaScriptDates();
};

void TestDateCoordinatesQml::setDataTakesJavaScriptDates()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        Item {
            readonly property date firstDay: new Date(Date.UTC(2024, 0, 1))
            readonly property date secondDay: new Date(Date.UTC(2024, 0, 2))
            QAccelPlot.BarSeries {
                objectName: "bars"
                Component.onCompleted: setData([{ position: firstDay, value: secondDay }, new Date(Date.UTC(2024, 0, 1))])
            }
            QAccelPlot.BarSeries {
                objectName: "rangedBars"
                Component.onCompleted: setData([{ from: firstDay, to: secondDay, value: 1 }])
            }
            QAccelPlot.RectangleSeries {
                objectName: "rectangles"
                Component.onCompleted: setData([{ x1: firstDay, x2: secondDay }, { y1: firstDay, y2: secondDay }])
            }
        }
    )",
        QUrl{});
    const auto object = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(object != nullptr, qPrintable(component.errorString()));

    const auto* bars = object->findChild<BarSeries*>(QStringLiteral("bars"));
    QVERIFY(bars);
    QCOMPARE(field(bars->barAt(0), "position"), kFirstDayMs);
    QCOMPARE(field(bars->barAt(0), "value"), kSecondDayMs);
    QCOMPARE(field(bars->barAt(1), "value"), kFirstDayMs);

    const auto* rangedBars = object->findChild<BarSeries*>(QStringLiteral("rangedBars"));
    QVERIFY(rangedBars);
    QCOMPARE(field(rangedBars->barAt(0), "from"), kFirstDayMs);
    QCOMPARE(field(rangedBars->barAt(0), "to"), kSecondDayMs);

    const auto* rectangles = object->findChild<RectangleSeries*>(QStringLiteral("rectangles"));
    QVERIFY(rectangles);
    QCOMPARE(field(rectangles->rectangleAt(0), "x1"), kFirstDayMs);
    QCOMPARE(field(rectangles->rectangleAt(0), "x2"), kSecondDayMs);
    QCOMPARE(field(rectangles->rectangleAt(1), "y1"), kFirstDayMs);
    QCOMPARE(field(rectangles->rectangleAt(1), "y2"), kSecondDayMs);
}

QTEST_MAIN(TestDateCoordinatesQml)
#include "tst_date_coordinates_qml.moc"
