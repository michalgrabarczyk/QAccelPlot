//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "InspectionPlotRig.hpp"

#include <QAccelPlot/PlotRectangleZoom.hpp>
#include <QAccelPlot/formatters/TextTickLabelFormatter.hpp>
#include <QAccelPlot/inspection/SelectionTool.hpp>

#include <QKeyEvent>
#include <QSignalSpy>
#include <QtTest>

#include <cmath>
#include <functional>
#include <limits>
#include <memory>
#include <utility>

using namespace QAccelPlot;
using namespace InspectionTest;

namespace {

class MutationFormatter final : public TickLabelFormatter {
public:
    mutable std::function<void()> action;

protected:
    QString doFormat(const qreal value, [[maybe_unused]] const qreal step) const override
    {
        if (action) {
            std::exchange(action, {})();
        }
        return QString::number(value);
    }
};

constexpr auto kInfinity = std::numeric_limits<double>::infinity();
constexpr auto kNaN = std::numeric_limits<double>::quiet_NaN();

} // namespace

class TestSelectionTool : public QObject {
    Q_OBJECT
private slots:
    void formatterCanClearSelection_data();
    void formatterCanClearSelection();
    void formatterChangesRefreshLabels_data();
    void formatterChangesRefreshLabels();
    void gesture();
    void gestureGuards();
    void besideRectangleZoom();
    void ranges();
    void boxAndCode();
    void followsData();
    void coalescesRefreshes();
    void rectangle();
    void rectangleCoversTheSelectedSide_data();
    void rectangleCoversTheSelectedSide();
};

void TestSelectionTool::formatterCanClearSelection_data()
{
    QTest::addColumn<bool>("detach");
    QTest::newRow("clear") << false;
    QTest::newRow("detach-plot") << true;
}

void TestSelectionTool::formatterCanClearSelection()
{
    QFETCH(bool, detach);
    auto rig = PlotRig{0, 10, 0, 10};
    rig.addCurve({1, 2});
    QTRY_COMPARE(rig.plot.series().size(), 1);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    auto formatter = MutationFormatter{};
    rig.y.ticker()->setTickLabelFormatter(&formatter);
    formatter.action = [&] {
        if (detach) {
            tool.setPlot(nullptr);
        } else {
            tool.clear();
        }
    };
    QVERIFY(tool.select(0, 10, 0, 10));
    QVERIFY(!tool.hasSelection());
    QCOMPARE(tool.model()->count(), 0);
}

void TestSelectionTool::formatterChangesRefreshLabels_data()
{
    QTest::addColumn<int>("action");
    QTest::newRow("replace") << 0;
    QTest::newRow("configure") << 1;
    QTest::newRow("destroy") << 2;
}

void TestSelectionTool::formatterChangesRefreshLabels()
{
    QFETCH(const int, action);
    auto rig = PlotRig{0, 10, 0, 10};
    rig.addCurve({1, 1});
    QTRY_COMPARE(rig.plot.series().size(), 1);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    auto formatter = std::make_unique<TextTickLabelFormatter>();
    formatter->setLabels({QStringLiteral("zero"), QStringLiteral("one")});
    if (action != 0) {
        rig.y.ticker()->setTickLabelFormatter(formatter.get());
    }
    QVERIFY(tool.select(0, 10, 0, 10));
    auto expected = QStringLiteral("one");
    if (action == 0) {
        rig.y.ticker()->setTickLabelFormatter(formatter.get());
    } else if (action == 1) {
        formatter->setLabels({QStringLiteral("zero"), QStringLiteral("ONE")});
        expected = QStringLiteral("ONE");
    } else {
        formatter.reset();
        expected = QStringLiteral("1.000");
    }
    QTRY_COMPARE(tool.model()->get(0).value("meanText").toString(), expected);
}

