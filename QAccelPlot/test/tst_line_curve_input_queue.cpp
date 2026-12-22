//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
// Feeds a LineCurve from a LockFreeQueue, with and without a window that draws it.
//
#include "WindowPlacement.hpp"

#include "QAccelPlot/axis/Axis.hpp"
#include "QAccelPlot/data/LockFreeQueue.hpp"
#include "QAccelPlot/series/LineCurve.hpp"

#include <QGuiApplication>
#include <QQuickWindow>
#include <QRegularExpression>
#include <QSignalSpy>
#include <QtTest/QtTest>

#include <atomic>
#include <cmath>
#include <memory>
#include <thread>
#include <vector>

namespace QAccelPlot {

namespace {

constexpr auto kSize = 200;
// Several times the interval at which an idle curve checks its queue.
constexpr auto kIdleWaitMs = 300;

template <typename T> bool pushPoints(LockFreeQueue<T>& queue, const std::vector<T>& values)
{
    const auto count = static_cast<int>(values.size() / 2);
    return queue.tryPush(values.data(), count) == count;
}

// A shown window that draws one curve.
class CurveWindow {
public:
    CurveWindow()
    {
        window_.resize(kSize, kSize);
        QAccelPlotTest::moveAwayFromCursor(window_);
        xAxis_.setOrientation(Qt::Horizontal);
        yAxis_.setOrientation(Qt::Vertical);
        curve_.setParentItem(window_.contentItem());
        curve_.setXAxis(&xAxis_);
        curve_.setYAxis(&yAxis_);
        curve_.setPlotRect({0, 0, kSize, kSize});
    }

    ~CurveWindow()
    {
        curve_.setParentItem(nullptr);
    }

    CurveWindow(const CurveWindow&) = delete;
    CurveWindow& operator=(const CurveWindow&) = delete;

    bool show()
    {
        window_.show();
        return QTest::qWaitForWindowExposed(&window_);
    }

    QQuickWindow& window()
    {
        return window_;
    }

    LineCurve& curve()
    {
        return curve_;
    }

private:
    QQuickWindow window_;
    Axis xAxis_;
    Axis yAxis_;
    LineCurve curve_;
};

} // namespace

class LineCurveInputQueueTest : public QObject {
    Q_OBJECT

private slots:
    void curveWithoutWindowReadsDoubles();
    void curveWithoutWindowReadsFloats();
    void queueOfOtherItemSizeIsRejected();
    void queueCanBeReplacedAndRemoved();
    void queueCanBeRemovedWhileItsDataArrives();
    void queueOutlivesItsCurve();
    void curveTakesNewDataOncePerFrame();
    void idleCurveDoesNotRepaint();
    void undrawnCurveKeepsReading_data();
    void undrawnCurveKeepsReading();
};

void LineCurveInputQueueTest::curveWithoutWindowReadsDoubles()
{
    // A timestamp that a float can't hold.
    constexpr auto kTimestamp = 1'789'032'600'001.0;
    const auto queue = std::make_shared<LockFreeQueue<double>>(16, 2);
    auto curve = LineCurve{};
    QVERIFY(pushPoints(*queue, {1, 10}));
    curve.setInputQueue(queue);
    QTRY_COMPARE(curve.count(), 1);

    QVERIFY(pushPoints(*queue, {2, -20, kTimestamp, 30}));
    QTRY_COMPARE(curve.count(), 3);
    QCOMPARE(curve.xDataRange()->max, kTimestamp);
    QCOMPARE(curve.yDataRange()->min, -20.0);
    QCOMPARE(queue->count(), 0);
}

void LineCurveInputQueueTest::curveWithoutWindowReadsFloats()
{
    const auto queue = std::make_shared<LockFreeQueue<float>>(16, 2);
    auto curve = LineCurve{};
    curve.setInputQueue(queue);
    QVERIFY(pushPoints(*queue, {1, 10, 2, 20}));
    QTRY_COMPARE(curve.count(), 2);
    QCOMPARE(curve.xDataRange()->max, 2.0);
    QCOMPARE(curve.yDataRange()->max, 20.0);
}

void LineCurveInputQueueTest::queueOfOtherItemSizeIsRejected()
{
    const auto queue = std::make_shared<LockFreeQueue<double>>(16, 2);
    const auto triples = std::make_shared<LockFreeQueue<double>>(16, 3);
    const auto singles = std::make_shared<LockFreeQueue<float>>(16, 1);
    auto curve = LineCurve{};
    curve.setInputQueue(queue);

    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{"needs 2 values per item, got 3"});
    curve.setInputQueue(triples);
    QTest::ignoreMessage(QtWarningMsg, QRegularExpression{"needs 2 values per item, got 1"});
    curve.setInputQueue(singles);

