//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/PlotView.hpp"
#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/series/LineCurve.hpp"

#include <QHoverEvent>
#include <QMouseEvent>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QWheelEvent>
#include <QtTest/QtTest>

#include <memory>

class TestablePlot final : public QAccelPlot::PlotView {
public:
    using QAccelPlot::PlotView::hoverMoveEvent;
    using QAccelPlot::PlotView::mouseMoveEvent;
    using QAccelPlot::PlotView::mousePressEvent;
    using QAccelPlot::PlotView::mouseReleaseEvent;
    using QAccelPlot::PlotView::wheelEvent;
};

class TestPlotAppearance : public QObject {
    Q_OBJECT

private slots:
    void border_defaultsToDisabled();
    void border_clampsNegativeWidth();
    void baselineWidth_defaultsAndClamps();
    void layoutSize_defaultsAndClamps();
    void namedAxesAssignSidesAutomatically();
    void customAxisLayoutSizesUpdatePlotRect();
    void unsetSidePaddingsFollowPadding();
    void sidePaddingMovesOnlyItsEdge_data();
    void sidePaddingMovesOnlyItsEdge();
    void resetSidePaddingsFollowPadding();
    void undefinedSidePaddingFollowsPadding();
    void paddingIgnoresNonFiniteValues_data();
    void paddingIgnoresNonFiniteValues();
    void extraAxesUseIndividualLayoutSizes();
    void extraAxisSideChangesRelayout_data();
    void extraAxisSideChangesRelayout();
    void topSideExtraAxisStacksAboveThePlot();
    void rightSideExtraAxisStacksRightOfThePlot();
    void duplicateExtraAxisIsIgnored();
    void axisAlreadyInAnotherSlotIsIgnored();
    void clearingExtraAxesReleasesThem();
    void outOfBoundsExtraAxisIndexReturnsNull();
    void tinyPlotNeverGivesAxesNegativeSize();
    void axesMatchAPlotAreaChangedByItsOwnHandler();
    void axisHoverEnvironmentControlsAcceptance();
    void acceptedReleaseEndsDrag();
    void horizontalOnlyWheelScrollDoesNotZoom();
    void mouseMovedFiresWhileHoveringWithoutButton();
    void mouseMovedReachesQmlHandler();
    void mouseMovedReportsHeldButtons();
    void mouseMovedDoesNotFireTwiceWhileDragging();
    void tickOverlapChangeTriggersRelayout();
    void labelOverflowChangeTriggersRelayout();
    void hiddenAxesDoNotReserveLayoutSpace();
    void hiddenAxisRetainsCoordinateMapping();
    void hiddenExtraAxisDoesNotReserveLayoutSpace();
    void destroyedAxesAreUnregistered();
    void destroyedSeriesAreUnregistered();
    void reparentedSeriesAreUnregistered();
};

void TestPlotAppearance::border_defaultsToDisabled()
{
    const QAccelPlot::PlotView plot;

    QCOMPARE(plot.border()->width(), 0.0);
    QCOMPARE(plot.border()->color(), QColor(Qt::transparent));
}

void TestPlotAppearance::border_clampsNegativeWidth()
{
    const QAccelPlot::PlotView plot;
    const QSignalSpy widthChanged(plot.border(), &QAccelPlot::Border::widthChanged);
    const QSignalSpy colorChanged(plot.border(), &QAccelPlot::Border::colorChanged);

    plot.border()->setWidth(-2.0);
    QCOMPARE(plot.border()->width(), 0.0);
    QCOMPARE(widthChanged.count(), 0);

    plot.border()->setWidth(3.0);
    QCOMPARE(plot.border()->width(), 3.0);
    QCOMPARE(widthChanged.count(), 1);

    plot.border()->setColor(QColor("#303030"));
    QCOMPARE(plot.border()->color(), QColor("#303030"));
    QCOMPARE(colorChanged.count(), 1);
}

void TestPlotAppearance::baselineWidth_defaultsAndClamps()
{
    QAccelPlot::Axis axis;
    const QSignalSpy widthChanged(&axis, &QAccelPlot::Axis::baselineWidthChanged);

    QCOMPARE(axis.baselineWidth(), 2.0);
    axis.setBaselineWidth(-1.0);
    QCOMPARE(axis.baselineWidth(), 0.0);
    QCOMPARE(widthChanged.count(), 1);

    axis.setBaselineWidth(3.0);
    QCOMPARE(axis.baselineWidth(), 3.0);
    QCOMPARE(widthChanged.count(), 2);
}

