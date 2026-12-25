//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/axis/AxisTicker.hpp"
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"
#include "QAccelPlot/formatters/NumericTickLabelFormatter.hpp"
#include "QAccelPlot/formatters/TextTickLabelFormatter.hpp"

#include <QDateTime>
#include <QJSEngine>
#include <QSignalSpy>
#include <QtTest/QtTest>

#include <cmath>
#include <limits>
#include <memory>

namespace {

/// Returns a single label for any tick set, whatever its size.
class WrongCountTickLabelFormatter final : public QAccelPlot::TickLabelFormatter {
protected:
    QString doFormat([[maybe_unused]] qreal value, [[maybe_unused]] qreal tickStep) const override
    {
        return {};
    }

    QAccelPlot::TickSetLabels doFormatTicks([[maybe_unused]] const QAccelPlot::TickSet& tickSet) const override
    {
        return {{QStringLiteral("only")}, QString{}, {}};
    }
};

QStringList tickLabels(const QAccelPlot::AxisTicks& ticks)
{
    auto labels = QStringList{};
    for (const auto& tick : ticks.majorTicks) {
        labels.append(tick.label);
    }
    return labels;
}

} // namespace

class TestFormatters : public QObject {
    Q_OBJECT

private slots:
    void numericFormat_data();
    void numericFormat();
    void numericLogTick_data();
    void numericLogTick();
    void tickLabelCallback_logTickReceivesValueAsStep();

    void datetime_rejectsUnrepresentableMilliseconds_data();
    void datetime_rejectsUnrepresentableMilliseconds();
    void datetime_defaultFormat();
    void datetime_customFormat();
    void datetime_formatChanged_emitsSignal();

    void textFormat_data();
    void textFormat();
    void text_labelsChanged_emitsSignal();
    void minimumTickStep_textFormatterKeepsWholeNumbers();
    void minimumTickStep_dateTimeFollowsTheFormat_data();
    void minimumTickStep_dateTimeFollowsTheFormat();
    void minimumTickStep_dateTimeIgnoresTheFormatForACallback();

    void ticker_formatterPropertyChange_emitsSignal();
    void ticker_formatterReplacement_emitsSignal();
    void ticker_nullFormatter_usesDefault();
    void ticker_destroyedFormatter_usesDefault();

    void tickLabelCallback_receivesValueAndTickStep();
    void tickLabelCallback_errorFallsBackToFormatter();
    void tickLabel_nonCallableIsIgnored();
    void tickLabel_changeEmitsFormatChanged();

    void formatTicks_defaultFormatsEachTick();
    void formatTicks_defaultGivesBoundAndRoundLabelsOneStep();
    void formatTicks_defaultLogScaleFormatsEachDecade();
    void formatTicks_defaultUsesTickLabelCallback();
    void formatTicks_defaultHasNoUnitText();
    void formatTicks_labelCountMatchesTickCount();

    void decimals_defaultsToAutomatic();
    void decimals_changeEmitsSignals();
    void decimals_resetRestoresAutomatic();
    void decimals_negativeValueResets();
    void decimals_pinsLinearTickLabels_data();
    void decimals_pinsLinearTickLabels();
    void decimals_ignoredByLogDecades();
    void decimals_ignoredByDateTimeAndTextFormatters();
    void decimals_ignoredByTickLabelCallback();
    void decimals_ignoredByFormatValue();
};

