//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "BenchmarkOptions.hpp"

#include <QtTest/QtTest>

namespace {

QAccelPlotExample::BenchmarkArguments parse(const QStringList& arguments, const bool vsync = true)
{
    return QAccelPlotExample::parseBenchmarkArguments(QStringList{QStringLiteral("lab")} + arguments, vsync);
}

} // namespace

class BenchmarkOptionsTest : public QObject {
    Q_OBJECT

private slots:
    void benchmarkNamesTheReport();
    void readsTheRunSettings();
    void acceptsOptionsWithAnEqualsSign();
    void leavesBenchmarkModeOffWithoutBenchmark();
    void rampStepsThroughThePresets();
    void rampRequiresVsync();
    void rampTakesNoCount();
    void rejectsInvalidValues_data();
    void rejectsInvalidValues();
    void rejectsBenchmarkOptionsWithoutBenchmark();
    void rejectsBenchmarkWithScreenshot();
};

void BenchmarkOptionsTest::benchmarkNamesTheReport()
{
    const auto arguments = parse({QStringLiteral("--benchmark"), QStringLiteral("report.json")});
    QVERIFY(arguments.error.isEmpty());
    QVERIFY(arguments.options);
    const auto options = arguments.options.value_or(QAccelPlotExample::BenchmarkOptions{});
    QCOMPARE(options.outputPath, QStringLiteral("report.json"));
    QVERIFY(!options.recordCount);
    QVERIFY(!options.seriesCount);
    QVERIFY(!options.ingestion);
    QCOMPARE(options.warmUpSeconds, 3.0);
    QCOMPARE(options.runSeconds, 10.0);
    QVERIFY(!options.ramp);
}

void BenchmarkOptionsTest::readsTheRunSettings()
{
    const auto arguments = parse({QStringLiteral("--benchmark"), QStringLiteral("out/report.json"), QStringLiteral("--count"), QStringLiteral("20000000"),
        QStringLiteral("--series"), QStringLiteral("10"), QStringLiteral("--ingestion"), QStringLiteral("floatPost"), QStringLiteral("--warm-up-seconds"),
        QStringLiteral("1.5"), QStringLiteral("--run-seconds"), QStringLiteral("20")});
    QVERIFY2(arguments.error.isEmpty(), qPrintable(arguments.error));
    QVERIFY(arguments.options);
    const auto options = arguments.options.value_or(QAccelPlotExample::BenchmarkOptions{});
    QCOMPARE(options.recordCount, std::optional<std::int64_t>{20'000'000});
    QCOMPARE(options.seriesCount, std::optional<int>{10});
    QCOMPARE(options.ingestion, std::optional<QString>{QStringLiteral("floatPost")});
    QCOMPARE(options.warmUpSeconds, 1.5);
    QCOMPARE(options.runSeconds, 20.0);
}

void BenchmarkOptionsTest::acceptsOptionsWithAnEqualsSign()
{
    const auto arguments = parse({QStringLiteral("--benchmark=report.json"), QStringLiteral("--count=1000"), QStringLiteral("--warm-up-seconds=0")});
    QVERIFY2(arguments.error.isEmpty(), qPrintable(arguments.error));
    QVERIFY(arguments.options);
    const auto options = arguments.options.value_or(QAccelPlotExample::BenchmarkOptions{});
    QCOMPARE(options.outputPath, QStringLiteral("report.json"));
    QCOMPARE(options.recordCount, std::optional<std::int64_t>{1000});
    QCOMPARE(options.warmUpSeconds, 0.0);
}

void BenchmarkOptionsTest::leavesBenchmarkModeOffWithoutBenchmark()
{
    const auto arguments = parse({QStringLiteral("--page"), QStringLiteral("heatmapSeries")});
    QVERIFY(arguments.error.isEmpty());
    QVERIFY(!arguments.options);
}