void TestPlotAppearance::layoutSize_defaultsAndClamps()
{
    QAccelPlot::Axis axis;
    const QSignalSpy sizeChanged(&axis, &QAccelPlot::Axis::layoutSizeChanged);

    QCOMPARE(axis.layoutSize(), 50.0);
    axis.setLayoutSize(-1.0);
    QCOMPARE(axis.layoutSize(), 0.0);
    QCOMPARE(sizeChanged.count(), 1);

    axis.setLayoutSize(75.0);
    QCOMPARE(axis.layoutSize(), 75.0);
    QCOMPARE(sizeChanged.count(), 2);
}

void TestPlotAppearance::namedAxesAssignSidesAutomatically()
{
    QAccelPlot::PlotView plot;
    auto* xAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Left};
    auto* yAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Top};
    auto* x2Axis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Bottom};
    auto* y2Axis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Bottom};

    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    plot.setX2Axis(x2Axis);
    plot.setY2Axis(y2Axis);

    QCOMPARE(xAxis->side(), QAccelPlot::Axis::Bottom);
    QCOMPARE(xAxis->orientation(), Qt::Horizontal);
    QCOMPARE(yAxis->side(), QAccelPlot::Axis::Left);
    QCOMPARE(yAxis->orientation(), Qt::Vertical);
    QCOMPARE(x2Axis->side(), QAccelPlot::Axis::Top);
    QCOMPARE(x2Axis->orientation(), Qt::Horizontal);
    QCOMPARE(y2Axis->side(), QAccelPlot::Axis::Right);
    QCOMPARE(y2Axis->orientation(), Qt::Vertical);

    auto* extraAxis = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Top};
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    QCOMPARE(extraAxis->side(), QAccelPlot::Axis::Top);
    QCOMPARE(extraAxis->orientation(), Qt::Horizontal);
}