void TestFormatters::numericFormat_data()
{
    QTest::addColumn<qreal>("value");
    QTest::addColumn<qreal>("tickStep");
    QTest::addColumn<QString>("expected");

    QTest::newRow("fractional-step") << 1.23456 << 0.1 << QStringLiteral("1.2");
    QTest::newRow("zero-step") << 1.5 << 0.0 << QStringLiteral("1.5");
    QTest::newRow("infinite-step") << 1.5 << qInf() << QStringLiteral("1.5");
    QTest::newRow("large-step") << 1000.0 << 10.0 << QStringLiteral("1000");
    QTest::newRow("negative-value") << -0.5 << 0.1 << QStringLiteral("-0.5");
    QTest::newRow("zero-value") << 0.0 << 10.0 << QStringLiteral("0");
    QTest::newRow("very-small-step") << 0.123456789 << 1e-4 << QStringLiteral("0.1235");
    QTest::newRow("tiny-negative-rounds-to-positive-zero") << -1e-10 << 0.1 << QStringLiteral("0.0");
    QTest::newRow("five-step") << 15.0 << 5.0 << QStringLiteral("15");
    QTest::newRow("quarter-step") << 0.75 << 0.25 << QStringLiteral("0.75");
    QTest::newRow("negative-step") << 2.0 << -1.0 << QStringLiteral("2.0");
    QTest::newRow("nan-step") << 3.0 << qQNaN() << QStringLiteral("3.0");

    // Nice steps produced by AxisTickPainter::computeNiceStep (1, 2, 5 x 10^n) and
    // other terminating steps get exactly the decimals needed to write the step.
    QTest::newRow("step-100") << 300.0 << 100.0 << QStringLiteral("300");
    QTest::newRow("step-10") << 20.0 << 10.0 << QStringLiteral("20");
    QTest::newRow("step-5") << 10.0 << 5.0 << QStringLiteral("10");
    QTest::newRow("step-2") << 4.0 << 2.0 << QStringLiteral("4");
    QTest::newRow("step-1") << 2.0 << 1.0 << QStringLiteral("2");
    QTest::newRow("step-0.5") << 1.0 << 0.5 << QStringLiteral("1.0");
    QTest::newRow("step-0.2") << 0.4 << 0.2 << QStringLiteral("0.4");
    QTest::newRow("step-0.1") << 0.2 << 0.1 << QStringLiteral("0.2");
    QTest::newRow("step-0.25") << 0.75 << 0.25 << QStringLiteral("0.75");
    QTest::newRow("step-0.05") << 0.15 << 0.05 << QStringLiteral("0.15");
    QTest::newRow("step-0.01") << 0.03 << 0.01 << QStringLiteral("0.03");
    QTest::newRow("step-2.5") << 7.5 << 2.5 << QStringLiteral("7.5");

    // Steps carrying floating-point noise must not gain an extra decimal place.
    QTest::newRow("noisy-step-0.1-add") << 0.3 << (0.1 + 0.2 - 0.2) << QStringLiteral("0.3");
    QTest::newRow("noisy-step-0.1-mul") << 0.3 << (3.0 * 0.1 / 3.0) << QStringLiteral("0.3");
    QTest::newRow("noisy-step-0.3") << 0.6 << (0.1 + 0.2) << QStringLiteral("0.6");
    QTest::newRow("noisy-step-0.001") << 0.002 << (0.1 * 0.01) << QStringLiteral("0.002");

    // A non-terminating step is cut off two places past its leading digit.
    QTest::newRow("non-terminating-step") << (2.0 / 3.0) << (1.0 / 3.0) << QStringLiteral("0.667");
}

void TestFormatters::numericFormat()
{
    QFETCH(const qreal, value);
    QFETCH(const qreal, tickStep);
    QFETCH(const QString, expected);

    const auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    QCOMPARE(formatter.format(value, tickStep), expected);
}

void TestFormatters::numericLogTick_data()
{
    QTest::addColumn<qreal>("value");
    QTest::addColumn<QString>("expected");

    QTest::newRow("1e-3") << 0.001 << QStringLiteral("10\u207B\u00B3");
    QTest::newRow("1e-2") << 0.01 << QStringLiteral("10\u207B\u00B2");
    QTest::newRow("1e-1") << 0.1 << QStringLiteral("10\u207B\u00B9");
    QTest::newRow("1e0") << 1.0 << QStringLiteral("10\u2070");
    QTest::newRow("1e1") << 10.0 << QStringLiteral("10\u00B9");
    QTest::newRow("1e2") << 100.0 << QStringLiteral("10\u00B2");
    QTest::newRow("1e12") << 1e12 << QStringLiteral("10\u00B9\u00B2");
    QTest::newRow("1e-12") << 1e-12 << QStringLiteral("10\u207B\u00B9\u00B2");
    QTest::newRow("pow-negative-exponent") << std::pow(10.0, -5) << QStringLiteral("10\u207B\u2075");
    QTest::newRow("non-decade") << 50.0 << QStringLiteral("50");
}

