//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "DisplayOptions.hpp"

#include <QtTest/QtTest>

class DisplayOptionsTest : public QObject {
    Q_OBJECT

private slots:
    void vsyncIsOnByDefault();
    void vsyncOffTurnsItOff();
    void screenshotKeepsVsync();
    void rejectsUnknownVsyncValue();
    void refreshPeriodFollowsTheRefreshRate();
    void unknownRefreshRateCountsAsSixtyHertz();
};

void DisplayOptionsTest::vsyncIsOnByDefault()
{
    const auto options = QAccelPlotExample::parseDisplayOptions({QStringLiteral("lab")});
    QVERIFY(options.vsync);
    QVERIFY(options.error.isEmpty());
}

void DisplayOptionsTest::vsyncOffTurnsItOff()
{
    const auto options = QAccelPlotExample::parseDisplayOptions({QStringLiteral("lab"), QStringLiteral("--vsync=off")});
    QVERIFY(!options.vsync);
    QVERIFY(options.error.isEmpty());
}

void DisplayOptionsTest::screenshotKeepsVsync()
{
    const auto options = QAccelPlotExample::parseDisplayOptions(
        {QStringLiteral("lab"), QStringLiteral("--vsync=off"), QStringLiteral("--screenshot"), QStringLiteral("shot.png")});
    QVERIFY(options.vsync);
}

void DisplayOptionsTest::rejectsUnknownVsyncValue()
{
    const auto options = QAccelPlotExample::parseDisplayOptions({QStringLiteral("lab"), QStringLiteral("--vsync=maybe")});
    QVERIFY(options.error.contains(QStringLiteral("--vsync=maybe")));
}

void DisplayOptionsTest::refreshPeriodFollowsTheRefreshRate()
{
    QCOMPARE(QAccelPlotExample::refreshPeriodNanoseconds(60.0), std::int64_t{16'666'667});
    QCOMPARE(QAccelPlotExample::refreshPeriodNanoseconds(144.0), std::int64_t{6'944'444});
}

void DisplayOptionsTest::unknownRefreshRateCountsAsSixtyHertz()
{
    QCOMPARE(QAccelPlotExample::refreshPeriodNanoseconds(0.0), std::int64_t{16'666'667});
}

QTEST_GUILESS_MAIN(DisplayOptionsTest)
#include "tst_display_options.moc"