void TestSelectionTool::gesture()
{
    auto rig = PlotRig{0, 10, 0, 10};
    auto* curve = rig.addCurve({5, 5});
    QTRY_COMPARE(rig.plot.series().size(), 1);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    auto completed = QSignalSpy{&tool, &SelectionTool::completed};
    auto selecting = QSignalSpy{&tool, &SelectionTool::selectingChanged};
    const auto first = rig.pixel(2.5, 7.5);
    const auto last = rig.pixel(7.5, 2.5);

    // The gesture leaves the viewport alone.
    auto press = QMouseEvent{QEvent::MouseButtonPress, first, first, Qt::LeftButton, Qt::LeftButton, Qt::ShiftModifier};
    rig.plot.mousePressEvent(&press);
    QVERIFY(tool.selecting());
    auto move = QMouseEvent{QEvent::MouseMove, last, last, Qt::NoButton, Qt::LeftButton, Qt::ShiftModifier};
    rig.plot.mouseMoveEvent(&move);
    QCOMPARE(tool.selectionRect(), (QRectF{first, last}.normalized()));
    auto release = QMouseEvent{QEvent::MouseButtonRelease, last, last, Qt::LeftButton, Qt::NoButton, Qt::ShiftModifier};
    rig.plot.mouseReleaseEvent(&release);
    QCOMPARE(rig.x.viewportMin(), 0.0);
    QVERIFY(tool.hasSelection());
    QVERIFY(!tool.selecting());
    QCOMPARE(completed.count(), 1);
    QCOMPARE(selecting.count(), 2);
    QVERIFY(std::abs(tool.xMin() - 2.5) < 1e-9 && std::abs(tool.xMax() - 7.5) < 1e-9);
    QVERIFY(std::abs(tool.yMin() - 2.5) < 1e-9 && std::abs(tool.yMax() - 7.5) < 1e-9);
    QCOMPARE(tool.model()->count(), 1);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 1);
    QCOMPARE(tool.model()->get(0).value("meanText").toString(), QStringLiteral("5.000"));
    QCOMPARE(tool.indices(curve).indices, QList<int>{0});

    // A press without a drag selects nothing; it only clears the previous selection.
    rig.drag(first, first);
    QVERIFY(!tool.hasSelection());
    QCOMPARE(completed.count(), 1);
    QCOMPARE(tool.model()->count(), 0);
    QVERIFY(std::isnan(tool.xMin()));
    QCOMPARE(tool.indices(curve).status, InspectionStatus::Unavailable);
}

void TestSelectionTool::gestureGuards()
{
    auto rig = PlotRig{0, 10, 0, 10};
    rig.addCurve({5, 5});
    QTRY_COMPARE(rig.plot.series().size(), 1);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    const auto first = rig.pixel(2.5, 7.5);
    const auto last = rig.pixel(7.5, 2.5);
    auto press = QMouseEvent{QEvent::MouseButtonPress, first, first, Qt::LeftButton, Qt::LeftButton, Qt::ShiftModifier};
    auto release = QMouseEvent{QEvent::MouseButtonRelease, last, last, Qt::LeftButton, Qt::NoButton, Qt::ShiftModifier};

    // Escape and losing the mouse grab cancel a gesture.
    rig.plot.mousePressEvent(&press);
    QVERIFY(tool.selecting());
    auto escape = QKeyEvent{QEvent::KeyPress, Qt::Key_Escape, Qt::NoModifier};
    rig.plot.keyPressEvent(&escape);
    QVERIFY(!tool.selecting());
    rig.plot.mousePressEvent(&press);
    rig.plot.mouseUngrabEvent();
    QVERIFY(!tool.selecting() && !tool.hasSelection());

    // Disabling cancels a gesture but keeps a finished selection.
    QVERIFY(tool.select(1, 2, 3, 4));
    tool.setEnabled(false);
    rig.plot.mousePressEvent(&press);
    QVERIFY(!tool.selecting());
    QVERIFY(tool.hasSelection());
    rig.plot.mouseReleaseEvent(&release);
    tool.setEnabled(true);
    tool.clear();

    // The modifiers must match exactly, and a plain drag still pans.
    auto extraPress = QMouseEvent{QEvent::MouseButtonPress, first, first, Qt::LeftButton, Qt::LeftButton, Qt::ShiftModifier | Qt::ControlModifier};
    rig.plot.mousePressEvent(&extraPress);
    QVERIFY(!tool.selecting());
    rig.plot.mouseReleaseEvent(&release);
    rig.x.setViewportMin(0);
    rig.x.setViewportMax(10);
    rig.drag(first, last, Qt::NoModifier);
    QVERIFY(!tool.hasSelection());
    QVERIFY(rig.x.viewportMin() != 0);
}