void TestFormatters::numericLogTick()
{
    QFETCH(const qreal, value);
    QFETCH(const QString, expected);

    const auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    QCOMPARE(formatter.formatLogTick(value), expected);
}

void TestFormatters::tickLabelCallback_logTickReceivesValueAsStep()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value, tickStep) { return value + '/' + tickStep; })")));

    QCOMPARE(formatter.formatLogTick(100.0), QStringLiteral("100/100"));
}

void TestFormatters::datetime_rejectsUnrepresentableMilliseconds_data()
{
    QTest::addColumn<qreal>("value");
    QTest::newRow("nan") << qQNaN();
    QTest::newRow("positive-infinity") << qInf();
    QTest::newRow("negative-infinity") << -qInf();
    QTest::newRow("large-positive") << qreal{1e20};
    QTest::newRow("large-negative") << qreal{-1e20};
    QTest::newRow("rounded-int64-max") << static_cast<qreal>(std::numeric_limits<qint64>::max());
    QTest::newRow("below-int64-min") << std::nextafter(static_cast<qreal>(std::numeric_limits<qint64>::min()), -qInf());
}

void TestFormatters::datetime_rejectsUnrepresentableMilliseconds()
{
    QFETCH(const qreal, value);
    const auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    QVERIFY(formatter.format(value, 1.0).isEmpty());
    QVERIFY(formatter.formatLogTick(value).isEmpty());
}

void TestFormatters::datetime_defaultFormat()
{
    const auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    const auto milliseconds = qint64{1000000000000};
    const auto expected = QDateTime::fromMSecsSinceEpoch(milliseconds).toString(QStringLiteral("yyyy-MM-dd HH:mm:ss"));
    QCOMPARE(formatter.format(static_cast<qreal>(milliseconds), 1.0), expected);
}

void TestFormatters::datetime_customFormat()
{
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    formatter.setDateTimeFormat(QStringLiteral("yyyy"));
    const auto expected = QDateTime::fromMSecsSinceEpoch(0).toString(QStringLiteral("yyyy"));
    QCOMPARE(formatter.format(0.0, 1.0), expected);
}

void TestFormatters::datetime_formatChanged_emitsSignal()
{
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    auto spy = QSignalSpy{&formatter, &QAccelPlot::DateTimeTickLabelFormatter::dateTimeFormatChanged};
    formatter.setDateTimeFormat(QStringLiteral("dd/MM/yyyy"));
    QCOMPARE(spy.count(), 1);

    formatter.setDateTimeFormat(QStringLiteral("dd/MM/yyyy"));
    QCOMPARE(spy.count(), 1);
}