void TestPlotAppearance::customAxisLayoutSizesUpdatePlotRect()
{
    QAccelPlot::PlotView plot;
    plot.setSize({400.0, 300.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis{&plot};
    xAxis->setLayoutSize(70.0);
    auto* yAxis = new QAccelPlot::Axis{&plot};
    yAxis->setLayoutSize(90.0);
    auto* x2Axis = new QAccelPlot::Axis{&plot};
    x2Axis->setLayoutSize(40.0);
    auto* y2Axis = new QAccelPlot::Axis{&plot};
    y2Axis->setLayoutSize(60.0);
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    plot.setX2Axis(x2Axis);
    plot.setY2Axis(y2Axis);

    QCOMPARE(plot.plotRect(), QRectF(100.0, 50.0, 230.0, 170.0));
    QCOMPARE(xAxis->height(), 78.0);
    QCOMPARE(yAxis->width(), 98.0);
    QCOMPARE(x2Axis->height(), 48.0);
    QCOMPARE(y2Axis->width(), 68.0);

    const QSignalSpy plotRectChanged(&plot, &QAccelPlot::PlotView::plotRectChanged);
    yAxis->setLayoutSize(100.0);
    QCOMPARE(plot.plotRect(), QRectF(110.0, 50.0, 220.0, 170.0));
    QCOMPARE(plotRectChanged.count(), 1);
}

void TestPlotAppearance::unsetSidePaddingsFollowPadding()
{
    QAccelPlot::PlotView plot;
    plot.setSize({400.0, 300.0});
    QCOMPARE(plot.leftPadding(), 24.0);
    QCOMPARE(plot.topPadding(), 24.0);
    QCOMPARE(plot.rightPadding(), 24.0);
    QCOMPARE(plot.bottomPadding(), 24.0);
    plot.setLeftPadding(5.0);

    const QSignalSpy leftChanged(&plot, &QAccelPlot::PlotView::leftPaddingChanged);
    const QSignalSpy topChanged(&plot, &QAccelPlot::PlotView::topPaddingChanged);
    const QSignalSpy rightChanged(&plot, &QAccelPlot::PlotView::rightPaddingChanged);
    const QSignalSpy bottomChanged(&plot, &QAccelPlot::PlotView::bottomPaddingChanged);
    const QSignalSpy plotRectChanged(&plot, &QAccelPlot::PlotView::plotRectChanged);
    auto bottomDuringPaddingChanged = qreal{};
    connect(&plot, &QAccelPlot::PlotView::paddingChanged, &plot, [&]() { bottomDuringPaddingChanged = plot.bottomPadding(); });
    plot.setPadding(40.0);

    QCOMPARE(plot.leftPadding(), 5.0);
    QCOMPARE(plot.topPadding(), 40.0);
    QCOMPARE(plot.rightPadding(), 40.0);
    QCOMPARE(plot.bottomPadding(), 40.0);
    QCOMPARE(leftChanged.count(), 0);
    QCOMPARE(topChanged.count(), 1);
    QCOMPARE(rightChanged.count(), 1);
    QCOMPARE(bottomChanged.count(), 1);
    QCOMPARE(bottomDuringPaddingChanged, 40.0);
    QCOMPARE(plotRectChanged.count(), 1);
}

void TestPlotAppearance::sidePaddingMovesOnlyItsEdge_data()
{
    QTest::addColumn<QByteArray>("property");
    QTest::addColumn<QRectF>("plotRect");
    // The outer edge of the extra axis on each side.
    QTest::addColumn<qreal>("left");
    QTest::addColumn<qreal>("top");
    QTest::addColumn<qreal>("right");
    QTest::addColumn<qreal>("bottom");

    // Each side holds 10 padding, an extra axis of 50 plus 8 for its inward ticks, and a primary axis of 50.
    QTest::newRow("none") << QByteArray{} << QRectF{118.0, 118.0, 364.0, 264.0} << 10.0 << 10.0 << 590.0 << 490.0;
    QTest::newRow("left") << QByteArray{"leftPadding"} << QRectF{138.0, 118.0, 344.0, 264.0} << 30.0 << 10.0 << 590.0 << 490.0;
    QTest::newRow("top") << QByteArray{"topPadding"} << QRectF{118.0, 138.0, 364.0, 244.0} << 10.0 << 30.0 << 590.0 << 490.0;
    QTest::newRow("right") << QByteArray{"rightPadding"} << QRectF{118.0, 118.0, 344.0, 264.0} << 10.0 << 10.0 << 570.0 << 490.0;
    QTest::newRow("bottom") << QByteArray{"bottomPadding"} << QRectF{118.0, 118.0, 364.0, 244.0} << 10.0 << 10.0 << 590.0 << 470.0;
}

void TestPlotAppearance::sidePaddingMovesOnlyItsEdge()
{
    QFETCH(const QByteArray, property);
    QFETCH(const QRectF, plotRect);
    QFETCH(const qreal, left);
    QFETCH(const qreal, top);
    QFETCH(const qreal, right);
    QFETCH(const qreal, bottom);

    QAccelPlot::PlotView plot;
    plot.setSize({600.0, 500.0});
    plot.setPadding(10.0);
    plot.setXAxis(new QAccelPlot::Axis{&plot});
    plot.setYAxis(new QAccelPlot::Axis{&plot});
    plot.setX2Axis(new QAccelPlot::Axis{&plot});
    plot.setY2Axis(new QAccelPlot::Axis{&plot});
    auto extraAxes = plot.extraAxes();
    auto* leftExtra = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Left};
    auto* topExtra = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Top};
    auto* rightExtra = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Right};
    auto* bottomExtra = new QAccelPlot::Axis{&plot, QAccelPlot::Axis::Bottom};
    for (auto* axis : {leftExtra, topExtra, rightExtra, bottomExtra}) {
        extraAxes.append(&extraAxes, axis);
    }

    const QSignalSpy plotRectChanged(&plot, &QAccelPlot::PlotView::plotRectChanged);
    if (!property.isEmpty()) {
        QVERIFY(plot.setProperty(property.constData(), 30.0));
        QCOMPARE(plotRectChanged.count(), 1);
    }

    QCOMPARE(plot.plotRect(), plotRect);
    QCOMPARE(plot.yAxis()->x() + plot.yAxis()->layoutSize(), plotRect.left());
    QCOMPARE(plot.x2Axis()->y() + plot.x2Axis()->layoutSize(), plotRect.top());
    QCOMPARE(plot.y2Axis()->x() + plot.y2Axis()->width() - plot.y2Axis()->layoutSize(), plotRect.right());
    QCOMPARE(plot.xAxis()->y() + plot.xAxis()->height() - plot.xAxis()->layoutSize(), plotRect.bottom());
    QCOMPARE(leftExtra->x(), left);
    QCOMPARE(topExtra->y(), top);
    QCOMPARE(rightExtra->x() + rightExtra->width(), right);
    QCOMPARE(bottomExtra->y() + bottomExtra->height(), bottom);
}

void TestPlotAppearance::resetSidePaddingsFollowPadding()
{
    using QAccelPlot::PlotView;

    struct Side {
        qreal (PlotView::*padding)() const;
        void (PlotView::*setPadding)(qreal);
        void (PlotView::*resetPadding)();
        void (PlotView::*changed)();
    };

    const auto sides = {
        Side{&PlotView::leftPadding, &PlotView::setLeftPadding, &PlotView::resetLeftPadding, &PlotView::leftPaddingChanged},
        Side{&PlotView::topPadding, &PlotView::setTopPadding, &PlotView::resetTopPadding, &PlotView::topPaddingChanged},
        Side{&PlotView::rightPadding, &PlotView::setRightPadding, &PlotView::resetRightPadding, &PlotView::rightPaddingChanged},
        Side{&PlotView::bottomPadding, &PlotView::setBottomPadding, &PlotView::resetBottomPadding, &PlotView::bottomPaddingChanged},
    };
    for (const auto& side : sides) {
        PlotView plot;
        plot.setSize({400.0, 300.0});
        const auto initialPlotRect = plot.plotRect();
        const QSignalSpy changed(&plot, side.changed);

        (plot.*side.setPadding)(60.0);
        QVERIFY(plot.plotRect() != initialPlotRect);
        (plot.*side.resetPadding)();
        QCOMPARE((plot.*side.padding)(), 24.0);
        QCOMPARE(plot.plotRect(), initialPlotRect);
        QCOMPARE(changed.count(), 2);

        (plot.*side.setPadding)(60.0);
        (plot.*side.setPadding)(qQNaN());
        QCOMPARE((plot.*side.padding)(), 24.0);
        QCOMPARE(plot.plotRect(), initialPlotRect);
        QCOMPARE(changed.count(), 4);

        plot.setPadding(30.0);
        QCOMPARE((plot.*side.padding)(), 30.0);
    }
}