void TestSelectionTool::besideRectangleZoom()
{
    auto rig = PlotRig{0, 10, 0, 10};
    rig.plot.rectangleZoom()->setEnabled(true);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    const auto first = rig.pixel(2.5, 7.5);
    const auto last = rig.pixel(7.5, 2.5);

    // The default gestures differ: Shift selects and Control zooms.
    rig.drag(first, last);
    QVERIFY(tool.hasSelection());
    QCOMPARE(rig.x.viewportMin(), 0.0);
    tool.clear();
    rig.drag(first, last, Qt::ControlModifier);
    QVERIFY(!tool.hasSelection());
    QVERIFY(std::abs(rig.x.viewportMin() - 2.5) < 1e-9 && std::abs(rig.x.viewportMax() - 7.5) < 1e-9);

    // On a shared gesture the tool takes precedence.
    rig.x.setViewportMin(0);
    rig.x.setViewportMax(10);
    rig.plot.rectangleZoom()->setModifiers(Qt::ShiftModifier);
    auto press = QMouseEvent{QEvent::MouseButtonPress, first, first, Qt::LeftButton, Qt::LeftButton, Qt::ShiftModifier};
    rig.plot.mousePressEvent(&press);
    QVERIFY(tool.selecting());
    QVERIFY(!rig.plot.rectangleZoom()->active());
    rig.plot.mouseUngrabEvent();
    QCOMPARE(rig.x.viewportMin(), 0.0);
}

void TestSelectionTool::ranges()
{
    auto rig = PlotRig{0, 10, 0, 10};
    auto y2 = Axis{};
    y2.setSide(Axis::Right);
    y2.setViewportMin(0);
    y2.setViewportMax(1000);
    // The middle sample is a spike far above the visible Y viewport.
    auto* primary = rig.addCurve({4, 5, 5, 100, 6, 5}, "primary");
    auto* secondary = rig.addCurve({4, 500, 5, 600, 6, 700}, "secondary");
    secondary->setYAxis(&y2);
    QTRY_COMPARE(rig.plot.series().size(), 2);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    const auto area = rig.plot.plotRect();

    // An X range is unbounded in Y: it keeps off-screen samples and series on other Y axes.
    tool.setMode(SelectionTool::XRange);
    rig.drag(rig.pixel(3, 5), rig.pixel(7, 6));
    QVERIFY(tool.hasSelection());
    QVERIFY(std::isinf(tool.yMin()) && std::isinf(tool.yMax()));
    QCOMPARE(tool.model()->count(), 2);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 3);
    QCOMPARE(tool.model()->get(0).value("maximum").toDouble(), 100.0);
    QCOMPARE(tool.model()->get(1).value("series").value<PlotSeries*>(), secondary);
    QCOMPARE(tool.model()->get(1).value("summaryCount").toInt(), 3);
    QCOMPARE(tool.indices(primary).total, 3);

    // The overlay spans the plot height and keeps doing so when Y is panned.
    QCOMPARE(tool.selectionRect().top(), area.top());
    QCOMPARE(tool.selectionRect().height(), area.height());
    auto rect = QSignalSpy{&tool, &SelectionTool::selectionRectChanged};
    rig.y.setViewportMin(5);
    rig.y.setViewportMax(15);
    QVERIFY(rect.count() > 0);
    QCOMPARE(tool.selectionRect().top(), area.top());
    QCOMPARE(tool.selectionRect().height(), area.height());

    // A range gesture only has to be long enough along its own axis.
    rig.drag(rig.pixel(3, 8), rig.pixel(3, 8) + QPointF{2, 50});
    QVERIFY(!tool.hasSelection());
    tool.setMode(SelectionTool::YRange);
    rig.drag(rig.pixel(3, 14), rig.pixel(3, 14) + QPointF{2, 50});
    QVERIFY(std::isinf(tool.xMin()) && std::isinf(tool.xMax()));
    QCOMPARE(tool.selectionRect().width(), area.width());
    QCOMPARE(tool.model()->count(), 1);
    QCOMPARE(tool.model()->get(0).value("series").value<PlotSeries*>(), primary);
}

void TestSelectionTool::boxAndCode()
{
    auto rig = PlotRig{0, 10, 0, 10};
    auto y2 = Axis{};
    y2.setSide(Axis::Right);
    y2.setViewportMin(0);
    y2.setViewportMax(1000);
    auto* primary = rig.addCurve({4, 5, 5, 100, 6, 5}, "primary");
    auto* secondary = rig.addCurve({4, 500, 5, 600, 6, 700}, "secondary");
    secondary->setYAxis(&y2);
    QTRY_COMPARE(rig.plot.series().size(), 2);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);

    // A box is bounded on both axes, so it only selects series on exactly those axes.
    rig.drag(rig.pixel(3, 9), rig.pixel(7, 1));
    QCOMPARE(tool.model()->count(), 1);
    QCOMPARE(tool.model()->get(0).value("series").value<PlotSeries*>(), primary);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 2);
    QCOMPARE(tool.indices(secondary).status, InspectionStatus::InvalidArgument);

    // The same regions can be set from code; reversed limits are swapped.
    auto changed = QSignalSpy{&tool, &SelectionTool::selectionChanged};
    QVERIFY(tool.select(6, 4.5, -kInfinity, kInfinity));
    QCOMPARE(changed.count(), 1);
    QCOMPARE(tool.xMin(), 4.5);
    QCOMPARE(tool.model()->count(), 2);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 2);
    QVERIFY(!tool.select(kNaN, 1, 0, 1));
    tool.clear();
    QVERIFY(!tool.hasSelection());
    QCOMPARE(tool.selectionRect(), QRectF{});

    // Limits refer to the selection axes, so changing them drops the selection.
    QVERIFY(tool.select(4, 6, 0, 10));
    tool.setYAxis(&y2);
    QVERIFY(!tool.hasSelection());
    QVERIFY(tool.select(4, 6, 0, 1000));
    QCOMPARE(tool.model()->get(0).value("series").value<PlotSeries*>(), secondary);
    secondary->setYAxis(&rig.y);
    QTRY_COMPARE(tool.model()->count(), 0);
}