void TestFormatters::textFormat_data()
{
    QTest::addColumn<QStringList>("labels");
    QTest::addColumn<qreal>("value");
    QTest::addColumn<qreal>("tickStep");
    QTest::addColumn<QString>("expected");

    const auto alphabet = QStringList{QStringLiteral("alpha"), QStringLiteral("beta"), QStringLiteral("gamma")};
    const auto numbers = QStringList{QStringLiteral("zero"), QStringLiteral("one"), QStringLiteral("two")};
    QTest::newRow("first-label") << alphabet << 0.0 << 1.0 << QStringLiteral("alpha");
    QTest::newRow("middle-label") << alphabet << 1.0 << 1.0 << QStringLiteral("beta");
    QTest::newRow("last-label") << alphabet << 2.0 << 1.0 << QStringLiteral("gamma");
    QTest::newRow("out-of-bounds") << QStringList{QStringLiteral("only")} << 5.0 << 1.0 << QString{};
    QTest::newRow("negative-index") << QStringList{QStringLiteral("a"), QStringLiteral("b")} << -1.0 << 1.0 << QString{};
    QTest::newRow("empty-list") << QStringList{} << 0.0 << 1.0 << QString{};
    QTest::newRow("fraction-above-index") << numbers << 1.6 << 0.2 << QString{};
    QTest::newRow("fraction-below-index") << numbers << 0.4 << 0.2 << QString{};
    QTest::newRow("half-between-indices") << numbers << 1.5 << 0.5 << QString{};
    QTest::newRow("small-negative-fraction") << numbers << -0.4 << 0.2 << QString{};
    QTest::newRow("rounding-error-above-index") << numbers << 1.0 + 1e-12 << 0.2 << QStringLiteral("one");
    QTest::newRow("rounding-error-below-index") << numbers << 2.0 - 1e-12 << 0.2 << QStringLiteral("two");
    QTest::newRow("rounding-error-below-first") << numbers << -1e-12 << 0.2 << QStringLiteral("zero");
    QTest::newRow("deep-zoom-step-off-index") << numbers << 1.0 + 1e-7 << 1e-7 << QString{};
    QTest::newRow("non-finite-step") << numbers << 1.0 << qQNaN() << QStringLiteral("one");
    QTest::newRow("zero-step") << numbers << 1.0 << 0.0 << QStringLiteral("one");
    QTest::newRow("past-last-is-out-of-range") << numbers << 3.0 << 1.0 << QString{};
    QTest::newRow("large-positive-index") << numbers << 3e9 << 1.0 << QString{};
    QTest::newRow("large-negative-index") << numbers << -3e9 << 1.0 << QString{};
    QTest::newRow("non-finite-index") << numbers << qQNaN() << 1.0 << QString{};
}

void TestFormatters::textFormat()
{
    QFETCH(const QStringList, labels);
    QFETCH(const qreal, value);
    QFETCH(const qreal, tickStep);
    QFETCH(const QString, expected);

    auto formatter = QAccelPlot::TextTickLabelFormatter{};
    formatter.setLabels(labels);
    QCOMPARE(formatter.format(value, tickStep), expected);
}

void TestFormatters::text_labelsChanged_emitsSignal()
{
    auto formatter = QAccelPlot::TextTickLabelFormatter{};
    auto spy = QSignalSpy{&formatter, &QAccelPlot::TextTickLabelFormatter::labelsChanged};
    formatter.setLabels({QStringLiteral("x")});
    QCOMPARE(spy.count(), 1);

    formatter.setLabels({QStringLiteral("x")});
    QCOMPARE(spy.count(), 1);
}

void TestFormatters::minimumTickStep_textFormatterKeepsWholeNumbers()
{
    QCOMPARE(QAccelPlot::NumericTickLabelFormatter{}.minimumTickStep(), 0.0);
    QCOMPARE(QAccelPlot::TextTickLabelFormatter{}.minimumTickStep(), 1.0);
}

void TestFormatters::minimumTickStep_dateTimeFollowsTheFormat_data()
{
    QTest::addColumn<QString>("format");
    QTest::addColumn<qreal>("expected");
    constexpr auto kSecond = qreal{1000.0};
    constexpr auto kHour = 3600.0 * kSecond;
    constexpr auto kDay = 24.0 * kHour;
    QTest::newRow("default") << QAccelPlot::DateTimeTickLabelFormatter{}.dateTimeFormat() << kSecond;
    QTest::newRow("milliseconds") << "HH:mm:ss.zzz" << 1.0;
    QTest::newRow("minutes") << "HH:mm" << 60.0 * kSecond;
    QTest::newRow("12-hour-clock") << "h ap" << kHour;
    QTest::newRow("hours-with-quoted-text") << "HH 'hours'" << kHour;
    QTest::newRow("days") << "ddd d MMM" << kDay;
    QTest::newRow("months") << "MMM yyyy" << 30.0 * kDay;
    QTest::newRow("years") << "yyyy" << 365.0 * kDay;
    QTest::newRow("no-time") << "'now'" << 0.0;
    QTest::newRow("empty") << "" << 0.0;
}