    // The curve still reads the queue it had.
    const auto values = std::vector<double>{1, 2, 3};
    QCOMPARE(triples->tryPush(values.data(), 1), 1);
    QVERIFY(pushPoints(*queue, {1, 10}));
    QTRY_COMPARE(curve.count(), 1);
    QCOMPARE(triples->count(), 1);
}

void LineCurveInputQueueTest::queueCanBeReplacedAndRemoved()
{
    const auto first = std::make_shared<LockFreeQueue<double>>(16, 2);
    const auto second = std::make_shared<LockFreeQueue<float>>(16, 2);
    auto curve = LineCurve{};
    curve.setInputQueue(first);
    curve.setInputQueue(second);
    QCOMPARE(first.use_count(), 1L);

    QVERIFY(pushPoints(*first, {1, 10}));
    QVERIFY(pushPoints(*second, {2, 20}));
    QTRY_COMPARE(curve.count(), 1);
    QCOMPARE(curve.xDataRange()->min, 2.0);

    curve.setInputQueue(nullptr);
    QCOMPARE(second.use_count(), 1L);
    QVERIFY(pushPoints(*second, {3, 30}));
    QTest::qWait(kIdleWaitMs);
    QCOMPARE(curve.count(), 1);
    QCOMPARE(first->count(), 1);
    QCOMPARE(second->count(), 1);
}

void LineCurveInputQueueTest::queueCanBeRemovedWhileItsDataArrives()
{
    const auto queue = std::make_shared<LockFreeQueue<double>>(16, 2);
    auto curve = LineCurve{};
    curve.setInputQueue(queue);
    connect(&curve, &LineCurve::countChanged, &curve, [&curve] { curve.setInputQueue(nullptr); });
    QVERIFY(pushPoints(*queue, {1, 10, 2, 20}));
    QTRY_COMPARE(curve.count(), 2);
    QCOMPARE(queue.use_count(), 1L);

    QVERIFY(pushPoints(*queue, {3, 30}));
    QTest::qWait(kIdleWaitMs);
    QCOMPARE(curve.count(), 2);
}

void LineCurveInputQueueTest::queueOutlivesItsCurve()
{
    const auto queue = std::make_shared<LockFreeQueue<double>>(1000, 2);
    auto stop = std::atomic<bool>{false};
    auto producer = std::thread{[queue, &stop] {
        for (auto x = 0.0; !stop; ++x) {
            pushPoints(*queue, {x, x});
            std::this_thread::yield();
        }
    }};

    auto curve = std::make_unique<LineCurve>();
    curve->setInputQueue(queue);
    const auto received = QTest::qWaitFor([&curve] { return curve->count() > 0; });
    curve.reset();
    const auto filledUp = QTest::qWaitFor([&queue] { return queue->count() == queue->capacity(); });
    stop = true;
    producer.join();

    QVERIFY(received);
    QVERIFY(filledUp);
    QCOMPARE(queue.use_count(), 1L);
    QCOMPARE(queue->count(), 1000);
}