void TestPlotAppearance::undefinedSidePaddingFollowsPadding()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QAccelPlot as QAccelPlot
        QAccelPlot.Plot {
            property bool wide: true
            width: 400
            height: 300
            padding: 10
            leftPadding: wide ? 50 : undefined
            topPadding: wide ? 50 : undefined
            rightPadding: wide ? 50 : undefined
            bottomPadding: wide ? 50 : undefined
        }
    )",
        QUrl{});
    const auto root = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(root, qPrintable(component.errorString()));
    auto* plot = qobject_cast<QAccelPlot::PlotView*>(root.get());
    QVERIFY(plot);
    QCOMPARE(plot->plotRect(), QRectF(50.0, 50.0, 300.0, 200.0));

    QVERIFY(plot->setProperty("wide", false));
    QCOMPARE(plot->plotRect(), QRectF(10.0, 10.0, 380.0, 280.0));
    plot->setPadding(20.0);
    QCOMPARE(plot->plotRect(), QRectF(20.0, 20.0, 360.0, 260.0));
}

void TestPlotAppearance::paddingIgnoresNonFiniteValues_data()
{
    QTest::addColumn<qreal>("padding");

    QTest::newRow("NaN") << qQNaN();
    QTest::newRow("infinity") << qInf();
    QTest::newRow("negative infinity") << -qInf();
}

void TestPlotAppearance::paddingIgnoresNonFiniteValues()
{
    QFETCH(const qreal, padding);
    QAccelPlot::PlotView plot;
    plot.setSize({400.0, 300.0});
    plot.setPadding(10.0);
    const QSignalSpy paddingChanged(&plot, &QAccelPlot::PlotView::paddingChanged);
    const QSignalSpy bottomPaddingChanged(&plot, &QAccelPlot::PlotView::bottomPaddingChanged);

    plot.setPadding(padding);

    QCOMPARE(plot.padding(), 10.0);
    QCOMPARE(plot.bottomPadding(), 10.0);
    QCOMPARE(plot.plotRect(), QRectF(10.0, 10.0, 380.0, 280.0));
    QCOMPARE(paddingChanged.count(), 0);
    QCOMPARE(bottomPaddingChanged.count(), 0);
}

void TestPlotAppearance::extraAxesUseIndividualLayoutSizes()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 250.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis{&plot};
    xAxis->setLayoutSize(60.0);
    plot.setXAxis(xAxis);

    auto* horizontalAxis = new QAccelPlot::Axis{&plot};
    horizontalAxis->setLayoutSize(30.0);
    auto* verticalAxis = new QAccelPlot::Axis{&plot};
    verticalAxis->setSide(QAccelPlot::Axis::Left);
    verticalAxis->setLayoutSize(75.0);

    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, horizontalAxis);
    extraAxes.append(&extraAxes, verticalAxis);

    QCOMPARE(plot.plotRect(), QRectF(93.0, 10.0, 197.0, 132.0));
    QCOMPARE(horizontalAxis->height(), 38.0);
    QCOMPARE(verticalAxis->width(), 83.0);
}

void TestPlotAppearance::extraAxisSideChangesRelayout_data()
{
    QTest::addColumn<QAccelPlot::Axis::Side>("side");
    QTest::newRow("top") << QAccelPlot::Axis::Top;
    QTest::newRow("bottom") << QAccelPlot::Axis::Bottom;
    QTest::newRow("left") << QAccelPlot::Axis::Left;
    QTest::newRow("right") << QAccelPlot::Axis::Right;
}