void TestFormatters::minimumTickStep_dateTimeFollowsTheFormat()
{
    QFETCH(const QString, format);
    QFETCH(const qreal, expected);
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    formatter.setDateTimeFormat(format);
    QCOMPARE(formatter.minimumTickStep(), expected);
}

void TestFormatters::minimumTickStep_dateTimeIgnoresTheFormatForACallback()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value) { return value; })")));
    QCOMPARE(formatter.minimumTickStep(), 0.0);
    formatter.setTickLabel({});
    QVERIFY(formatter.minimumTickStep() > 0.0);
}

void TestFormatters::ticker_formatterPropertyChange_emitsSignal()
{
    auto ticker = QAccelPlot::AxisTicker{};
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    ticker.setTickLabelFormatter(&formatter);
    auto spy = QSignalSpy{&ticker, &QAccelPlot::AxisTicker::tickLabelFormatChanged};

    formatter.setDateTimeFormat(QStringLiteral("hh:mm:ss"));

    QCOMPARE(spy.count(), 1);
}

void TestFormatters::ticker_formatterReplacement_emitsSignal()
{
    auto ticker = QAccelPlot::AxisTicker{};
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    auto spy = QSignalSpy{&ticker, &QAccelPlot::AxisTicker::tickLabelFormatterChanged};

    ticker.setTickLabelFormatter(&formatter);

    QCOMPARE(spy.count(), 1);
}

void TestFormatters::ticker_nullFormatter_usesDefault()
{
    auto ticker = QAccelPlot::AxisTicker{};

    ticker.setTickLabelFormatter(nullptr);

    QVERIFY(ticker.tickLabelFormatter() != nullptr);
    QCOMPARE(ticker.tickLabelFormatter()->format(1.25, 0.25), QStringLiteral("1.25"));
}

void TestFormatters::ticker_destroyedFormatter_usesDefault()
{
    auto ticker = QAccelPlot::AxisTicker{};
    auto formatterChangedSpy = QSignalSpy{&ticker, &QAccelPlot::AxisTicker::tickLabelFormatterChanged};
    auto* formatterAddress = static_cast<QAccelPlot::TickLabelFormatter*>(nullptr);

    {
        auto formatter = std::make_unique<QAccelPlot::DateTimeTickLabelFormatter>();
        formatterAddress = formatter.get();
        ticker.setTickLabelFormatter(formatter.get());
        QCOMPARE(ticker.tickLabelFormatter(), formatterAddress);
    }

    QVERIFY(ticker.tickLabelFormatter() != nullptr);
    QVERIFY(ticker.tickLabelFormatter() != formatterAddress);
    QCOMPARE(formatterChangedSpy.count(), 2);
}

void TestFormatters::tickLabelCallback_receivesValueAndTickStep()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value, tickStep) { return value + '|' + tickStep; })")));

    QCOMPARE(formatter.format(1.5, 0.1), QStringLiteral("1.5|0.1"));
}

void TestFormatters::tickLabelCallback_errorFallsBackToFormatter()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function() { throw new Error('bad label'); })")));

    QCOMPARE(formatter.format(1.25, 0.25), QStringLiteral("1.25"));
}

void TestFormatters::tickLabel_nonCallableIsIgnored()
{
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setTickLabel(QJSValue{QStringLiteral("not a function")});

    QCOMPARE(formatter.format(1.25, 0.25), QStringLiteral("1.25"));
}

void TestFormatters::tickLabel_changeEmitsFormatChanged()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    auto spy = QSignalSpy{&formatter, &QAccelPlot::TickLabelFormatter::formatChanged};

    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value) { return 'v' + value; })")));
    QCOMPARE(spy.count(), 1);
    QCOMPARE(formatter.format(100.0, 1.0), QStringLiteral("v100"));

    formatter.setTickLabel(QJSValue{});
    QCOMPARE(spy.count(), 2);
    QCOMPARE(formatter.format(100.0, 1.0), QStringLiteral("100"));
}

