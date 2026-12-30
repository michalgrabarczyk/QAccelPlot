//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/formatters/internal/CalendarTicks.hpp"

#include <QDateTime>
#include <QTimeZone>
#include <QtTest/QtTest>

#include <algorithm>
#include <functional>
#include <limits>

namespace QAccelPlot::Internal {

namespace {

constexpr auto kSecond = qreal{1000.0};
constexpr auto kMinute = 60.0 * kSecond;
constexpr auto kHour = 60.0 * kMinute;
constexpr auto kDay = 24.0 * kHour;

/// Returns the epoch milliseconds of \a local, written as "yyyy-MM-dd HH:mm:ss.zzz", in \a zone.
qreal toEpoch(const QString& local, const QTimeZone& zone)
{
    // Parsed apart: a whole QDateTime would first be moved out of the machine's own clock changes.
    const auto parts = local.split(QLatin1Char(' '));
    const auto date = QDate::fromString(parts.at(0), QStringLiteral("yyyy-MM-dd"));
    const auto time = QTime::fromString(parts.at(1), QStringLiteral("HH:mm:ss.zzz"));
    return static_cast<qreal>(QDateTime{date, time, zone}.toMSecsSinceEpoch());
}

QStringList toLocal(const QList<qreal>& values, const QString& format, const QTimeZone& zone)
{
    auto result = QStringList{};
    for (const auto value : values) {
        result.append(QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(value), zone).toString(format));
    }
    return result;
}

QTimeZone warsaw()
{
    return QTimeZone{QByteArrayLiteral("Europe/Warsaw")};
}

}

class CalendarTicksTest : public QObject {
    Q_OBJECT

private slots:
    void ticksFallOnTheClockAndCalendar_data();
    void ticksFallOnTheClockAndCalendar();
    void stepNeverGoesBelowTheMinimum();
    void minimumCanLeaveNoTickInView();
    void repeatedHourIsTickedTwice();
    void hourAfterHalfHourClockChangeIsRound();
    void missingHourIsSkipped();
    void dayWithoutMidnightStartsAtItsFirstMoment();
    void monthWithoutMidnightStartsAtItsFirstMoment();
    void skippedDayIsNotTickedTwice();
    void subticksDivideEachIntervalEvenly();
    void roundedSpanKeepsTheStep();
    void tooManyTicksAreNeverPlaced();
    void unsupportedInputReturnsNothing_data();
    void unsupportedInputReturnsNothing();
};