void TestPlotAppearance::extraAxisSideChangesRelayout()
{
    QFETCH(const QAccelPlot::Axis::Side, side);
    auto plot = QAccelPlot::PlotView{};
    plot.setSize({400, 300});
    auto axis = QAccelPlot::Axis{};
    axis.setSide(side);
    auto axes = plot.extraAxes();
    axes.append(&axes, &axis);
    const auto expectedRect = plot.plotRect();
    const auto expectedPosition = axis.position();
    axis.setSide(side == QAccelPlot::Axis::Top ? QAccelPlot::Axis::Bottom
            : side == QAccelPlot::Axis::Bottom ? QAccelPlot::Axis::Top
            : side == QAccelPlot::Axis::Left   ? QAccelPlot::Axis::Right
                                               : QAccelPlot::Axis::Left);
    QVERIFY(plot.plotRect() != expectedRect);
    axis.setSide(side);
    QCOMPARE(plot.plotRect(), expectedRect);
    QCOMPARE(axis.position(), expectedPosition);
}

void TestPlotAppearance::topSideExtraAxisStacksAboveThePlot()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 250.0});
    plot.setPadding(10.0);

    auto* topExtra = new QAccelPlot::Axis{&plot};
    topExtra->setSide(QAccelPlot::Axis::Top);
    topExtra->setLayoutSize(40.0);

    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, topExtra);

    QCOMPARE(plot.plotRect(), QRectF(10.0, 58.0, 280.0, 182.0));
    QCOMPARE(topExtra->y(), 10.0);
    QCOMPARE(topExtra->height(), 48.0);
}

void TestPlotAppearance::rightSideExtraAxisStacksRightOfThePlot()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 250.0});
    plot.setPadding(10.0);

    auto* rightExtra = new QAccelPlot::Axis{&plot};
    rightExtra->setSide(QAccelPlot::Axis::Right);
    rightExtra->setLayoutSize(50.0);

    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, rightExtra);

    QCOMPARE(plot.plotRect(), QRectF(10.0, 10.0, 222.0, 230.0));
    QCOMPARE(rightExtra->width(), 58.0);
}

void TestPlotAppearance::duplicateExtraAxisIsIgnored()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 250.0});
    plot.setPadding(10.0);

    auto* extraAxis = new QAccelPlot::Axis{&plot};
    extraAxis->setSide(QAccelPlot::Axis::Right);
    extraAxis->setLayoutSize(50.0);

    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    const auto plotRectAfterFirstAppend = plot.plotRect();

    extraAxes.append(&extraAxes, extraAxis);

    QCOMPARE(extraAxes.count(&extraAxes), 1);
    QCOMPARE(plot.plotRect(), plotRectAfterFirstAppend);
}

void TestPlotAppearance::axisAlreadyInAnotherSlotIsIgnored()
{
    QAccelPlot::PlotView plot;
    auto* primaryAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(primaryAxis);

    plot.setX2Axis(primaryAxis);
    QCOMPARE(plot.x2Axis(), nullptr);
    QCOMPARE(primaryAxis->side(), QAccelPlot::Axis::Bottom);

    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, primaryAxis);
    QCOMPARE(extraAxes.count(&extraAxes), 0);

    auto* extraAxis = new QAccelPlot::Axis{&plot};
    extraAxes.append(&extraAxes, extraAxis);
    plot.setYAxis(extraAxis);
    QCOMPARE(plot.yAxis(), nullptr);
    QCOMPARE(extraAxes.count(&extraAxes), 1);
}

void TestPlotAppearance::clearingExtraAxesReleasesThem()
{
    QAccelPlot::PlotView plot;
    plot.setSize({400.0, 300.0});
    const auto initialPlotRect = plot.plotRect();
    auto first = QAccelPlot::Axis{nullptr, QAccelPlot::Axis::Bottom};
    auto second = QAccelPlot::Axis{nullptr, QAccelPlot::Axis::Left};
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, &first);
    extraAxes.append(&extraAxes, &second);
    QCOMPARE(extraAxes.count(&extraAxes), 2);
    QVERIFY(plot.plotRect() != initialPlotRect);

    extraAxes.clear(&extraAxes);

    QCOMPARE(extraAxes.count(&extraAxes), 0);
    QCOMPARE(first.parentItem(), nullptr);
    QCOMPARE(second.parentItem(), nullptr);
    QCOMPARE(plot.plotRect(), initialPlotRect);
}

void TestPlotAppearance::outOfBoundsExtraAxisIndexReturnsNull()
{
    QAccelPlot::PlotView plot;
    auto* extraAxis = new QAccelPlot::Axis{&plot};
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);

    QCOMPARE(extraAxes.at(&extraAxes, 0), extraAxis);
    QCOMPARE(extraAxes.at(&extraAxes, 1), nullptr);
    QCOMPARE(extraAxes.at(&extraAxes, -1), nullptr);
}