void TestFormatters::formatTicks_defaultFormatsEachTick()
{
    const auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    const auto tickSet = QAccelPlot::TickSet{{0.0, 0.5, 1.0}, 0.0, 1.0, 0.5, false, {}};

    const auto labels = formatter.formatTicks(tickSet).labels;

    QCOMPARE(labels, (QStringList{QStringLiteral("0.0"), QStringLiteral("0.5"), QStringLiteral("1.0")}));
}

void TestFormatters::formatTicks_defaultGivesBoundAndRoundLabelsOneStep()
{
    const auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    const auto tickSet = QAccelPlot::TickSet{{-0.137, 0.0, 0.5, 0.9871}, -0.137, 0.9871, 0.5, false, {true, false, false, true}};

    const auto labels = formatter.formatTicks(tickSet).labels;

    QCOMPARE(labels, (QStringList{QStringLiteral("-0.14"), QStringLiteral("0.00"), QStringLiteral("0.50"), QStringLiteral("0.99")}));
}

void TestFormatters::formatTicks_defaultLogScaleFormatsEachDecade()
{
    const auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    const auto tickSet = QAccelPlot::TickSet{{0.01, 1.0, 100.0}, 0.01, 100.0, 0.0, true, {}};

    const auto labels = formatter.formatTicks(tickSet).labels;

    QCOMPARE(labels, (QStringList{QStringLiteral("10\u207B\u00B2"), QStringLiteral("10\u2070"), QStringLiteral("10\u00B2")}));
}

void TestFormatters::formatTicks_defaultUsesTickLabelCallback()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::TextTickLabelFormatter{};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value, tickStep) { return value + '/' + tickStep; })")));

    const auto linear = formatter.formatTicks(QAccelPlot::TickSet{{1.0, 2.0}, 0.5, 2.5, 1.0, false, {}}).labels;
    const auto log = formatter.formatTicks(QAccelPlot::TickSet{{10.0, 100.0}, 5.0, 200.0, 0.0, true, {}}).labels;

    QCOMPARE(linear, (QStringList{QStringLiteral("1/1"), QStringLiteral("2/1")}));
    QCOMPARE(log, (QStringList{QStringLiteral("10/10"), QStringLiteral("100/100")}));
}

void TestFormatters::formatTicks_defaultHasNoUnitText()
{
    auto text = QAccelPlot::TextTickLabelFormatter{};
    text.setLabels({QStringLiteral("a"), QStringLiteral("b")});
    const auto tickSet = QAccelPlot::TickSet{{0.0, 1.0}, 0.0, 1.0, 1.0, false, {}};

    QVERIFY(QAccelPlot::NumericTickLabelFormatter{}.formatTicks(tickSet).unitText.isEmpty());
    QVERIFY(QAccelPlot::DateTimeTickLabelFormatter{}.formatTicks(tickSet).unitText.isEmpty());
    QVERIFY(text.formatTicks(tickSet).unitText.isEmpty());
}

void TestFormatters::formatTicks_labelCountMatchesTickCount()
{
    const auto formatter = WrongCountTickLabelFormatter{};

    const auto labels = formatter.formatTicks(QAccelPlot::TickSet{{0.0, 1.0, 2.0}, 0.0, 2.0, 1.0, false, {}}).labels;

    QCOMPARE(labels, (QStringList{QStringLiteral("only"), QString{}, QString{}}));
}

void TestFormatters::decimals_defaultsToAutomatic()
{
    QCOMPARE(QAccelPlot::NumericTickLabelFormatter{}.decimals(), -1);
    QCOMPARE(QAccelPlot::AxisTicker{}.tickLabelFormatter()->decimals(), -1);
}