void TestSelectionTool::followsData()
{
    auto rig = PlotRig{0, 10, 0, 10};
    auto* curve = rig.addCurve({1, 1, 2, 2, 3, 3});
    QTRY_COMPARE(rig.plot.series().size(), 1);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    QVERIFY(tool.select(1.5, 8, -kInfinity, kInfinity));
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 2);
    const auto revision = tool.indices(curve).dataRevision;

    // New data keeps the region and updates the statistics on the next event-loop pass; pages report the revision they used.
    auto changed = QSignalSpy{&tool, &SelectionTool::selectionChanged};
    auto resets = QSignalSpy{tool.model(), &QAbstractItemModel::modelReset};
    curve->appendData(4, 9);
    QVERIFY(tool.hasSelection());
    QCOMPARE(changed.count(), 0);
    QTRY_COMPARE(tool.model()->get(0).value("summaryCount").toInt(), 3);
    QCOMPARE(resets.count(), 0);
    QCOMPARE(tool.model()->get(0).value("maximum").toDouble(), 9.0);
    const auto page = tool.indices(curve);
    QVERIFY(page.dataRevision > revision);
    QCOMPARE(page.indices, (QList<int>{1, 2, 3}));
    curve->setData(std::vector<double>{2, 7}, 1);
    QTRY_COMPARE(tool.model()->get(0).value("summaryCount").toInt(), 1);

    // Panning moves the overlay with the data.
    const auto before = tool.selectionRect();
    rig.x.setViewportMin(1);
    rig.x.setViewportMax(11);
    QVERIFY(tool.selectionRect().left() < before.left());

    // Series joining or leaving the plot update the rows.
    auto* second = rig.addCurve({2, 1, 3, 1, 4, 1});
    QTRY_COMPARE(tool.model()->count(), 2);
    QCOMPARE(tool.model()->get(1).value("summaryCount").toInt(), 3);
    delete second;
    QCOMPARE(tool.model()->count(), 1);
    curve->setVisible(false);
    QTRY_COMPARE(tool.model()->count(), 0);
}

void TestSelectionTool::coalescesRefreshes()
{
    auto rig = PlotRig{0, 10, 0, 10};
    auto* curve = rig.addCurve({1, 1, 2, 2});
    QTRY_COMPARE(rig.plot.series().size(), 1);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    QVERIFY(tool.select(0, 10, -kInfinity, kInfinity));
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 2);

    // Several data revisions in one event-loop pass recompute the rows once, on the next pass.
    auto updates = QSignalSpy{tool.model(), &QAbstractItemModel::dataChanged};
    curve->appendData(3, 3);
    curve->appendData(4, 4);
    curve->appendData(5, 5);
    QCOMPARE(updates.count(), 0);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 2);
    QTRY_COMPARE(updates.count(), 1);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 5);
    QCoreApplication::processEvents();
    QCOMPARE(updates.count(), 1);

    // Selecting from code publishes the rows at once and absorbs a pending refresh.
    curve->appendData(6, 6);
    QVERIFY(tool.select(0, 10, -kInfinity, kInfinity));
    QCOMPARE(updates.count(), 2);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 6);
    QCoreApplication::processEvents();
    QCOMPARE(updates.count(), 2);

    // A refresh pending when the selection is cleared publishes nothing.
    curve->appendData(7, 7);
    tool.clear();
    QCoreApplication::processEvents();
    QCOMPARE(tool.model()->count(), 0);

    // Rows that a label formatter made stale by changing the data are replaced on the next pass, not published.
    auto formatter = MutationFormatter{};
    rig.y.ticker()->setTickLabelFormatter(&formatter);
    QCoreApplication::processEvents();
    formatter.action = [&] { curve->appendData(8, 8); };
    QVERIFY(tool.select(0, 10, -kInfinity, kInfinity));
    QCOMPARE(tool.model()->count(), 0);
    QTRY_COMPARE(tool.model()->count(), 1);
    QCOMPARE(tool.model()->get(0).value("summaryCount").toInt(), 8);
}