void LineCurveInputQueueTest::curveTakesNewDataOncePerFrame()
{
    auto scene = CurveWindow{};
    QVERIFY(scene.show());
    const auto queue = std::make_shared<LockFreeQueue<float>>(65536, 2);
    scene.curve().setInputQueue(queue);

    // Data is waiting before every frame, so each frame takes it once.
    constexpr auto kFrames = 30;
    auto frames = 0;
    auto pushed = 0;
    const auto updates = QSignalSpy{&scene.curve(), &LineCurve::dataRevisionChanged};
    connect(&scene.window(), &QQuickWindow::afterAnimating, &scene.curve(), [&] {
        if (++frames < kFrames) {
            ++pushed;
            pushPoints(*queue, {static_cast<float>(pushed), 0.5F});
        }
    });
    scene.window().update();
    QTRY_VERIFY(frames >= kFrames);
    QTRY_COMPARE(scene.curve().count(), pushed);

    QVERIFY2(updates.count() >= kFrames / 2 && updates.count() <= kFrames, qPrintable(QString::number(updates.count())));
}

void LineCurveInputQueueTest::idleCurveDoesNotRepaint()
{
    auto scene = CurveWindow{};
    QVERIFY(scene.show());
    const auto queue = std::make_shared<LockFreeQueue<float>>(16, 2);
    scene.curve().setInputQueue(queue);
    QTest::qWait(kIdleWaitMs);

    const auto frames = QSignalSpy{&scene.window(), &QQuickWindow::afterAnimating};
    QTest::qWait(kIdleWaitMs);
    QCOMPARE(frames.count(), 0);

    // New data wakes the curve, and a few frames later it is idle again.
    QVERIFY(pushPoints(*queue, {1, 10}));
    QTRY_COMPARE(scene.curve().count(), 1);
    QTest::qWait(kIdleWaitMs);
    const auto framesOfOneBatch = frames.count();
    QVERIFY2(framesOfOneBatch >= 1 && framesOfOneBatch <= 3, qPrintable(QString::number(framesOfOneBatch)));
    QTest::qWait(kIdleWaitMs);
    QCOMPARE(frames.count(), framesOfOneBatch);
}

void LineCurveInputQueueTest::undrawnCurveKeepsReading_data()
{
    QTest::addColumn<bool>("windowHidden");
    QTest::newRow("hidden window") << true;
    QTest::newRow("hidden curve") << false;
}

void LineCurveInputQueueTest::undrawnCurveKeepsReading()
{
    QFETCH(const bool, windowHidden);
    auto scene = CurveWindow{};
    QVERIFY(scene.show());
    const auto queue = std::make_shared<LockFreeQueue<float>>(16, 2);
    scene.curve().setInputQueue(queue);
    QVERIFY(pushPoints(*queue, {1, 10}));
    QTRY_COMPARE(scene.curve().count(), 1);

    if (windowHidden) {
        scene.window().hide();
    } else {
        scene.curve().setVisible(false);
    }
    QTest::qWait(kIdleWaitMs);
    const auto frames = QSignalSpy{&scene.window(), &QQuickWindow::afterAnimating};
    for (auto batch = 2; batch <= 4; ++batch) {
        QVERIFY(pushPoints(*queue, {static_cast<float>(batch), 10}));
        QTRY_COMPARE(scene.curve().count(), batch);
    }
    QTest::qWait(kIdleWaitMs);
    // Qt Quick renders a shown window for every change of a hidden item, but reading asks for no more frames.
    QVERIFY2(frames.count() <= (windowHidden ? 0 : 3), qPrintable(QString::number(frames.count())));

    scene.window().show();
    scene.curve().setVisible(true);
    QVERIFY(pushPoints(*queue, {5, 10}));
    QTRY_COMPARE(scene.curve().count(), 5);
#if QT_VERSION < QT_VERSION_CHECK(6, 3, 2)
    if (QGuiApplication::platformName() == QLatin1String("xcb") && !QTest::qWaitForWindowExposed(&scene.window())) {
        QSKIP("This Qt version shows a hidden X11 window again only when a window manager runs");
    }
#endif
    QTRY_VERIFY(frames.count() > 0);
}

} // namespace QAccelPlot

QTEST_MAIN(QAccelPlot::LineCurveInputQueueTest)

#include "tst_line_curve_input_queue.moc"