void TestFormatters::decimals_changeEmitsSignals()
{
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    auto decimalsSpy = QSignalSpy{&formatter, &QAccelPlot::TickLabelFormatter::decimalsChanged};
    auto formatSpy = QSignalSpy{&formatter, &QAccelPlot::TickLabelFormatter::formatChanged};

    formatter.setDecimals(2);
    formatter.setDecimals(2);

    QCOMPARE(formatter.decimals(), 2);
    QCOMPARE(decimalsSpy.count(), 1);
    QCOMPARE(formatSpy.count(), 1);
}

void TestFormatters::decimals_resetRestoresAutomatic()
{
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setDecimals(3);
    auto decimalsSpy = QSignalSpy{&formatter, &QAccelPlot::TickLabelFormatter::decimalsChanged};
    const auto property = formatter.metaObject()->property(formatter.metaObject()->indexOfProperty("decimals"));

    QVERIFY(property.reset(&formatter));
    QVERIFY(property.reset(&formatter));

    QCOMPARE(formatter.decimals(), -1);
    QCOMPARE(decimalsSpy.count(), 1);
}

void TestFormatters::decimals_negativeValueResets()
{
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setDecimals(3);

    formatter.setDecimals(-5);

    QCOMPARE(formatter.decimals(), -1);
}

void TestFormatters::decimals_pinsLinearTickLabels_data()
{
    QTest::addColumn<int>("decimals");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("automatic") << -1 << QStringList{"0.0", "0.5", "1.0"};
    QTest::newRow("two") << 2 << QStringList{"0.00", "0.50", "1.00"};
    QTest::newRow("four") << 4 << QStringList{"0.0000", "0.5000", "1.0000"};
}

void TestFormatters::decimals_pinsLinearTickLabels()
{
    QFETCH(const int, decimals);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(2);
    ticker.tickLabelFormatter()->setDecimals(decimals);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 1.0, false, &ticker);

    QCOMPARE(tickLabels(ticks), labels);
}

void TestFormatters::decimals_ignoredByLogDecades()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.tickLabelFormatter()->setDecimals(2);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, true, &ticker);

    QCOMPARE(tickLabels(ticks), (QStringList{"10" + QString{QChar{0x2070}}, "10" + QString{QChar{0x00B9}}, "10" + QString{QChar{0x00B2}}}));
}

void TestFormatters::decimals_ignoredByDateTimeAndTextFormatters()
{
    auto dateTime = QAccelPlot::DateTimeTickLabelFormatter{};
    dateTime.setDateTimeFormat(QStringLiteral("zzz"));
    dateTime.setDecimals(2);
    auto text = QAccelPlot::TextTickLabelFormatter{};
    text.setLabels({QStringLiteral("a"), QStringLiteral("b")});
    text.setDecimals(2);
    const auto tickSet = QAccelPlot::TickSet{{0.0, 1.0}, 0.0, 1.0, 1.0, false, {}};

    QCOMPARE(dateTime.formatTicks(tickSet).labels, (QStringList{QStringLiteral("000"), QStringLiteral("001")}));
    QCOMPARE(text.formatTicks(tickSet).labels, (QStringList{QStringLiteral("a"), QStringLiteral("b")}));
}

void TestFormatters::decimals_ignoredByTickLabelCallback()
{
    auto engine = QJSEngine{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(2);
    ticker.tickLabelFormatter()->setDecimals(2);
    ticker.tickLabelFormatter()->setTickLabel(engine.evaluate(QStringLiteral("(function(value, tickStep) { return 'v' + value; })")));

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 1.0, false, &ticker);

    QCOMPARE(tickLabels(ticks), (QStringList{"v0", "v0.5", "v1"}));
}

void TestFormatters::decimals_ignoredByFormatValue()
{
    auto formatter = QAccelPlot::NumericTickLabelFormatter{};
    formatter.setDecimals(4);

    QCOMPARE(formatter.formatValue(1.23456, 0.01, {}), QStringLiteral("1.23"));
}

QTEST_GUILESS_MAIN(TestFormatters)
#include "tst_formatters.moc"
