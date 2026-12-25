//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include <QAccelPlot/inspection/SeriesInspection.hpp>
#include <QAccelPlot/series/LineCurve.hpp>
#include <QAccelPlot/series/PointCloud.hpp>

#include <QQmlComponent>
#include <QQmlContext>
#include <QQmlEngine>
#include <QRegularExpression>
#include <QtTest>

#include <memory>

using namespace QAccelPlot;

namespace {

// Returns the stored data points as text, such as "1,2 nan,4".
QString storedDataPoints(const PlotSeries& series)
{
    auto texts = QStringList{};
    for (auto index = 0; index < series.count(); ++index) {
        const auto dataPoint = series.inspection()->dataPointAt(index);
        texts.append(QString::number(dataPoint.x, 'g', 17) + QLatin1Char(',') + QString::number(dataPoint.y, 'g', 17));
    }
    return texts.join(QLatin1Char(' '));
}

// Collects the warnings logged while it is in scope, from Qt too. QTest::failOnWarning() is new in Qt 6.3.
class Warnings {
public:
    Warnings()
    {
        list().clear();
        previousHandler() = qInstallMessageHandler(&Warnings::handle);
    }

    ~Warnings()
    {
        qInstallMessageHandler(previousHandler());
    }
    Q_DISABLE_COPY_MOVE(Warnings)

    static QStringList& list()
    {
        static auto warnings = QStringList{};
        return warnings;
    }

private:
    static QtMessageHandler& previousHandler()
    {
        static auto handler = QtMessageHandler{};
        return handler;
    }

    static void handle(const QtMsgType type, const QMessageLogContext& context, const QString& message)
    {
        if (type == QtWarningMsg) {
            list().append(message);
        } else {
            previousHandler()(type, context, message);
        }
    }
};

}

// The lists of data points that C++ code passes to QML.
class CppPoints : public QObject {
    Q_OBJECT
    Q_PROPERTY(QList<QPointF> points READ points CONSTANT)
    Q_PROPERTY(QVariantList variants READ variants CONSTANT)
    Q_PROPERTY(QVariantList rows READ rows CONSTANT)

public:
    QList<QPointF> points() const
    {
        return {{1.0, 2.0}, {3.0, 4.0}};
    }

    QVariantList variants() const
    {
        const auto map = QVariantMap{{QStringLiteral("x"), 5.0}, {QStringLiteral("y"), 6.0}};
        return {QPointF{1.0, 2.0}, QPoint{3, 4}, map};
    }

    QVariantList rows() const
    {
        const auto numbers = QList<double>{1.0, 2.0};
        const auto texts = QStringList{QStringLiteral("3"), QStringLiteral("4")};
        return {QVariant::fromValue(numbers), QVariant::fromValue(texts)};
    }
};

// Calls setData() from QML, because what a JavaScript value arrives as is up to Qt.
class TestPointListsQml : public QObject {
    Q_OBJECT
private slots:
    void readableListsAreStored_data();
    void readableListsAreStored();
    void unreadableDataPointsAreNaN_data();
    void unreadableDataPointsAreNaN();
    void otherArgumentsKeepTheData_data();
    void otherArgumentsKeepTheData();

private:
    // Creates a LineCurve and a PointCloud that run \a script once complete.
    std::unique_ptr<QObject> createSeries(const QString& script);

    QQmlEngine engine_;
    CppPoints cppPoints_;
};

std::unique_ptr<QObject> TestPointListsQml::createSeries(const QString& script)
{
    engine_.rootContext()->setContextProperty(QStringLiteral("cpp"), &cppPoints_);
    auto component = QQmlComponent{&engine_};
    component.setData(QStringLiteral(R"(
        import QtQuick
        import QAccelPlot as QAccelPlot
        Item {
            QtObject { id: item; property real x: 1; property real y: 2 }
            QAccelPlot.LineCurve { objectName: "curve"; Component.onCompleted: { %1 } }
            QAccelPlot.PointCloud { objectName: "cloud"; Component.onCompleted: { %1 } }
        }
    )")
                          .arg(script)
                          .toUtf8(),
        QUrl{});
    auto object = std::unique_ptr<QObject>{component.create()};
    if (!object) {
        qCritical() << component.errorString();
    }
    return object;
}

void TestPointListsQml::readableListsAreStored_data()
{
    QTest::addColumn<QString>("arguments");
    QTest::addColumn<QString>("expected");

    QTest::newRow("points") << "[Qt.point(1, 2), Qt.point(3, 4)]" << "1,2 3,4";
    QTest::newRow("pairs") << "[[1, 2], [3, 4]]" << "1,2 3,4";
    QTest::newRow("objects") << "[{ x: 1, y: 2 }, { x: 3, y: 4 }]" << "1,2 3,4";
    QTest::newRow("mixed") << "[Qt.point(1, 2), [3, 4], { x: 5, y: 6 }]" << "1,2 3,4 5,6";
    QTest::newRow("other types with x and y") << "[Qt.vector2d(1, 2), item]" << "1,2 1,2";
    QTest::newRow("numeric text") << "[['1', '2.5']]" << "1,2.5";
    QTest::newRow("empty") << "[]" << "";
    QTest::newRow("C++ points") << "cpp.points" << "1,2 3,4";
    QTest::newRow("C++ variants") << "cpp.variants" << "1,2 3,4 5,6";
    QTest::newRow("C++ rows") << "cpp.rows" << "1,2 3,4";
    QTest::newRow("two arrays") << "[1, 3], [2, 4]" << "1,2 3,4";
    QTest::newRow("uneven arrays") << "[1, 3, 5], [2, 4]" << "1,2 3,4";
    // 2024-01-01, at 00:00 UTC.
    QTest::newRow("date in a pair") << "[[new Date(Date.UTC(2024, 0, 1)), 2]]" << "1704067200000,2";
    QTest::newRow("date in an object") << "[{ x: new Date(Date.UTC(2024, 0, 1)), y: 2 }]" << "1704067200000,2";
    QTest::newRow("date in an array") << "[new Date(Date.UTC(2024, 0, 1))], [2]" << "1704067200000,2";
    QTest::newRow("null data point") << "[[1, 2], null, [5, 6]]" << "1,2 nan,nan 5,6";
    QTest::newRow("null coordinates") << "[[1, null], { x: 2, y: null }]" << "1,nan 2,nan";
    QTest::newRow("null in an array") << "[1, 2], [null, 4]" << "1,nan 2,4";
    QTest::newRow("NaN") << "[[1, NaN], Qt.point(2, NaN)]" << "1,nan 2,nan";
}