void CalendarTicksTest::ticksFallOnTheClockAndCalendar_data()
{
    QTest::addColumn<QString>("low");
    QTest::addColumn<QString>("high");
    QTest::addColumn<QString>("format");
    QTest::addColumn<qreal>("expectedStep");
    QTest::addColumn<QStringList>("expected");

    QTest::newRow("milliseconds") << "2026-06-01 09:00:00.003" << "2026-06-01 09:00:00.011" << "ss.zzz" << 2.0
                                  << QStringList{"00.004", "00.006", "00.008", "00.010"};
    QTest::newRow("seconds") << "2026-06-01 09:00:00.000" << "2026-06-01 09:01:10.000" << "HH:mm:ss" << 15.0 * kSecond
                             << QStringList{"09:00:00", "09:00:15", "09:00:30", "09:00:45", "09:01:00"};
    QTest::newRow("five-minutes") << "2026-06-01 09:00:00.000" << "2026-06-01 09:05:00.000" << "HH:mm:ss" << kMinute
                                  << QStringList{"09:00:00", "09:01:00", "09:02:00", "09:03:00", "09:04:00", "09:05:00"};
    QTest::newRow("hour") << "2026-06-01 09:01:40.000" << "2026-06-01 10:01:40.000" << "HH:mm:ss" << 15.0 * kMinute
                          << QStringList{"09:15:00", "09:30:00", "09:45:00", "10:00:00"};
    QTest::newRow("day") << "2026-06-01 00:00:00.000" << "2026-06-02 00:00:00.000" << "d HH:mm" << 6.0 * kHour
                         << QStringList{"1 00:00", "1 06:00", "1 12:00", "1 18:00", "2 00:00"};
    QTest::newRow("week") << "2026-06-01 09:00:00.000" << "2026-06-08 09:00:00.000" << "d HH:mm" << 2.0 * kDay
                          << QStringList{"2 00:00", "4 00:00", "6 00:00", "8 00:00"};
    QTest::newRow("month") << "2026-01-01 00:00:00.000" << "2026-02-01 00:00:00.000" << "ddd d MMM HH:mm" << 7.0 * kDay
                           << QStringList{"Mon 5 Jan 00:00", "Mon 12 Jan 00:00", "Mon 19 Jan 00:00", "Mon 26 Jan 00:00"};
    QTest::newRow("quarter-over-clock-change") << "2026-01-01 00:00:00.000" << "2026-05-01 00:00:00.000" << "d MMM HH:mm" << 30.0 * kDay
                                               << QStringList{"1 Jan 00:00", "1 Feb 00:00", "1 Mar 00:00", "1 Apr 00:00", "1 May 00:00"};
    QTest::newRow("year") << "2026-01-01 00:00:00.000" << "2027-01-01 00:00:00.000" << "d MMM yyyy HH:mm" << 90.0 * kDay
                          << QStringList{"1 Jan 2026 00:00", "1 Apr 2026 00:00", "1 Jul 2026 00:00", "1 Oct 2026 00:00", "1 Jan 2027 00:00"};
    QTest::newRow("before-the-epoch") << "1961-03-01 00:00:00.000" << "1966-02-01 00:00:00.000" << "yyyy-MM-dd HH:mm" << 365.0 * kDay
                                      << QStringList{"1962-01-01 00:00", "1963-01-01 00:00", "1964-01-01 00:00", "1965-01-01 00:00", "1966-01-01 00:00"};
    QTest::newRow("decades") << "1995-06-01 00:00:00.000" << "2026-06-01 00:00:00.000" << "yyyy-MM-dd HH:mm" << 3650.0 * kDay
                             << QStringList{"2000-01-01 00:00", "2010-01-01 00:00", "2020-01-01 00:00"};
}

void CalendarTicksTest::ticksFallOnTheClockAndCalendar()
{
    QFETCH(const QString, low);
    QFETCH(const QString, high);
    QFETCH(const QString, format);
    QFETCH(const qreal, expectedStep);
    QFETCH(const QStringList, expected);
    const auto zone = warsaw();
    QVERIFY(zone.isValid());

    const auto ticks = calendarTickValues({toEpoch(low, zone), toEpoch(high, zone), 5, 0, 0.0, zone});

    QVERIFY(ticks);
    QCOMPARE(ticks->step, expectedStep);
    QVERIFY(!ticks->logScale);
    QCOMPARE(toLocal(ticks->majorValues, format, zone), expected);
}

void CalendarTicksTest::stepNeverGoesBelowTheMinimum()
{
    const auto zone = QTimeZone::utc();
    const auto low = toEpoch(QStringLiteral("2026-06-01 09:00:00.000"), zone);

    const auto ticks = calendarTickValues({low, low + 2.0 * kMinute, 5, 0, kMinute, zone});

    QVERIFY(ticks);
    QCOMPARE(ticks->majorValues, (QList<qreal>{low, low + kMinute, low + 2.0 * kMinute}));
}

void CalendarTicksTest::minimumCanLeaveNoTickInView()
{
    const auto zone = QTimeZone::utc();
    const auto minute = toEpoch(QStringLiteral("2026-06-01 09:00:00.000"), zone);

    const auto ticks = calendarTickValues({minute + 10.0 * kSecond, minute + 50.0 * kSecond, 5, 1, kMinute, zone});

    QVERIFY(ticks);
    QVERIFY(ticks->majorValues.isEmpty());
    QCOMPARE(ticks->subtickValues, (QList<qreal>{minute + 30.0 * kSecond}));
}