void TestPlotAppearance::tinyPlotNeverGivesAxesNegativeSize()
{
    // The reserved padding and axis sizes add up to far more than the item itself.
    QAccelPlot::PlotView plot;
    plot.setSize({20.0, 20.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    auto* x2Axis = new QAccelPlot::Axis{&plot};
    auto* y2Axis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    plot.setX2Axis(x2Axis);
    plot.setY2Axis(y2Axis);

    auto* extraAxis = new QAccelPlot::Axis{&plot};
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);

    QVERIFY(plot.plotRect().width() >= 1.0);
    QVERIFY(plot.plotRect().height() >= 1.0);
    for (const auto* axis : {xAxis, yAxis, x2Axis, y2Axis, extraAxis}) {
        QVERIFY2(axis->width() >= 0.0, qPrintable(QStringLiteral("axis width %1").arg(axis->width())));
        QVERIFY2(axis->height() >= 0.0, qPrintable(QStringLiteral("axis height %1").arg(axis->height())));
    }
}

void TestPlotAppearance::axesMatchAPlotAreaChangedByItsOwnHandler()
{
    auto plot = QAccelPlot::PlotView{};
    plot.setSize({400.0, 300.0});
    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);
    // Does what the QML binding "layoutSize: plot.plotRect.width < 400 ? 50 : 80" does.
    connect(&plot, &QAccelPlot::PlotView::plotRectChanged, xAxis, [&plot, xAxis]() { xAxis->setLayoutSize(plot.plotRect().width() < 400.0 ? 50.0 : 80.0); });

    plot.setSize({600.0, 300.0});

    QCOMPARE(xAxis->layoutSize(), 80.0);
    const auto plotRect = plot.plotRect();
    QCOMPARE(xAxis->y() + xAxis->inwardTickOverlap(), plotRect.bottom());
    QCOMPARE(yAxis->height(), plotRect.height() + 2.0 * yAxis->labelOverflow());
}

void TestPlotAppearance::axisHoverEnvironmentControlsAcceptance()
{
    constexpr auto variableName = "QACCELPLOT_HOVER_ENABLED";
    const auto wasSet = qEnvironmentVariableIsSet(variableName);
    const auto previousValue = qgetenv(variableName);

    qunsetenv(variableName);
    const auto defaultAxis = QAccelPlot::Axis{};
    qputenv(variableName, "0");
    auto hoverDisabledAxis = QAccelPlot::Axis{};
    // The variable overrides hoverEnabled.
    hoverDisabledAxis.setHoverEnabled(false);
    hoverDisabledAxis.setHoverEnabled(true);

    if (wasSet) {
        qputenv(variableName, previousValue);
    } else {
        qunsetenv(variableName);
    }

    QVERIFY(defaultAxis.acceptHoverEvents());
    QVERIFY(!hoverDisabledAxis.acceptHoverEvents());
}

void TestPlotAppearance::acceptedReleaseEndsDrag()
{
    auto plot = TestablePlot{};
    plot.setSize({200.0, 100.0});
    auto* axis = new QAccelPlot::Axis{&plot};
    axis->setViewportMin(0.0);
    axis->setViewportMax(100.0);
    plot.setXAxis(axis);
    connect(&plot, &QAccelPlot::PlotView::mouseReleased, [](QAccelPlot::PlotMouseEvent* event) { event->accept(); });

    const auto pressPosition = QPointF{50.0, 50.0};
    auto press = QMouseEvent{QEvent::MouseButtonPress, pressPosition, pressPosition, pressPosition, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mousePressEvent(&press);
    auto release = QMouseEvent{QEvent::MouseButtonRelease, pressPosition, pressPosition, pressPosition, Qt::LeftButton, Qt::NoButton, Qt::NoModifier};
    plot.mouseReleaseEvent(&release);

    const auto minAfterRelease = axis->viewportMin();
    const auto maxAfterRelease = axis->viewportMax();
    const auto movePosition = QPointF{75.0, 50.0};
    auto move = QMouseEvent{QEvent::MouseMove, movePosition, movePosition, movePosition, Qt::NoButton, Qt::NoButton, Qt::NoModifier};
    plot.mouseMoveEvent(&move);

    QCOMPARE(axis->viewportMin(), minAfterRelease);
    QCOMPARE(axis->viewportMax(), maxAfterRelease);
}

void TestPlotAppearance::horizontalOnlyWheelScrollDoesNotZoom()
{
    auto plot = TestablePlot{};
    plot.setSize({200.0, 100.0});
    auto* axis = new QAccelPlot::Axis{&plot};
    axis->setViewportMin(0.0);
    axis->setViewportMax(100.0);
    plot.setXAxis(axis);

    const auto minBefore = axis->viewportMin();
    const auto maxBefore = axis->viewportMax();

    const auto pos = QPointF{100.0, 50.0};
    auto horizontalScroll = QWheelEvent{pos, pos, QPoint(0, 0), QPoint(120, 0), Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false};
    plot.wheelEvent(&horizontalScroll);

    QCOMPARE(axis->viewportMin(), minBefore);
    QCOMPARE(axis->viewportMax(), maxBefore);
}

void TestPlotAppearance::mouseMovedFiresWhileHoveringWithoutButton()
{
    auto plot = TestablePlot{};
    plot.setSize({200.0, 100.0});

    auto movedX = qreal{};
    auto movedButtons = -1;
    connect(&plot, &QAccelPlot::PlotView::mouseMoved, [&](QAccelPlot::PlotMouseEvent* event) {
        movedX = event->x();
        movedButtons = event->button();
    });

    const auto pos = QPointF{40.0, 25.0};
    auto hover = QAccelPlotTest::hoverEvent(QEvent::HoverMove, pos, QPointF{10.0, 25.0});
    plot.hoverMoveEvent(&hover);

    QCOMPARE(movedX, 40.0);
    QCOMPARE(movedButtons, static_cast<int>(Qt::NoButton));
}

void TestPlotAppearance::mouseMovedReachesQmlHandler()
{
    auto engine = QQmlEngine{};
    auto component = QQmlComponent{&engine};
    component.setData(R"(
        import QAccelPlot as QAccelPlot
        QAccelPlot.PlotView {
            width: 200; height: 100
            property real movedX: -1
            onMouseMoved: (mouse) => { movedX = mouse.x }
        }
    )",
        QUrl{});
    auto plot = std::unique_ptr<QObject>{component.create()};
    QVERIFY2(plot, qPrintable(component.errorString()));

    auto hover = QAccelPlotTest::hoverEvent(QEvent::HoverMove, QPointF{40.0, 25.0}, QPointF{10.0, 25.0});
    QCoreApplication::sendEvent(plot.get(), &hover);

    QCOMPARE(plot->property("movedX").toReal(), 40.0);
}