void TestSelectionTool::rectangle()
{
    auto rig = PlotRig{0, 10, 0, 10};
    rig.addCurve({5, 5});
    auto* overlay = rig.plot.overlay();
    auto other = QQuickItem{overlay};
    auto tool = std::make_unique<SelectionTool>();
    tool->setPlot(&rig.plot);

    // The tool's item is the lowest overlay child and is hidden without a selection.
    QCOMPARE(overlay->childItems().size(), 2);
    auto* item = overlay->childItems().constFirst();
    QVERIFY(item != &other);
    QCOMPARE(item->parent(), tool.get());
    QVERIFY(!item->isVisible());

    // It covers the plot area, clips to it, and draws the region inside.
    tool->select(2, 4, 3, 6);
    QVERIFY(item->isVisible());
    QVERIFY(item->clip());
    QCOMPARE(QRectF(item->position(), item->size()), rig.plot.plotRect());
    auto* drawn = item->childItems().constFirst();
    QCOMPARE(QRectF(item->position() + drawn->position(), drawn->size()), tool->selectionRect());

    // Panning moves the drawn region with the data.
    rig.x.setViewportMin(3);
    rig.x.setViewportMax(13);
    QCOMPARE(item->position().x() + drawn->position().x(), tool->selectionRect().x());
    QVERIFY(drawn->position().x() < 0);

    auto visibility = QSignalSpy{tool.get(), &SelectionTool::visibleChanged};
    tool->setVisible(false);
    QCOMPARE(visibility.count(), 1);
    QVERIFY(!item->isVisible());
    tool->setVisible(true);
    QVERIFY(item->isVisible());
    tool->clear();
    QVERIFY(!item->isVisible());

    // The item goes away with the tool.
    tool.reset();
    QCOMPARE(overlay->childItems(), QList<QQuickItem*>{&other});
}

void TestSelectionTool::rectangleCoversTheSelectedSide_data()
{
    QTest::addColumn<bool>("reversedX");
    QTest::addColumn<bool>("logY");
    QTest::addColumn<QList<qreal>>("region");
    // A limit outside the axis domain lies on the plot-area edge of the values beyond it.
    QTest::newRow("unbounded below, reversed X") << true << false << QList<qreal>{-kInfinity, 5, 2, 8};
    QTest::newRow("unbounded above, reversed X") << true << false << QList<qreal>{5, kInfinity, 2, 8};
    QTest::newRow("zero, log Y") << false << true << QList<qreal>{2, 8, 0, 10};
    QTest::newRow("negative, log Y") << false << true << QList<qreal>{2, 8, -5, 10};
}

void TestSelectionTool::rectangleCoversTheSelectedSide()
{
    QFETCH(const bool, reversedX);
    QFETCH(const bool, logY);
    QFETCH(const QList<qreal>, region);
    auto rig = PlotRig{reversedX ? 10.0 : 0.0, reversedX ? 0.0 : 10.0, reversedX ? 0.0 : 1.0, reversedX ? 10.0 : 100.0};
    rig.y.setLogScale(logY);
    auto tool = SelectionTool{};
    tool.setPlot(&rig.plot);
    QVERIFY(tool.select(region[0], region[1], region[2], region[3]));

    // The rectangle holds the pixels of every visible value inside the region: on a reversed X axis the smallest
    // values lie on the right, and on a log Y axis the values at or below zero lie past the bottom.
    const auto area = rig.plot.plotRect();
    const auto edgeX = [&](const qreal value) {
        if (!std::isinf(value)) {
            return rig.pixel(value, 1).x();
        }
        return (value < 0) == reversedX ? area.right() : area.left();
    };
    const auto edgeY = [&](const qreal value) { return logY && value <= 0 ? area.bottom() : rig.pixel(1, value).y(); };
    const auto expected = QRectF{QPointF{edgeX(region[0]), edgeY(region[2])}, QPointF{edgeX(region[1]), edgeY(region[3])}}.normalized();
    QCOMPARE(tool.selectionRect(), expected);
}

QTEST_MAIN(TestSelectionTool)
#include "tst_selection_tool.moc"