void TestPointListsQml::readableListsAreStored()
{
    QFETCH(const QString, arguments);
    QFETCH(const QString, expected);

    const auto warnings = Warnings{};
    const auto series = createSeries(QStringLiteral("setData(%1)").arg(arguments));
    QVERIFY(series);
    QCOMPARE(storedDataPoints(*series->findChild<LineCurve*>()), expected);
    QCOMPARE(storedDataPoints(*series->findChild<PointCloud*>()), expected);
    QCOMPARE(Warnings::list(), QStringList{});
}

void TestPointListsQml::unreadableDataPointsAreNaN_data()
{
    QTest::addColumn<QString>("arguments");
    QTest::addColumn<QString>("expected");
    QTest::addColumn<int>("firstUnreadable");

    QTest::newRow("numbers") << "[4, 7, 5]" << "nan,nan nan,nan nan,nan" << 0;
    QTest::newRow("undefined") << "[[1, 2], undefined]" << "1,2 nan,nan" << 1;
    QTest::newRow("text") << "[[1, 2], 'a']" << "1,2 nan,nan" << 1;
    QTest::newRow("other keys") << "[{ time: 1, value: 2 }]" << "nan,nan" << 0;
    QTest::newRow("missing key") << "[{ x: 1, y: 2 }, { x: 3 }]" << "1,2 3,nan" << 1;
    QTest::newRow("text coordinate") << "[[1, 2], [3, 'a'], ['b', 4]]" << "1,2 3,nan nan,4" << 1;
    QTest::newRow("one item") << "[[1]]" << "nan,nan" << 0;
    QTest::newRow("three items") << "[[1, 2, 3]]" << "nan,nan" << 0;
    QTest::newRow("invalid date") << "[[new Date('x'), 2]]" << "nan,2" << 0;
    QTest::newRow("undefined in an array") << "[1, 2], [3, undefined]" << "1,3 2,nan" << 1;
    QTest::newRow("points and values") << "[Qt.point(1, 2)], [5]" << "nan,5" << 0;
}

void TestPointListsQml::unreadableDataPointsAreNaN()
{
    QFETCH(const QString, arguments);
    QFETCH(const QString, expected);
    QFETCH(const int, firstUnreadable);

    const auto warnings = Warnings{};
    const auto series = createSeries(QStringLiteral("setData(%1)").arg(arguments));
    QVERIFY(series);
    QCOMPARE(storedDataPoints(*series->findChild<LineCurve*>()), expected);
    QCOMPARE(storedDataPoints(*series->findChild<PointCloud*>()), expected);
    // One warning per call, naming the first unreadable data point.
    QCOMPARE(Warnings::list().size(), 2);
    const auto pattern = QStringLiteral("(LineCurve|PointCloud) cannot read .*data point %1\\b").arg(firstUnreadable);
    for (const auto& warning : Warnings::list()) {
        QVERIFY2(warning.contains(QRegularExpression{pattern}), qPrintable(warning));
    }
}

void TestPointListsQml::otherArgumentsKeepTheData_data()
{
    QTest::addColumn<QString>("arguments");

    QTest::newRow("undefined") << "undefined";
    QTest::newRow("null") << "null";
    QTest::newRow("number") << "5";
    QTest::newRow("text") << "'abc'";
    QTest::newRow("one point") << "Qt.point(1, 2)";
    QTest::newRow("typed array") << "new Float64Array([1, 2])";
    QTest::newRow("bytes") << "new ArrayBuffer(4)";
    QTest::newRow("function") << "() => [[1, 2]]";
    QTest::newRow("no y values") << "[1, 2], null";
    QTest::newRow("typed arrays") << "new Float64Array([1]), new Float64Array([2])";
}

void TestPointListsQml::otherArgumentsKeepTheData()
{
    QFETCH(const QString, arguments);

    const auto warnings = Warnings{};
    const auto series = createSeries(QStringLiteral("setData([[7, 8]]); setData(%1)").arg(arguments));
    QVERIFY(series);
    QCOMPARE(storedDataPoints(*series->findChild<LineCurve*>()), QStringLiteral("7,8"));
    QCOMPARE(storedDataPoints(*series->findChild<PointCloud*>()), QStringLiteral("7,8"));
    QCOMPARE(Warnings::list().size(), 2);
    for (const auto& warning : Warnings::list()) {
        QVERIFY2(warning.contains(QStringLiteral("the data is unchanged")), qPrintable(warning));
    }
}

QTEST_MAIN(TestPointListsQml)
#include "tst_point_lists_qml.moc"