void TestPlotAppearance::mouseMovedReportsHeldButtons()
{
    auto plot = TestablePlot{};
    plot.setSize({200.0, 100.0});

    auto button = Qt::MouseButton{Qt::LeftButton};
    auto buttons = Qt::MouseButtons{};
    connect(&plot, &QAccelPlot::PlotView::mouseMoved, [&](QAccelPlot::PlotMouseEvent* event) {
        button = event->button();
        buttons = event->buttons();
    });

    const auto pos = QPointF{75.0, 50.0};
    auto move = QMouseEvent{QEvent::MouseMove, pos, pos, pos, Qt::NoButton, Qt::LeftButton | Qt::RightButton, Qt::NoModifier};
    plot.mouseMoveEvent(&move);

    QCOMPARE(button, Qt::NoButton);
    QCOMPARE(buttons, Qt::LeftButton | Qt::RightButton);
}

void TestPlotAppearance::mouseMovedDoesNotFireTwiceWhileDragging()
{
    auto plot = TestablePlot{};
    plot.setSize({200.0, 100.0});
    auto* axis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(axis);

    auto moveCount = 0;
    connect(&plot, &QAccelPlot::PlotView::mouseMoved, [&](QAccelPlot::PlotMouseEvent*) { ++moveCount; });

    const auto pressPosition = QPointF{50.0, 50.0};
    auto press = QMouseEvent{QEvent::MouseButtonPress, pressPosition, pressPosition, pressPosition, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mousePressEvent(&press);

    // A drag delivers a mouse move; any hover move Qt also synthesizes must not emit a second time.
    const auto movePosition = QPointF{75.0, 50.0};
    auto move = QMouseEvent{QEvent::MouseMove, movePosition, movePosition, movePosition, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mouseMoveEvent(&move);
    auto hover = QAccelPlotTest::hoverEvent(QEvent::HoverMove, movePosition, pressPosition);
    plot.hoverMoveEvent(&hover);

    QCOMPARE(moveCount, 1);
}

void TestPlotAppearance::tickOverlapChangeTriggersRelayout()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 200.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    const auto heightBefore = xAxis->height();

    xAxis->ticker()->setTickLengthIn(50.0);

    QCOMPARE(xAxis->height(), heightBefore + 42.0);
}

void TestPlotAppearance::labelOverflowChangeTriggersRelayout()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 200.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    const auto widthBefore = xAxis->width();

    xAxis->setOrientation(Qt::Vertical);

    QCOMPARE(xAxis->width(), widthBefore - 30.0);
}

void TestPlotAppearance::hiddenAxesDoNotReserveLayoutSpace()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 200.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis{&plot};
    auto* yAxis = new QAccelPlot::Axis{&plot};
    plot.setXAxis(xAxis);
    plot.setYAxis(yAxis);

    QCOMPARE(plot.plotRect(), QRectF(60.0, 10.0, 230.0, 130.0));

    const QSignalSpy plotRectChanged(&plot, &QAccelPlot::PlotView::plotRectChanged);
    yAxis->setVisible(false);
    QCOMPARE(plot.plotRect(), QRectF(10.0, 10.0, 280.0, 130.0));
    QCOMPARE(yAxis->size(), QSizeF{});
    QCOMPARE(plotRectChanged.count(), 1);

    xAxis->setVisible(false);
    QCOMPARE(plot.plotRect(), QRectF(10.0, 10.0, 280.0, 180.0));
    QCOMPARE(xAxis->size(), QSizeF{});
    QCOMPARE(plotRectChanged.count(), 2);

    yAxis->setVisible(true);
    QCOMPARE(plot.plotRect(), QRectF(60.0, 10.0, 230.0, 180.0));
    QVERIFY(!yAxis->size().isEmpty());
    QCOMPARE(plotRectChanged.count(), 3);
}