void BenchmarkOptionsTest::rampStepsThroughThePresets()
{
    const auto arguments = parse({QStringLiteral("--benchmark"), QStringLiteral("ramp.json"), QStringLiteral("--ramp")});
    QVERIFY2(arguments.error.isEmpty(), qPrintable(arguments.error));
    QVERIFY(arguments.options.value_or(QAccelPlotExample::BenchmarkOptions{}).ramp);
}

void BenchmarkOptionsTest::rampRequiresVsync()
{
    const auto arguments = parse({QStringLiteral("--benchmark"), QStringLiteral("ramp.json"), QStringLiteral("--ramp"), QStringLiteral("--vsync=off")}, false);
    QVERIFY(!arguments.options);
    QVERIFY(arguments.error.contains(QStringLiteral("--ramp")));
    QVERIFY(arguments.error.contains(QStringLiteral("vsync")));
}

void BenchmarkOptionsTest::rampTakesNoCount()
{
    const auto arguments
        = parse({QStringLiteral("--benchmark"), QStringLiteral("ramp.json"), QStringLiteral("--ramp"), QStringLiteral("--count"), QStringLiteral("1000")});
    QVERIFY(!arguments.options);
    QVERIFY(arguments.error.contains(QStringLiteral("--count")));
}

void BenchmarkOptionsTest::rejectsInvalidValues_data()
{
    QTest::addColumn<QStringList>("extra");
    QTest::addColumn<QString>("named");
    QTest::newRow("missing path") << QStringList{} << QStringLiteral("--benchmark");
    QTest::newRow("count zero") << QStringList{QStringLiteral("--count=0")} << QStringLiteral("--count");
    QTest::newRow("count text") << QStringList{QStringLiteral("--count=many")} << QStringLiteral("--count");
    QTest::newRow("series zero") << QStringList{QStringLiteral("--series=0")} << QStringLiteral("--series");
    QTest::newRow("ingestion") << QStringList{QStringLiteral("--ingestion=floatPush")} << QStringLiteral("floatPush");
    QTest::newRow("negative warm-up") << QStringList{QStringLiteral("--warm-up-seconds=-1")} << QStringLiteral("--warm-up-seconds");
    QTest::newRow("zero run") << QStringList{QStringLiteral("--run-seconds=0")} << QStringLiteral("--run-seconds");
    QTest::newRow("infinite run") << QStringList{QStringLiteral("--run-seconds=inf")} << QStringLiteral("--run-seconds");
}

void BenchmarkOptionsTest::rejectsInvalidValues()
{
    QFETCH(const QStringList, extra);
    QFETCH(const QString, named);
    // Without extra arguments, --benchmark is the last argument and has no value.
    const auto path = extra.isEmpty() ? QStringList{} : QStringList{QStringLiteral("report.json")};
    const auto arguments = parse(extra + QStringList{QStringLiteral("--benchmark")} + path);
    QVERIFY(!arguments.options);
    QVERIFY2(arguments.error.contains(named), qPrintable(arguments.error));
}

void BenchmarkOptionsTest::rejectsBenchmarkOptionsWithoutBenchmark()
{
    const auto arguments = parse({QStringLiteral("--run-seconds"), QStringLiteral("5")});
    QVERIFY(!arguments.options);
    QVERIFY(arguments.error.contains(QStringLiteral("--run-seconds")));
    QVERIFY(arguments.error.contains(QStringLiteral("--benchmark")));
}

void BenchmarkOptionsTest::rejectsBenchmarkWithScreenshot()
{
    const auto arguments = parse({QStringLiteral("--benchmark"), QStringLiteral("report.json"), QStringLiteral("--screenshot"), QStringLiteral("shot.png")});
    QVERIFY(!arguments.options);
    QVERIFY(arguments.error.contains(QStringLiteral("--screenshot")));
}

QTEST_GUILESS_MAIN(BenchmarkOptionsTest)
#include "tst_benchmark_options.moc"