void CalendarTicksTest::repeatedHourIsTickedTwice()
{
    const auto zone = warsaw();
    const auto midnight = toEpoch(QStringLiteral("2026-10-25 00:00:00.000"), zone);

    const auto ticks = calendarTickValues({midnight, midnight + 5.0 * kHour, 5, 0, 0.0, zone});

    QVERIFY(ticks);
    QCOMPARE(toLocal(ticks->majorValues, QStringLiteral("HH:mm"), zone), (QStringList{"00:00", "01:00", "02:00", "02:00", "03:00", "04:00"}));
    QCOMPARE(ticks->majorValues.at(3) - ticks->majorValues.at(2), kHour);
}

void CalendarTicksTest::hourAfterHalfHourClockChangeIsRound()
{
    const auto zone = QTimeZone{QByteArrayLiteral("Australia/Lord_Howe")};
    QVERIFY(zone.isValid());
    const auto midnight = toEpoch(QStringLiteral("2026-10-04 00:00:00.000"), zone);

    const auto ticks = calendarTickValues({midnight, midnight + 4.0 * kHour, 4, 0, 0.0, zone});

    QVERIFY(ticks);
    QCOMPARE(toLocal(ticks->majorValues, QStringLiteral("HH:mm"), zone), (QStringList{"00:00", "01:00", "03:00", "04:00"}));
}

void CalendarTicksTest::missingHourIsSkipped()
{
    const auto zone = warsaw();
    const auto midnight = toEpoch(QStringLiteral("2026-03-29 00:00:00.000"), zone);

    const auto twoHours = calendarTickValues({midnight, midnight + 7.0 * kHour, 4, 0, 0.0, zone});
    const auto wholeDay = calendarTickValues({midnight, midnight + 23.0 * kHour, 5, 0, 0.0, zone});

    QVERIFY(twoHours);
    QCOMPARE(toLocal(twoHours->majorValues, QStringLiteral("HH:mm"), zone), (QStringList{"00:00", "04:00", "06:00", "08:00"}));
    QVERIFY(wholeDay);
    QCOMPARE(toLocal(wholeDay->majorValues, QStringLiteral("HH:mm"), zone), (QStringList{"00:00", "06:00", "12:00", "18:00", "00:00"}));
}

void CalendarTicksTest::dayWithoutMidnightStartsAtItsFirstMoment()
{
    const auto zone = QTimeZone{QByteArrayLiteral("America/Sao_Paulo")};
    QVERIFY(zone.isValid());

    const auto ticks = calendarTickValues(
        {toEpoch(QStringLiteral("2018-11-02 00:00:00.000"), zone), toEpoch(QStringLiteral("2018-11-06 00:00:00.000"), zone), 5, 0, 0.0, zone});

    QVERIFY(ticks);
    QCOMPARE(toLocal(ticks->majorValues, QStringLiteral("d HH:mm"), zone), (QStringList{"2 00:00", "3 00:00", "4 01:00", "5 00:00", "6 00:00"}));
    constexpr auto kClockChange = qreal{1541300400000.0}; // 2018-11-04 03:00:00 UTC
    QCOMPARE(ticks->majorValues.at(2), kClockChange);
}

void CalendarTicksTest::monthWithoutMidnightStartsAtItsFirstMoment()
{
    const auto zone = QTimeZone{QByteArrayLiteral("America/Asuncion")};
    QVERIFY(zone.isValid());

    const auto ticks = calendarTickValues(
        {toEpoch(QStringLiteral("2017-08-01 00:00:00.000"), zone), toEpoch(QStringLiteral("2017-12-01 00:00:00.000"), zone), 5, 0, 0.0, zone});

    QVERIFY(ticks);
    QCOMPARE(toLocal(ticks->majorValues, QStringLiteral("d MMM HH:mm"), zone),
        (QStringList{"1 Aug 00:00", "1 Sep 00:00", "1 Oct 01:00", "1 Nov 00:00", "1 Dec 00:00"}));
    constexpr auto kClockChange = qreal{1506830400000.0}; // 2017-10-01 04:00:00 UTC
    QCOMPARE(ticks->majorValues.at(2), kClockChange);
}