void TestPlotAppearance::hiddenAxisRetainsCoordinateMapping()
{
    TestablePlot plot;
    plot.setSize({300.0, 200.0});
    plot.setPadding(10.0);

    auto* yAxis = new QAccelPlot::Axis{&plot};
    yAxis->setViewportMin(-20.0);
    yAxis->setViewportMax(80.0);
    yAxis->setVisible(false);
    plot.setYAxis(yAxis);

    const auto dataValue = 35.0;
    const auto pixel = plot.dataToPixelY(dataValue);
    QVERIFY(qFuzzyCompare(plot.pixelToDataY(pixel), dataValue));
    QCOMPARE(yAxis->viewportMin(), -20.0);
    QCOMPARE(yAxis->viewportMax(), 80.0);

    const auto pressPosition = QPointF{150.0, 100.0};
    auto press = QMouseEvent{QEvent::MouseButtonPress, pressPosition, pressPosition, pressPosition, Qt::LeftButton, Qt::LeftButton, Qt::NoModifier};
    plot.mousePressEvent(&press);
    const auto movePosition = QPointF{150.0, 120.0};
    auto move = QMouseEvent{QEvent::MouseMove, movePosition, movePosition, movePosition, Qt::NoButton, Qt::LeftButton, Qt::NoModifier};
    plot.mouseMoveEvent(&move);

    QVERIFY(yAxis->viewportMin() > -20.0);
    QVERIFY(yAxis->viewportMax() > 80.0);
}

void TestPlotAppearance::hiddenExtraAxisDoesNotReserveLayoutSpace()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 250.0});
    plot.setPadding(10.0);

    auto* extraAxis = new QAccelPlot::Axis{&plot};
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    const auto visiblePlotRect = plot.plotRect();

    extraAxis->setVisible(false);
    QCOMPARE(plot.plotRect(), QRectF(10.0, 10.0, 280.0, 230.0));
    QCOMPARE(extraAxis->size(), QSizeF{});

    extraAxis->setVisible(true);
    QCOMPARE(plot.plotRect(), visiblePlotRect);
    QVERIFY(!extraAxis->size().isEmpty());
}

void TestPlotAppearance::destroyedAxesAreUnregistered()
{
    QAccelPlot::PlotView plot;
    plot.setSize({300.0, 250.0});
    plot.setPadding(10.0);

    auto* xAxis = new QAccelPlot::Axis;
    plot.setXAxis(xAxis);
    delete xAxis;
    QCOMPARE(plot.xAxis(), nullptr);

    auto* extraAxis = new QAccelPlot::Axis;
    auto extraAxes = plot.extraAxes();
    extraAxes.append(&extraAxes, extraAxis);
    QCOMPARE(extraAxes.count(&extraAxes), 1);

    delete extraAxis;
    QCOMPARE(extraAxes.count(&extraAxes), 0);
    QCOMPARE(plot.plotRect(), QRectF(10.0, 10.0, 280.0, 230.0));
}

void TestPlotAppearance::destroyedSeriesAreUnregistered()
{
    auto plot = QAccelPlot::PlotView{};
    auto* curve = new QAccelPlot::LineCurve;
    curve->setParentItem(&plot);
    QCOMPARE(plot.series().size(), 1);
    auto changed = QSignalSpy{&plot, &QAccelPlot::PlotView::seriesChanged};

    delete curve;

    QVERIFY(plot.series().isEmpty());
    QCOMPARE(changed.count(), 1);
    plot.setPadding(25.0);
}

void TestPlotAppearance::reparentedSeriesAreUnregistered()
{
    auto first = QAccelPlot::PlotView{};
    auto second = QAccelPlot::PlotView{};
    auto* curve = new QAccelPlot::LineCurve;
    curve->setParentItem(&first);
    curve->setParentItem(&second);
    QVERIFY(first.series().isEmpty());
    QCOMPARE(second.series().size(), 1);
    auto firstChanged = QSignalSpy{&first, &QAccelPlot::PlotView::seriesChanged};

    delete curve;

    QVERIFY(second.series().isEmpty());
    QCOMPARE(firstChanged.count(), 0);
}

QTEST_MAIN(TestPlotAppearance)
#include "tst_plot_appearance.moc"