void CalendarTicksTest::skippedDayIsNotTickedTwice()
{
    // Samoa went from 29 to 31 December 2011. Windows time zone data has no such gap, so only the order is checked.
    const auto zone = QTimeZone{QByteArrayLiteral("Pacific/Apia")};
    QVERIFY(zone.isValid());

    const auto ticks = calendarTickValues(
        {toEpoch(QStringLiteral("2011-12-29 00:00:00.000"), zone), toEpoch(QStringLiteral("2012-01-01 00:00:00.000"), zone), 10, 0, 0.0, zone});

    QVERIFY(ticks);
    QVERIFY(ticks->step < kDay);
    const auto& values = ticks->majorValues;
    QVERIFY(values.size() > 1);
    QVERIFY(std::adjacent_find(values.cbegin(), values.cend(), std::greater_equal<>{}) == values.cend());
}

void CalendarTicksTest::subticksDivideEachIntervalEvenly()
{
    const auto zone = QTimeZone::utc();
    const auto epoch = [&zone](const char* local) { return toEpoch(QString::fromLatin1(local), zone); };

    // Months of 31 and 28 days, with the view starting and ending between ticks.
    const auto ticks = calendarTickValues({epoch("2026-01-10 00:00:00.000"), epoch("2026-03-20 00:00:00.000"), 3, 1, 0.0, zone});

    QVERIFY(ticks);
    QCOMPARE(ticks->majorValues, (QList<qreal>{epoch("2026-02-01 00:00:00.000"), epoch("2026-03-01 00:00:00.000")}));
    QCOMPARE(ticks->subtickValues, (QList<qreal>{epoch("2026-01-16 12:00:00.000"), epoch("2026-02-15 00:00:00.000"), epoch("2026-03-16 12:00:00.000")}));
}

void CalendarTicksTest::roundedSpanKeepsTheStep()
{
    // Panning rounds each bound to the spacing of doubles, 0.00024 ms here, so the span is off by that much.
    const auto low = qreal{1.78e12};
    constexpr auto kRounding = qreal{0.000244140625};

    const auto ticks = calendarTickValues({low, low + 5.0 * kSecond + kRounding, 5, 0, 0.0, QTimeZone::utc()});

    QVERIFY(ticks);
    QCOMPARE(ticks->step, kSecond);
}

void CalendarTicksTest::tooManyTicksAreNeverPlaced()
{
    const auto low = toEpoch(QStringLiteral("2026-01-07 05:13:20.000"), warsaw());
    constexpr auto kSpanGrowth = qreal{1.07};
    for (auto span = qreal{20.0}; span < 1e14; span *= kSpanGrowth) {
        const auto ticks = calendarTickValues({low, low + span, 5, 0, 0.0, warsaw()});
        QVERIFY(ticks);
        QVERIFY2(!ticks->majorValues.isEmpty() && ticks->majorValues.size() <= 6,
            qPrintable(QStringLiteral("%1 ticks over %2 ms").arg(ticks->majorValues.size()).arg(span)));
    }
}

void CalendarTicksTest::unsupportedInputReturnsNothing_data()
{
    QTest::addColumn<qreal>("low");
    QTest::addColumn<qreal>("high");
    QTest::addColumn<qreal>("minimumStep");
    QTest::addColumn<bool>("validZone");
    QTest::newRow("far-past") << -1e17 << 0.0 << 0.0 << true;
    QTest::newRow("far-future") << 0.0 << 1e17 << 0.0 << true;
    QTest::newRow("infinite-minimum") << 0.0 << 1e12 << std::numeric_limits<qreal>::infinity() << true;
    QTest::newRow("invalid-zone") << 0.0 << 1e12 << 0.0 << false;
}

void CalendarTicksTest::unsupportedInputReturnsNothing()
{
    QFETCH(const qreal, low);
    QFETCH(const qreal, high);
    QFETCH(const qreal, minimumStep);
    QFETCH(const bool, validZone);

    QVERIFY(!calendarTickValues({low, high, 5, 0, minimumStep, validZone ? QTimeZone::utc() : QTimeZone{}}));
}

} // namespace QAccelPlot::Internal

using QAccelPlot::Internal::CalendarTicksTest;

QTEST_GUILESS_MAIN(CalendarTicksTest)

#include "tst_calendar_ticks.moc"
