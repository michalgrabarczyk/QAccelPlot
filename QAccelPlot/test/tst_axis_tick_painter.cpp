//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "HoverEvents.hpp"
#include "QAccelPlot/axis/AxisLabel.hpp"
#include "QAccelPlot/axis/AxisTickPainter.hpp"
#include "QAccelPlot/formatters/DateTimeTickLabelFormatter.hpp"
#include "QAccelPlot/formatters/TextTickLabelFormatter.hpp"
#include "QAccelPlot/formatters/TickLabelFormatter.hpp"
#include "QAccelPlot/formatters/UnitTickLabelFormatter.hpp"

#include <QDateTime>
#include <QHoverEvent>
#include <QImage>
#include <QJSEngine>
#include <QMutex>
#include <QPainter>
#include <QQuickWindow>
#include <QThread>
#include <QtTest/QtTest>

#include <algorithm>
#include <cstdlib>
#include <limits>
#include <optional>
#include <utility>

using ExplicitValues = std::optional<QList<qreal>>;

namespace {

QString describe(const QRect& rect)
{
    return QStringLiteral("(%1, %2) %3x%4").arg(rect.x()).arg(rect.y()).arg(rect.width()).arg(rect.height());
}

// Tells clipped text (smaller ink bounds) from rasterization differences (equal bounds, small alpha differences).
QString describeDifference(const QImage& actual, const QImage& expected)
{
    auto differing = QRect{};
    auto actualInk = QRect{};
    auto expectedInk = QRect{};
    auto differingPixels = 0;
    auto largestAlphaDifference = 0;
    for (auto y = 0; y < actual.height(); ++y) {
        for (auto x = 0; x < actual.width(); ++x) {
            const auto pixel = QRect{x, y, 1, 1};
            const auto actualAlpha = qAlpha(actual.pixel(x, y));
            const auto expectedAlpha = qAlpha(expected.pixel(x, y));
            if (actualAlpha > 0) {
                actualInk |= pixel;
            }
            if (expectedAlpha > 0) {
                expectedInk |= pixel;
            }
            if (actual.pixel(x, y) != expected.pixel(x, y)) {
                ++differingPixels;
                differing |= pixel;
                largestAlphaDifference = std::max(largestAlphaDifference, std::abs(actualAlpha - expectedAlpha));
            }
        }
    }
    return QStringLiteral("%1 pixels differ within %2, alpha by up to %3; ink bounds %4, expected %5")
        .arg(differingPixels)
        .arg(describe(differing))
        .arg(largestAlphaDifference)
        .arg(describe(actualInk), describe(expectedInk));
}

class FixedTickLabelFormatter final : public QAccelPlot::TickLabelFormatter {
public:
    explicit FixedTickLabelFormatter(QString label)
        : label_(std::move(label))
    {
    }

protected:
    QString doFormat(qreal, qreal) const override
    {
        return label_;
    }

private:
    QString label_;
};

class MinimumStepTickLabelFormatter final : public QAccelPlot::TickLabelFormatter {
public:
    explicit MinimumStepTickLabelFormatter(const qreal minimumStep)
        : minimumStep_(minimumStep)
    {
    }

    qreal minimumTickStep() const override
    {
        return minimumStep_;
    }

protected:
    QString doFormat(qreal, qreal) const override
    {
        return {};
    }

private:
    qreal minimumStep_;
};

class RecordingTickLabelFormatter final : public QAccelPlot::TickLabelFormatter {
public:
    mutable QList<QPair<qreal, qreal>> calls;

protected:
    QString doFormat(const qreal value, const qreal tickStep) const override
    {
        calls.append({value, tickStep});
        return QString::number(value);
    }
};

// Puts ticks at fixed values and records what the axis asked for.
class FixedValuesTickLabelFormatter final : public QAccelPlot::TickLabelFormatter {
public:
    mutable QList<QAccelPlot::TickRequest> requests;

    std::optional<QAccelPlot::AxisTickValues> tickValues(const QAccelPlot::TickRequest& request) const override
    {
        requests.append(request);
        return QAccelPlot::AxisTickValues{{3.0, 7.0}, {5.0}, 4.0, false};
    }

protected:
    QString doFormat(const qreal value, [[maybe_unused]] const qreal tickStep) const override
    {
        return QString::number(value);
    }
};

// Returns the epoch milliseconds of a local time on 2026-06-01, a day without a clock change in any time zone.
qreal onFirstOfJune(const int hour, const int minute = 0, const int second = 0)
{
    return static_cast<qreal>(QDateTime{QDate{2026, 6, 1}, QTime{hour, minute, second}}.toMSecsSinceEpoch());
}

// Labels a whole tick set at once: "t0", "t1", ... with the unit text "u".
class TickSetRecordingFormatter final : public QAccelPlot::TickLabelFormatter {
public:
    mutable QList<QAccelPlot::TickSet> tickSets;

protected:
    QString doFormat(qreal, qreal) const override
    {
        return QStringLiteral("per-tick");
    }

    QAccelPlot::TickSetLabels doFormatTicks(const QAccelPlot::TickSet& tickSet) const override
    {
        tickSets.append(tickSet);
        auto result = QAccelPlot::TickSetLabels{{}, QStringLiteral("u"), {}};
        for (auto i = 0; i < tickSet.values.size(); ++i) {
            result.labels.append(QStringLiteral("t%1").arg(i));
        }
        return result;
    }
};

class ThreadRecordingTickLabelFormatter final : public QAccelPlot::TickLabelFormatter {
public:
    QList<QThread*> formatThreads() const
    {
        const auto locker = QMutexLocker{&mutex_};
        return formatThreads_;
    }

protected:
    QString doFormat(qreal value, qreal) const override
    {
        const auto locker = QMutexLocker{&mutex_};
        formatThreads_.append(QThread::currentThread());
        return QString::number(value);
    }

private:
    mutable QMutex mutex_;
    mutable QList<QThread*> formatThreads_;
};

class PaintThreadRecordingAxis final : public QAccelPlot::Axis {
public:
    using QAccelPlot::Axis::Axis;

    QThread* paintThread() const
    {
        const auto locker = QMutexLocker{&mutex_};
        return paintThread_;
    }

    void paint(QPainter* painter) override
    {
        {
            const auto locker = QMutexLocker{&mutex_};
            paintThread_ = QThread::currentThread();
        }
        QAccelPlot::Axis::paint(painter);
    }

private:
    mutable QMutex mutex_;
    QThread* paintThread_{nullptr};
};

class HoverableAxis final : public QAccelPlot::Axis {
public:
    using QAccelPlot::Axis::Axis;
    using QAccelPlot::Axis::hoverEnterEvent;
    using QAccelPlot::Axis::hoverLeaveEvent;
};

// Counts the pixels of an axis painted in the primary \a color. Antialiased pixels are matched by
// which channels are set, because their channel values depend on coverage and the raster backend.
int countPaintedPixels(QAccelPlot::Axis& axis, const QColor& color)
{
    const auto hasSameChannels = [&color](const QRgb pixel) {
        return (qRed(pixel) > 0) == (color.red() > 0) && (qGreen(pixel) > 0) == (color.green() > 0) && (qBlue(pixel) > 0) == (color.blue() > 0);
    };
    auto image = QImage{axis.size().toSize(), QImage::Format_ARGB32};
    image.fill(Qt::transparent);
    auto painter = QPainter{&image};
    axis.paint(&painter);
    painter.end();
    auto count = 0;
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = 0; x < image.width(); ++x) {
            const auto pixel = image.pixel(x, y);
            count += qAlpha(pixel) > 0 && hasSameChannels(pixel) ? 1 : 0;
        }
    }
    return count;
}

class PolishableAxis final : public QAccelPlot::Axis {
public:
    using QAccelPlot::Axis::Axis;
    using QAccelPlot::Axis::updatePolish;
};

QRect inkBounds(const QImage& image)
{
    auto bounds = QRect{};
    for (auto y = 0; y < image.height(); ++y) {
        for (auto x = 0; x < image.width(); ++x) {
            if (qAlpha(image.pixel(x, y)) > 0) {
                bounds |= QRect{x, y, 1, 1};
            }
        }
    }
    return bounds;
}

// Hides everything but the tick labels of \a axis, drawn in \a font and rotated by \a rotation degrees.
void showOnlyTickLabels(QAccelPlot::Axis& axis, const QFont& font, const qreal rotation)
{
    auto* ticker = axis.ticker();
    ticker->setSubtickCount(0);
    ticker->setTickColor(Qt::transparent);
    ticker->setTickLabelColor(Qt::white);
    ticker->setTickLabelFont(font);
    ticker->setTickLabelRotation(rotation);
    axis.setBaselineColor(Qt::transparent);
}

QImage paintAxis(QAccelPlot::Axis& axis)
{
    auto image = QImage{axis.size().toSize(), QImage::Format_ARGB32_Premultiplied};
    image.fill(Qt::transparent);
    auto painter = QPainter{&image};
    axis.paint(&painter);
    return image;
}

// Returns the ink bounds of \a label drawn unclipped, rotated by \a rotation degrees around \a center.
QRect referenceLabelInk(const QSize& size, const QFont& font, const QString& label, const qreal rotation, const QPointF& center)
{
    auto image = QImage{size, QImage::Format_ARGB32_Premultiplied};
    image.fill(Qt::transparent);
    auto painter = QPainter{&image};
    painter.setFont(font);
    painter.setPen(Qt::white);
    painter.translate(center);
    painter.rotate(rotation);
    painter.drawText(QRectF{-100.0, -50.0, 200.0, 100.0}, Qt::AlignCenter, label);
    painter.end();
    return inkBounds(image);
}

// Antialiasing at subpixel offsets can spread ink by one pixel.
bool inkMatches(const QRect& actual, const QRect& expected)
{
    constexpr auto kTolerance = 1;
    return std::abs(actual.left() - expected.left()) <= kTolerance && std::abs(actual.right() - expected.right()) <= kTolerance
        && std::abs(actual.top() - expected.top()) <= kTolerance && std::abs(actual.bottom() - expected.bottom()) <= kTolerance;
}

// Compares only the extent along the axis, within the antialiasing tolerance of inkMatches().
bool inkMatchesAlongAxis(const QRect& actual, const QRect& expected, const Qt::Orientation orientation)
{
    constexpr auto kTolerance = 1;
    if (orientation == Qt::Horizontal) {
        return std::abs(actual.left() - expected.left()) <= kTolerance && std::abs(actual.right() - expected.right()) <= kTolerance;
    }
    return std::abs(actual.top() - expected.top()) <= kTolerance && std::abs(actual.bottom() - expected.bottom()) <= kTolerance;
}

// Returns the ink bounds of \a image within \a area, in image coordinates.
QRect inkBoundsIn(const QImage& image, const QRect& area)
{
    const auto bounds = inkBounds(image.copy(area));
    return bounds.isNull() ? bounds : bounds.translated(area.topLeft());
}

QStringList tickLabels(const QAccelPlot::AxisTicks& ticks)
{
    auto labels = QStringList{};
    for (const auto& tick : ticks.majorTicks) {
        labels.append(tick.label);
    }
    return labels;
}

// Sets each list of ticker that has a value.
void setExplicitValues(QAccelPlot::AxisTicker& ticker, const ExplicitValues& tickValues, const ExplicitValues& subtickValues)
{
    if (tickValues) {
        ticker.setTickValues(*tickValues);
    }
    if (subtickValues) {
        ticker.setSubtickValues(*subtickValues);
    }
}

QList<qreal> tickValues(const QAccelPlot::AxisTicks& ticks)
{
    auto values = QList<qreal>{};
    for (const auto& tick : ticks.majorTicks) {
        values.append(tick.value);
    }
    return values;
}

QList<bool> boundFlags(const QAccelPlot::AxisTicks& ticks)
{
    auto flags = QList<bool>{};
    for (const auto& tick : ticks.majorTicks) {
        flags.append(tick.bound);
    }
    return flags;
}

} // namespace

class TestAxisTickPainter : public QObject {
    Q_OBJECT

private slots:
    void logTickControls_data();
    void logTickControls();
    void initTestCase();

    void computeNiceStep_roundRange();
    void computeNiceStep_subUnitRange();
    void computeNiceStep_negativeToPositive();
    void computeNiceStep_nonRoundRange();
    void computeNiceStep_zeroRange();
    void computeNiceStep_zeroTickCount();
    void computeNiceStep_singleTick();

    // Corner cases
    void computeNiceStep_veryLargeRange();
    void computeNiceStep_verySmallFractionalRange();
    void computeNiceStep_negativeOnlyRange();
    void computeNiceStep_residualAtTwoBoundary();
    void paintTicks_timeLabelsMatchUnclippedReference();
    void paintTicks_verticalLabelsUseAvailableWidth();
    void axis_rotatedTickLabelsSitBesideTheirTick_data();
    void axis_rotatedTickLabelsSitBesideTheirTick();
    void axis_rotatedEdgeTickLabelsStayInsideAxis();
    void axis_boundLabelsAlignInward_data();
    void axis_boundLabelsAlignInward();
    void axis_overlappingBoundLabelsHideTheUpperOne();
    void axis_rotatedBoundLabelsThatNoLongerOverlapAreBothShown();
    void axis_roundLabelOverlappingABoundLabelIsHidden();

    void computeTicks_linearTicksAndLabels();
    void computeTicks_passesTickStepToFormatter();
    void computeTicks_linearLabelsShareDecimals_data();
    void computeTicks_linearLabelsShareDecimals();
    void computeTicks_zoomedCategoryAxisKeepsWholeSteps_data();
    void computeTicks_zoomedCategoryAxisKeepsWholeSteps();
    void computeTickValues_formatterMinimumStepRaisesStep();
    void computeTickValues_logScaleIgnoresMinimumStep();
    void computeTicks_dateTimeTicksFollowTheClock_data();
    void computeTicks_dateTimeTicksFollowTheClock();
    void computeTicks_dateTimeTicksAndBounds();
    void computeTicks_dateTimeCallbackReceivesTheCalendarStep();
    void computeTickValues_formatterChoosesTheValues();
    void computeTickValues_logScaleIgnoresTheFormatterValues();
    void computeTickValues_beyondTheCalendarUsesRoundValues();
    void computeTickValues_hugeCountsStayBounded_data();
    void computeTickValues_hugeCountsStayBounded();
    void computeTicks_logScaleTicksAndSubticks();
    void computeTicks_logScaleMajorTicksReceiveNonZeroStep();
    void computeTicks_logScaleLabelsUsePowersOfTen();
    void computeTicks_logScaleInsideOneDecadeLabelsRoundValues_data();
    void computeTicks_logScaleInsideOneDecadeLabelsRoundValues();
    void computeTicks_nullTickerIsEmpty();
    void computeTicks_degenerateViewportIsEmpty_data();
    void computeTicks_degenerateViewportIsEmpty();
    void computeTicks_formatterSeesLinearTickSet();
    void computeTicks_formatterSeesLogTickSet();
    void computeTicks_carriesFormatterLabelsAndUnitText();
    void computeTicks_boundsLabelTheViewportBounds_data();
    void computeTicks_boundsLabelTheViewportBounds();
    void computeTicks_boundsAreMarkedInTheTickSet();
    void computeTicks_boundLabelsFollowPinnedDecimals();
    void computeTicks_logBoundsLabelThreeDigitsOfTheirOwnValue_data();
    void computeTicks_logBoundsLabelThreeDigitsOfTheirOwnValue();
    void computeTicks_logBoundLabelsFollowPinnedDecimals();
    void computeTicks_roundValuesAndBoundsAddTheBoundsToTheRoundTicks();
    void computeTicks_roundTickAtABoundMergesIntoTheBound();
    void computeTicks_roundValuesAndBoundsFollowPinnedDecimals();
    void computeTicks_logRoundValuesAndBoundsKeepDecadesAsPowersOfTen();
    void computeTickValues_applyTickPlacement();
    void computeTicks_boundsDrawNoSubtickMarks();
    void computeTickValues_explicitValuesReplaceCalculatedOnes_data();
    void computeTickValues_explicitValuesReplaceCalculatedOnes();
    void computeTickValues_invalidExplicitValuesAreSkipped_data();
    void computeTickValues_invalidExplicitValuesAreSkipped();
    void computeTickValues_explicitValuesKeepABoundLostToRounding();
    void computeTickValues_explicitValuesIgnoreTheCounts_data();
    void computeTickValues_explicitValuesIgnoreTheCounts();
    void computeTickValues_limitsVisibleExplicitValues();
    void computeTickValues_explicitTickNextToABoundIsKept_data();
    void computeTickValues_explicitTickNextToABoundIsKept();
    void computeTicks_boundsAlwaysDrawExplicitSubticks();
    void computeTicks_explicitLinearLabelsHaveTheDecimalsTheyNeed_data();
    void computeTicks_explicitLinearLabelsHaveTheDecimalsTheyNeed();
    void computeTicks_explicitLogLabels_data();
    void computeTicks_explicitLogLabels();
    void computeTicks_explicitLabelsWithBoundTicks_data();
    void computeTicks_explicitLabelsWithBoundTicks();
    void computeTicks_explicitLabelsFollowPinnedDecimals();
    void computeTicks_explicitLabelsFollowTheUnitPrefix_data();
    void computeTicks_explicitLabelsFollowTheUnitPrefix();
    void computeTicks_explicitTicksPickTheirOwnPrefix_data();
    void computeTicks_explicitTicksPickTheirOwnPrefix();
    void computeTicks_unitStaysWithoutVisibleExplicitTicks_data();
    void computeTicks_unitStaysWithoutVisibleExplicitTicks();
    void computeTicks_zeroTickCountHasNoUnitText();
    void computeTicks_explicitLabelStepReachesTheCallback_data();
    void computeTicks_explicitLabelStepReachesTheCallback();
    void computeTicks_formatterTellsExplicitTicksFromPowersOfTen();
    void computeTicks_explicitTicksUseTextLabels();
    void computeTicks_existingFormattersHaveNoUnitText_data();
    void computeTicks_existingFormattersHaveNoUnitText();
    void axis_keepsUnitTextOfLatestTicks();
    void axis_formatsTickLabelsOnGuiThread();
    void axis_paintsTitleOnEverySide_data();
    void axis_paintsTitleOnEverySide();
    void axis_hoverEnabledClearsHover();
};

void TestAxisTickPainter::logTickControls_data()
{
    QTest::addColumn<int>("majorCount");
    QTest::addColumn<int>("minorCount");
    QTest::newRow("no-major") << 0 << 10;
    QTest::newRow("negative-major") << -1 << 10;
    QTest::newRow("no-minor") << 5 << 0;
    QTest::newRow("negative-minor") << 5 << -1;
    QTest::newRow("enabled") << 5 << 10;
}

void TestAxisTickPainter::logTickControls()
{
    QFETCH(const int, majorCount);
    QFETCH(const int, minorCount);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(majorCount);
    ticker.setSubtickCount(minorCount);
    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, true, &ticker);
    QCOMPARE(ticks.majorTicks.size(), majorCount > 0 ? 3 : 0);
    QCOMPARE(ticks.subtickValues.size(), majorCount > 0 && minorCount > 0 ? 16 : 0);
}

void TestAxisTickPainter::initTestCase()
{
    // Qt falls back to the basic render loop for some drivers, e.g. Mesa llvmpipe under Xvfb in Linux CI,
    // where Axis::paint() would run on the GUI thread. Force the threaded loop so the cross-thread case is
    // exercised; it must be set before the first QQuickWindow creates the process-wide render loop.
    if (!qEnvironmentVariableIsSet("QSG_RENDER_LOOP")) {
        qputenv("QSG_RENDER_LOOP", "threaded");
    }
}

void TestAxisTickPainter::computeNiceStep_roundRange()
{
    // [0, 100] / 10 → roughStep=10, residual=1 → step=10
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 100.0, 10);
    QCOMPARE(step, 10.0);
}

void TestAxisTickPainter::computeNiceStep_subUnitRange()
{
    // [0, 1] / 5 → roughStep=0.2, magnitude=0.1, residual=2 → step=0.2
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 1.0, 5);
    QCOMPARE(step, 0.2);
}

void TestAxisTickPainter::computeNiceStep_negativeToPositive()
{
    // [-50, 50] / 10 → roughStep=10 → step=10
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(-50.0, 50.0, 10);
    QCOMPARE(step, 10.0);
}

void TestAxisTickPainter::computeNiceStep_nonRoundRange()
{
    // [0, 73] / 10 → roughStep=7.3, magnitude=1, residual=7.3 → niceResidual=10 → step=10
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 73.0, 10);
    QCOMPARE(step, 10.0);
}

void TestAxisTickPainter::computeNiceStep_zeroRange()
{
    // range <= 0 → returns 1.0 (guard)
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(5.0, 5.0, 10);
    QCOMPARE(step, 1.0);
}

void TestAxisTickPainter::computeNiceStep_zeroTickCount()
{
    // tickCount == 0 → returns 1.0 (guard)
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 100.0, 0);
    QCOMPARE(step, 1.0);
}

void TestAxisTickPainter::computeNiceStep_singleTick()
{
    // [0, 50] / 1 → roughStep=50, magnitude=10, residual=5 → step=50
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 50.0, 1);
    QCOMPARE(step, 50.0);
}

void TestAxisTickPainter::computeNiceStep_veryLargeRange()
{
    // [0, 1e12] / 10 → roughStep=1e11, magnitude=1e11, residual=1 → step=1e11
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 1e12, 10);
    QCOMPARE(step, 1e11);
}

void TestAxisTickPainter::computeNiceStep_verySmallFractionalRange()
{
    // [1.0, 1.001] / 5 → roughStep=0.0002, magnitude=1e-4, residual=2 → step=0.0002
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(1.0, 1.001, 5);
    QCOMPARE(step, 0.0002);
}

void TestAxisTickPainter::computeNiceStep_negativeOnlyRange()
{
    // [-100, -10] → range=90, roughStep=9, magnitude=1, residual=9 → niceResidual=10 → step=10
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(-100.0, -10.0, 10);
    QCOMPARE(step, 10.0);
}

void TestAxisTickPainter::computeNiceStep_residualAtTwoBoundary()
{
    // [0, 20] / 10 → roughStep=2, magnitude=1, residual=2 → niceResidual=2 → step=2
    const auto step = QAccelPlot::AxisTickPainter::computeNiceStep(0.0, 20.0, 10);
    QCOMPARE(step, 2.0);
}

void TestAxisTickPainter::paintTicks_timeLabelsMatchUnclippedReference()
{
    // Static, because MSVC v142 refuses to use a local constexpr inside a lambda without a capture.
    constexpr static auto kImageWidth = 300;
    constexpr static auto kImageHeight = 80;
    constexpr static auto kAxisY = qreal{20.0};
    constexpr static auto kLabelCenterY = qreal{30.0};
    constexpr static auto kFirstTickX = qreal{75.0};
    constexpr static auto kTickSpacing = qreal{150.0};
    constexpr static auto kReferenceLabelWidth = qreal{140.0};
    constexpr static auto kReferenceLabelHeight = qreal{20.0};

    auto font = QFont{};
    font.setPixelSize(12);
    const auto labels = QStringList{QStringLiteral("09:31:00"), QStringLiteral("09:31:00.000")};
    const auto rotations = QList<qreal>{0.0, 30.0};

    for (const auto& label : labels) {
        for (const auto rotation : rotations) {
            auto formatter = FixedTickLabelFormatter{label};
            auto ticker = QAccelPlot::AxisTicker{};
            ticker.setTickCount(1);
            ticker.setSubtickCount(0);
            ticker.setTickLength(0.0);
            ticker.setTickLabelPadding(0.0);
            ticker.setTickLabelRotation(rotation);
            ticker.setTickLabelFont(font);
            ticker.setTickColor(Qt::transparent);
            ticker.setTickLabelColor(Qt::white);
            ticker.setTickLabelFormatter(&formatter);

            auto actual = QImage{kImageWidth, kImageHeight, QImage::Format_ARGB32_Premultiplied};
            actual.fill(Qt::transparent);
            {
                auto painter = QPainter{&actual};
                painter.setPen(Qt::transparent);
                auto params = QAccelPlot::AxisTickPainter::Params{};
                params.orientation = Qt::Horizontal;
                params.side = QAccelPlot::Axis::Bottom;
                params.ticker = &ticker;
                const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 1.0, false, &ticker);
                QAccelPlot::AxisTickPainter::paintTicks(&painter, QRectF{kFirstTickX, 0.0, kTickSpacing, kImageHeight}, 0.0, kAxisY, params, ticks,
                    [](const qreal value, const qreal length) { return value * length; });
            }

            auto expected = QImage{kImageWidth, kImageHeight, QImage::Format_ARGB32_Premultiplied};
            expected.fill(Qt::transparent);
            {
                auto painter = QPainter{&expected};
                painter.setFont(font);
                painter.setPen(Qt::white);
                // A rotated label's bounding box starts below the axis, so its center depends on the label size.
                const auto rotatedCenterY
                    = kAxisY + QAccelPlot::AxisTickPainter::rotatedTickLabelSize(QFontMetricsF{font, &expected}, label, rotation).height() / 2.0;
                const auto drawReferenceLabel = [&painter, &label, rotation, rotatedCenterY](const qreal centerX) {
                    const auto rect = QRectF{-kReferenceLabelWidth / 2.0, -kReferenceLabelHeight / 2.0, kReferenceLabelWidth, kReferenceLabelHeight};
                    if (rotation == 0.0) {
                        // Like the painter, draw unrotated labels without a transform. A translated reference starts
                        // at a negative position, which Qt rounds the other way when it falls halfway between two
                        // 1/64 px steps; fonts with fractional advances (macOS) then place glyphs differently.
                        painter.drawText(rect.translated(centerX, kLabelCenterY), Qt::AlignCenter, label);
                        return;
                    }
                    painter.save();
                    painter.translate(centerX, rotatedCenterY);
                    painter.rotate(rotation);
                    painter.drawText(rect, Qt::AlignCenter, label);
                    painter.restore();
                };
                drawReferenceLabel(kFirstTickX);
                drawReferenceLabel(kFirstTickX + kTickSpacing);
            }

            if (actual != expected) {
                QFAIL(
                    qPrintable(QStringLiteral("Label '%1' at %2 degrees was clipped: %3").arg(label).arg(rotation).arg(describeDifference(actual, expected))));
            }
        }
    }
}

void TestAxisTickPainter::paintTicks_verticalLabelsUseAvailableWidth()
{
    constexpr auto kImageWidth = 120;
    constexpr auto kImageHeight = 80;
    constexpr auto kAxisX = qreal{110.0};
    constexpr auto kOldLabelLeft = 70;

    auto font = QFont{};
    font.setPixelSize(12);
    const auto label = QStringLiteral("09:31:00.000");
    auto formatter = FixedTickLabelFormatter{label};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(1);
    ticker.setSubtickCount(0);
    ticker.setTickLength(0.0);
    ticker.setTickLabelPadding(0.0);
    ticker.setTickLabelFont(font);
    ticker.setTickColor(Qt::transparent);
    ticker.setTickLabelColor(Qt::white);
    ticker.setTickLabelFormatter(&formatter);

    auto actual = QImage{kImageWidth, kImageHeight, QImage::Format_ARGB32_Premultiplied};
    actual.fill(Qt::transparent);
    {
        auto painter = QPainter{&actual};
        painter.setPen(Qt::transparent);
        auto params = QAccelPlot::AxisTickPainter::Params{};
        params.orientation = Qt::Vertical;
        params.side = QAccelPlot::Axis::Left;
        params.ticker = &ticker;
        const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.25, 0.75, false, &ticker);
        QAccelPlot::AxisTickPainter::paintTicks(&painter, actual.rect(), kAxisX, 0.0, params, ticks, [](qreal, qreal) { return qreal{40.0}; });
    }

    auto foundPixelOutsideOldLabelRect = false;
    for (auto y = 0; y < actual.height() && !foundPixelOutsideOldLabelRect; ++y) {
        for (auto x = 0; x < kOldLabelLeft; ++x) {
            if (actual.pixelColor(x, y).alpha() != 0) {
                foundPixelOutsideOldLabelRect = true;
                break;
            }
        }
    }

    QVERIFY2(foundPixelOutsideOldLabelRect, "Vertical tick label did not use the available axis width");
}

void TestAxisTickPainter::axis_rotatedTickLabelsSitBesideTheirTick_data()
{
    QTest::addColumn<QAccelPlot::Axis::Side>("side");
    QTest::addColumn<qreal>("rotation");
    QTest::addColumn<QSize>("size");
    const auto narrow = QSize{40, 200};
    const auto wide = QSize{80, 200};
    const auto horizontal = QSize{200, 80};
    QTest::newRow("left -90") << QAccelPlot::Axis::Left << -90.0 << narrow;
    QTest::newRow("left 90") << QAccelPlot::Axis::Left << 90.0 << narrow;
    QTest::newRow("left -45") << QAccelPlot::Axis::Left << -45.0 << wide;
    QTest::newRow("right -90") << QAccelPlot::Axis::Right << -90.0 << narrow;
    QTest::newRow("right 90") << QAccelPlot::Axis::Right << 90.0 << narrow;
    QTest::newRow("right 45") << QAccelPlot::Axis::Right << 45.0 << wide;
    QTest::newRow("bottom 90") << QAccelPlot::Axis::Bottom << 90.0 << horizontal;
    QTest::newRow("bottom 45") << QAccelPlot::Axis::Bottom << 45.0 << horizontal;
    QTest::newRow("top -90") << QAccelPlot::Axis::Top << -90.0 << horizontal;
    QTest::newRow("top -45") << QAccelPlot::Axis::Top << -45.0 << horizontal;
}

void TestAxisTickPainter::axis_rotatedTickLabelsSitBesideTheirTick()
{
    QFETCH(const QAccelPlot::Axis::Side, side);
    QFETCH(const qreal, rotation);
    QFETCH(const QSize, size);
    // The axis line sits one inward tick length from the inner edge; the label starts past the outward tick and padding.
    constexpr auto kLabelInset = 2.0 * 8.0 + 5.0;

    auto font = QFont{};
    font.setPixelSize(11);
    auto axis = PolishableAxis{nullptr, side};
    axis.setSize(size);
    showOnlyTickLabels(axis, font, rotation);
    // A single major tick, 1.195, at the middle of the axis.
    axis.ticker()->setTickCount(2);
    axis.setViewportMax(1.199);
    axis.setViewportMin(1.191);
    axis.updatePolish();

    const auto image = paintAxis(axis);
    const auto label = QStringLiteral("1.195");
    const auto box = QAccelPlot::AxisTickPainter::rotatedTickLabelSize(QFontMetricsF{font, &image}, label, rotation);
    auto center = QPointF{size.width() / 2.0, size.height() / 2.0};
    switch (side) {
    case QAccelPlot::Axis::Left:
        center.setX(size.width() - kLabelInset - box.width() / 2.0);
        break;
    case QAccelPlot::Axis::Right:
        center.setX(kLabelInset + box.width() / 2.0);
        break;
    case QAccelPlot::Axis::Bottom:
        center.setY(kLabelInset + box.height() / 2.0);
        break;
    case QAccelPlot::Axis::Top:
        center.setY(size.height() - kLabelInset - box.height() / 2.0);
        break;
    }
    const auto expected = referenceLabelInk(size, font, label, rotation, {center});
    const auto innerArea = QRect{QPoint{}, size}.adjusted(1, 1, -1, -1);
    QVERIFY2(innerArea.contains(expected), qPrintable(QStringLiteral("Reference label %1 touches the axis edge").arg(describe(expected))));

    const auto actual = inkBounds(image);
    QVERIFY2(inkMatches(actual, expected), qPrintable(QStringLiteral("Tick label ink %1, expected %2").arg(describe(actual), describe(expected))));
}

void TestAxisTickPainter::axis_rotatedEdgeTickLabelsStayInsideAxis()
{
    constexpr auto kRotation = qreal{-90.0};
    const auto size = QSize{40, 200};
    const auto label = QStringLiteral("1.195");
    auto font = QFont{};
    font.setPixelSize(11);
    auto formatter = FixedTickLabelFormatter{label};
    auto axis = PolishableAxis{nullptr, QAccelPlot::Axis::Left};
    axis.setSize(size);
    showOnlyTickLabels(axis, font, kRotation);
    // Major ticks at both ends of the default 0 to 1 viewport, whose labels overhang the axis ends unless clamped.
    axis.ticker()->setTickCount(1);
    axis.ticker()->setTickLabelFormatter(&formatter);
    axis.updatePolish();

    const auto image = paintAxis(axis);
    const auto box = QAccelPlot::AxisTickPainter::rotatedTickLabelSize(QFontMetricsF{font, &image}, label, kRotation);
    constexpr auto kLabelInset = 2.0 * 8.0 + 5.0;
    const auto centerX = size.width() - kLabelInset - box.width() / 2.0;
    const auto half = QSize{size.width(), size.height() / 2};
    const auto topExpected = referenceLabelInk(half, font, label, kRotation, {centerX, box.height() / 2.0});
    const auto bottomExpected = referenceLabelInk(half, font, label, kRotation, {centerX, half.height() - box.height() / 2.0});

    const auto topActual = inkBounds(image.copy(QRect{QPoint{0, 0}, half}));
    const auto bottomActual = inkBounds(image.copy(QRect{QPoint{0, half.height()}, half}));
    QVERIFY2(inkMatches(topActual, topExpected), qPrintable(QStringLiteral("Top label ink %1, expected %2").arg(describe(topActual), describe(topExpected))));
    QVERIFY2(inkMatches(bottomActual, bottomExpected),
        qPrintable(QStringLiteral("Bottom label ink %1, expected %2").arg(describe(bottomActual), describe(bottomExpected))));
}

void TestAxisTickPainter::axis_boundLabelsAlignInward_data()
{
    QTest::addColumn<QAccelPlot::Axis::Side>("side");
    QTest::addColumn<QSize>("size");
    QTest::newRow("bottom") << QAccelPlot::Axis::Bottom << QSize{200, 80};
    QTest::newRow("top") << QAccelPlot::Axis::Top << QSize{200, 80};
    QTest::newRow("left") << QAccelPlot::Axis::Left << QSize{80, 200};
    QTest::newRow("right") << QAccelPlot::Axis::Right << QSize{80, 200};
}

void TestAxisTickPainter::axis_boundLabelsAlignInward()
{
    QFETCH(const QAccelPlot::Axis::Side, side);
    QFETCH(const QSize, size);
    auto font = QFont{};
    font.setPixelSize(11);
    auto axis = PolishableAxis{nullptr, side};
    axis.setSize(size);
    showOnlyTickLabels(axis, font, 0.0);
    axis.ticker()->setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    axis.updatePolish();

    const auto image = paintAxis(axis);
    const auto lower = QStringLiteral("0.00");
    const auto upper = QStringLiteral("1.00");
    const auto horizontal = axis.orientation() == Qt::Horizontal;
    const auto metrics = QFontMetricsF{font, &image};
    const auto lowerSize = QAccelPlot::AxisTickPainter::tickLabelSize(metrics, lower);
    const auto upperSize = QAccelPlot::AxisTickPainter::tickLabelSize(metrics, upper);
    const auto dataStart = axis.labelOverflow();
    const auto dataEnd = (horizontal ? size.width() : size.height()) - axis.labelOverflow();
    // The lower bound is at the left end of a horizontal axis and at the bottom end of a vertical one.
    const auto center = QPointF{size.width() / 2.0, size.height() / 2.0};
    const auto lowerCenter = horizontal ? QPointF{dataStart + lowerSize.width() / 2.0, center.y()} : QPointF{center.x(), dataEnd - lowerSize.height() / 2.0};
    const auto upperCenter = horizontal ? QPointF{dataEnd - upperSize.width() / 2.0, center.y()} : QPointF{center.x(), dataStart + upperSize.height() / 2.0};
    const auto lowerExpected = referenceLabelInk(size, font, lower, 0.0, lowerCenter);
    const auto upperExpected = referenceLabelInk(size, font, upper, 0.0, upperCenter);

    const auto first = horizontal ? QRect{0, 0, size.width() / 2, size.height()} : QRect{0, 0, size.width(), size.height() / 2};
    const auto second = horizontal ? QRect{size.width() / 2, 0, size.width() / 2, size.height()} : QRect{0, size.height() / 2, size.width(), size.height() / 2};
    const auto lowerActual = inkBoundsIn(image, horizontal ? first : second);
    const auto upperActual = inkBoundsIn(image, horizontal ? second : first);
    QVERIFY2(inkMatchesAlongAxis(lowerActual, lowerExpected, axis.orientation()),
        qPrintable(QStringLiteral("Lower bound label ink %1, expected %2").arg(describe(lowerActual), describe(lowerExpected))));
    QVERIFY2(inkMatchesAlongAxis(upperActual, upperExpected, axis.orientation()),
        qPrintable(QStringLiteral("Upper bound label ink %1, expected %2").arg(describe(upperActual), describe(upperExpected))));
}

void TestAxisTickPainter::axis_overlappingBoundLabelsHideTheUpperOne()
{
    const auto size = QSize{120, 80};
    const auto label = QStringLiteral("123456789.123");
    auto font = QFont{};
    font.setPixelSize(11);
    auto formatter = FixedTickLabelFormatter{label};
    auto axis = PolishableAxis{nullptr, QAccelPlot::Axis::Bottom};
    axis.setSize(size);
    showOnlyTickLabels(axis, font, 0.0);
    axis.ticker()->setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    axis.ticker()->setTickLabelFormatter(&formatter);
    axis.updatePolish();

    const auto image = paintAxis(axis);
    const auto labelSize = QAccelPlot::AxisTickPainter::tickLabelSize(QFontMetricsF{font, &image}, label);
    const auto dataStart = axis.labelOverflow();
    QVERIFY2(2.0 * labelSize.width() > size.width() - 2.0 * dataStart, "The two bound labels must not fit side by side");
    const auto expected = referenceLabelInk(size, font, label, 0.0, {dataStart + labelSize.width() / 2.0, size.height() / 2.0});

    const auto actual = inkBounds(image);
    QVERIFY2(inkMatchesAlongAxis(actual, expected, Qt::Horizontal),
        qPrintable(QStringLiteral("Tick label ink %1, expected only the lower bound label at %2").arg(describe(actual), describe(expected))));
}

void TestAxisTickPainter::axis_rotatedBoundLabelsThatNoLongerOverlapAreBothShown()
{
    const auto size = QSize{160, 120};
    const auto label = QStringLiteral("123456789.123");
    auto font = QFont{};
    font.setPixelSize(11);
    auto formatter = FixedTickLabelFormatter{label};
    auto axis = PolishableAxis{nullptr, QAccelPlot::Axis::Bottom};
    axis.setSize(size);
    axis.ticker()->setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    axis.ticker()->setTickLabelFormatter(&formatter);
    showOnlyTickLabels(axis, font, 0.0);
    axis.updatePolish();
    const auto unrotated = paintAxis(axis);
    showOnlyTickLabels(axis, font, 90.0);
    axis.updatePolish();
    const auto rotated = paintAxis(axis);

    const auto labelWidth = QAccelPlot::AxisTickPainter::tickLabelSize(QFontMetricsF{font, &unrotated}, label).width();
    const auto dataStart = axis.labelOverflow();
    const auto dataEnd = size.width() - dataStart;
    // The upper bound label ends at the upper bound tick, so its ink lies just inside the upper end of the axis.
    const auto upperEnd = QRect{static_cast<int>(dataEnd) - 15, 0, 15, size.height()};
    QVERIFY2(2.0 * labelWidth > dataEnd - dataStart, "Unrotated, the two bound labels must not fit side by side");
    QVERIFY2(dataStart + labelWidth < upperEnd.left(), "The lower bound label must end before the upper end of the axis");
    QVERIFY2(inkBoundsIn(unrotated, upperEnd).isNull(), "Unrotated, the overlapping upper bound label is hidden");
    QVERIFY2(!inkBoundsIn(rotated, upperEnd).isNull(), "Rotated by 90 degrees, the bound labels no longer overlap and the upper one is drawn");
}

void TestAxisTickPainter::axis_roundLabelOverlappingABoundLabelIsHidden()
{
    const auto size = QSize{200, 80};
    auto font = QFont{};
    font.setPixelSize(11);
    auto axis = PolishableAxis{nullptr, QAccelPlot::Axis::Bottom};
    axis.setSize(size);
    showOnlyTickLabels(axis, font, 0.0);
    axis.ticker()->setTickCount(4);
    // Round ticks at 0 and 0.5; the one at 0 sits a few pixels right of the lower bound, under the "-0.06" label.
    axis.setViewportMin(-0.06);
    axis.setViewportMax(1.0);
    axis.ticker()->setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    axis.updatePolish();
    const auto boundsOnly = paintAxis(axis);
    axis.ticker()->setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);
    axis.updatePolish();

    const auto labels = paintAxis(axis);
    axis.ticker()->setTickColor(Qt::white);
    axis.ticker()->setTickLabelColor(Qt::transparent);
    const auto marks = paintAxis(axis);

    const auto lowerThird = QRect{0, 0, size.width() / 3, size.height()};
    QVERIFY2(labels.copy(lowerThird) == boundsOnly.copy(lowerThird), "Only the lower bound label is drawn near the lower bound");
    const auto middle = QRect{size.width() / 3, 0, size.width() / 3, size.height()};
    QVERIFY2(!inkBoundsIn(labels, middle).isNull(), "The round label at 0.5 is drawn");
    const auto dataStart = axis.labelOverflow();
    const auto zeroX = dataStart + (size.width() - 2.0 * dataStart) * 0.06 / 1.06;
    const auto markArea = QRect{static_cast<int>(zeroX) - 2, 0, 5, size.height()};
    QVERIFY2(!inkBoundsIn(marks, markArea).isNull(), qPrintable(QStringLiteral("No tick mark at 0 near x = %1").arg(zeroX)));
}

void TestAxisTickPainter::computeTicks_linearTicksAndLabels()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(5);
    ticker.setSubtickCount(1);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 1.0, false, &ticker);

    // [0, 1] / 5 -> step=0.2 -> ticks at 0, 0.2, ..., 1.0 with one subtick between each pair.
    QCOMPARE(ticks.majorTicks.size(), 6);
    QCOMPARE(ticks.subtickValues.size(), 5);
    QCOMPARE(ticks.majorTicks.first().value, 0.0);
    QVERIFY(qFuzzyCompare(ticks.majorTicks.last().value, 1.0));
    QVERIFY(qFuzzyCompare(ticks.subtickValues.first(), 0.1));
    for (const auto& tick : ticks.majorTicks) {
        QCOMPARE(tick.label, ticker.tickLabelFormatter()->format(tick.value, 0.2));
    }
}

void TestAxisTickPainter::computeTicks_passesTickStepToFormatter()
{
    auto engine = QJSEngine{};
    auto formatter = FixedTickLabelFormatter{QString{}};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value, tickStep) { return 'step=' + tickStep; })")));
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(10);
    ticker.setTickLabelFormatter(&formatter);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 100.0, false, &ticker);

    QVERIFY(!ticks.majorTicks.isEmpty());
    for (const auto& tick : ticks.majorTicks) {
        QCOMPARE(tick.label, QStringLiteral("step=10"));
    }
}

void TestAxisTickPainter::computeTicks_linearLabelsShareDecimals_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<int>("tickCount");
    QTest::addColumn<QStringList>("expected");

    QTest::newRow("step-0.5") << 0.0 << 2.0 << 4 << QStringList{"0.0", "0.5", "1.0", "1.5", "2.0"};
    QTest::newRow("step-0.5-offset") << 0.1 << 2.0 << 4 << QStringList{"0.5", "1.0", "1.5", "2.0"};
    QTest::newRow("step-0.5-negative") << -1.0 << 1.0 << 4 << QStringList{"-1.0", "-0.5", "0.0", "0.5", "1.0"};
    QTest::newRow("step-0.2") << 0.0 << 1.0 << 5 << QStringList{"0.0", "0.2", "0.4", "0.6", "0.8", "1.0"};
    QTest::newRow("step-0.05") << 0.0 << 0.2 << 4 << QStringList{"0.00", "0.05", "0.10", "0.15", "0.20"};
    QTest::newRow("step-1") << 0.0 << 5.0 << 5 << QStringList{"0", "1", "2", "3", "4", "5"};
    QTest::newRow("step-2") << 0.0 << 10.0 << 5 << QStringList{"0", "2", "4", "6", "8", "10"};
}

void TestAxisTickPainter::computeTicks_linearLabelsShareDecimals()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const int, tickCount);
    QFETCH(const QStringList, expected);

    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(tickCount);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, false, &ticker);

    auto labels = QStringList{};
    for (const auto& tick : ticks.majorTicks) {
        labels.append(tick.label);
    }
    QCOMPARE(labels, expected);
}

void TestAxisTickPainter::computeTicks_zoomedCategoryAxisKeepsWholeSteps_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<int>("tickCount");
    QTest::addColumn<qreal>("expectedStep");
    QTest::addColumn<QStringList>("expected");

    const auto all = QStringList{"Pump DE", "Pump NDE", "Motor DE", "Motor NDE", "Gearbox"};
    QTest::newRow("step-1") << 0.0 << 4.0 << 4 << 1.0 << all;
    QTest::newRow("step-2") << 0.0 << 4.0 << 2 << 2.0 << QStringList{"Pump DE", "Motor DE", "Gearbox"};
    QTest::newRow("zoomed-from-0.5") << 0.0 << 2.0 << 4 << 1.0 << QStringList{"Pump DE", "Pump NDE", "Motor DE"};
    QTest::newRow("zoomed-from-0.2") << 0.0 << 1.0 << 5 << 1.0 << QStringList{"Pump DE", "Pump NDE"};
    QTest::newRow("zoomed-from-0.2-offset") << 2.9 << 4.1 << 6 << 1.0 << QStringList{"Motor NDE", "Gearbox"};
    QTest::newRow("zoomed-between-categories") << 1.05 << 1.95 << 9 << 1.0 << QStringList{};
}

void TestAxisTickPainter::computeTicks_zoomedCategoryAxisKeepsWholeSteps()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const int, tickCount);
    QFETCH(const qreal, expectedStep);
    QFETCH(const QStringList, expected);

    auto formatter = QAccelPlot::TextTickLabelFormatter{};
    formatter.setLabels({"Pump DE", "Pump NDE", "Motor DE", "Motor NDE", "Gearbox"});
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(tickCount);
    ticker.setSubtickCount(0);
    ticker.setTickLabelFormatter(&formatter);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(viewportMin, viewportMax, false, &ticker);
    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, false, &ticker);

    QCOMPARE(values.step, expectedStep);
    auto labels = QStringList{};
    for (const auto& tick : ticks.majorTicks) {
        labels.append(tick.label);
    }
    QCOMPARE(labels, expected);
}

void TestAxisTickPainter::computeTickValues_formatterMinimumStepRaisesStep()
{
    auto formatter = MinimumStepTickLabelFormatter{0.5};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(5);
    ticker.setSubtickCount(1);
    ticker.setTickLabelFormatter(&formatter);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(0.0, 1.0, false, &ticker);

    // [0, 1] / 5 gives a nice step of 0.2; the formatter's minimum raises it to 0.5.
    QCOMPARE(values.step, 0.5);
    QCOMPARE(values.majorValues, (QList<qreal>{0.0, 0.5, 1.0}));
    QCOMPARE(values.subtickValues, (QList<qreal>{0.25, 0.75}));
}

void TestAxisTickPainter::computeTicks_dateTimeTicksFollowTheClock_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<QStringList>("expected");

    const auto day = QStringList{"00:00", "06:00", "12:00", "18:00", "00:00"};
    const auto midnight = onFirstOfJune(0);
    const auto nextMidnight = static_cast<qreal>(QDateTime{QDate{2026, 6, 2}, QTime{0, 0}}.toMSecsSinceEpoch());
    QTest::newRow("day") << midnight << nextMidnight << false << day;
    QTest::newRow("day-reversed") << nextMidnight << midnight << false << day;
    QTest::newRow("day-log-scale") << midnight << nextMidnight << true << day;
    QTest::newRow("no-finer-than-the-format") << onFirstOfJune(9) << onFirstOfJune(9, 2) << false << QStringList{"09:00", "09:01", "09:02"};
}

void TestAxisTickPainter::computeTicks_dateTimeTicksFollowTheClock()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const bool, logScale);
    QFETCH(const QStringList, expected);
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    formatter.setDateTimeFormat(QStringLiteral("HH:mm"));
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, logScale, &ticker);

    QCOMPARE(tickLabels(ticks), expected);
    for (const auto& tick : ticks.majorTicks) {
        const auto time = QDateTime::fromMSecsSinceEpoch(static_cast<qint64>(tick.value)).time();
        QCOMPARE(time.second(), 0);
        QCOMPARE(time.msec(), 0);
    }
}

void TestAxisTickPainter::computeTicks_dateTimeTicksAndBounds()
{
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    formatter.setDateTimeFormat(QStringLiteral("HH:mm:ss"));
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);
    ticker.setTickLabelFormatter(&formatter);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(onFirstOfJune(9, 0), onFirstOfJune(10, 1, 40), false, &ticker);

    QCOMPARE(tickLabels(ticks), (QStringList{"09:00:00", "09:15:00", "09:30:00", "09:45:00", "10:00:00", "10:01:40"}));
    QCOMPARE(boundFlags(ticks), (QList<bool>{true, false, false, false, false, true}));
}

void TestAxisTickPainter::computeTicks_dateTimeCallbackReceivesTheCalendarStep()
{
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    formatter.setTickLabel(engine.evaluate(QStringLiteral("(function(value, tickStep) { return tickStep / 1000 + ' s'; })")));
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    const auto oneSecond = QAccelPlot::AxisTickPainter::computeTicks(onFirstOfJune(9), onFirstOfJune(9) + 1000.0, false, &ticker);
    const auto hours = QAccelPlot::AxisTickPainter::computeTicks(onFirstOfJune(0), onFirstOfJune(12), false, &ticker);

    QCOMPARE(tickLabels(oneSecond).first(), QStringLiteral("0.2 s"));
    QCOMPARE(tickLabels(hours).first(), QStringLiteral("10800 s"));
}

void TestAxisTickPainter::computeTickValues_formatterChoosesTheValues()
{
    auto formatter = FixedValuesTickLabelFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setSubtickCount(2);
    ticker.setTickLabelFormatter(&formatter);

    // A reversed viewport reaches the formatter in ascending order.
    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(10.0, 0.0, false, &ticker);

    QCOMPARE(values.majorValues, (QList<qreal>{3.0, 7.0}));
    QCOMPARE(values.subtickValues, (QList<qreal>{5.0}));
    QCOMPARE(values.step, 4.0);
    QCOMPARE(formatter.requests.size(), 1);
    const auto& request = formatter.requests.first();
    QCOMPARE(request.viewportMin, 0.0);
    QCOMPARE(request.viewportMax, 10.0);
    QCOMPARE(request.tickCount, 4);
    QCOMPARE(request.subtickCount, 2);
}

void TestAxisTickPainter::computeTickValues_logScaleIgnoresTheFormatterValues()
{
    auto formatter = FixedValuesTickLabelFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(1.0, 100.0, true, &ticker);

    QCOMPARE(values.majorValues, (QList<qreal>{1.0, 10.0, 100.0}));
    QVERIFY(formatter.requests.isEmpty());
}

void TestAxisTickPainter::computeTickValues_beyondTheCalendarUsesRoundValues()
{
    auto formatter = QAccelPlot::DateTimeTickLabelFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(0.0, 1e20, false, &ticker);

    QCOMPARE(values.step, 2e19);
    QCOMPARE(values.majorValues.size(), 6);
}

void TestAxisTickPainter::computeTickValues_logScaleIgnoresMinimumStep()
{
    auto formatter = MinimumStepTickLabelFormatter{1000.0};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(1.0, 100.0, true, &ticker);

    QCOMPARE(values.majorValues, (QList<qreal>{1.0, 10.0, 100.0}));
}

void TestAxisTickPainter::computeTickValues_hugeCountsStayBounded_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<int>("tickCount");
    QTest::addColumn<int>("subtickCount");

    constexpr auto maxInt = std::numeric_limits<int>::max();
    QTest::newRow("huge-tick-count") << 0.0 << 1.0 << false << 1000000 << 0;
    QTest::newRow("huge-subtick-count") << 0.0 << 1.0 << false << 5 << 1000000;
    QTest::newRow("max-int-counts") << 0.0 << 1.0 << false << maxInt << maxInt;
    QTest::newRow("log-wide-range") << 1e-300 << 1e300 << true << maxInt << maxInt;
}

void TestAxisTickPainter::computeTickValues_hugeCountsStayBounded()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const bool, logScale);
    QFETCH(const int, tickCount);
    QFETCH(const int, subtickCount);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(tickCount);
    ticker.setSubtickCount(subtickCount);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(viewportMin, viewportMax, logScale, &ticker);

    // A log axis has one major tick per decade, about 600 across this range, and eight subticks per decade.
    constexpr auto maxMajorCount = 1000;
    constexpr auto maxSubtickCount = (QAccelPlot::AxisTickPainter::kMaximumTickCount + 1) * QAccelPlot::AxisTickPainter::kMaximumSubtickCount;
    QVERIFY2(values.majorValues.size() <= maxMajorCount, qPrintable(QString::number(values.majorValues.size())));
    QVERIFY2(values.subtickValues.size() <= maxSubtickCount, qPrintable(QString::number(values.subtickValues.size())));
}

void TestAxisTickPainter::computeTicks_logScaleLabelsUsePowersOfTen()
{
    auto ticker = QAccelPlot::AxisTicker{};

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.01, 100.0, true, &ticker);

    auto labels = QStringList{};
    for (const auto& tick : ticks.majorTicks) {
        labels.append(tick.label);
    }
    const auto expected = QStringList{
        QStringLiteral("10\u207B\u00B2"), QStringLiteral("10\u207B\u00B9"), QStringLiteral("10\u2070"), QStringLiteral("10\u00B9"), QStringLiteral("10\u00B2")};
    QCOMPARE(labels, expected);
}

void TestAxisTickPainter::computeTicks_logScaleInsideOneDecadeLabelsRoundValues_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("tens") << 20.0 << 80.0 << QList<qreal>{20.0, 40.0, 60.0, 80.0} << QStringList{"20", "40", "60", "80"};
    QTest::newRow("units") << 1.5 << 9.0 << QList<qreal>{2.0, 4.0, 6.0, 8.0} << QStringList{"2", "4", "6", "8"};
}

void TestAxisTickPainter::computeTicks_logScaleInsideOneDecadeLabelsRoundValues()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, true, &ticker);

    QCOMPARE(tickValues(ticks), values);
    QCOMPARE(tickLabels(ticks), labels);
    QVERIFY(!ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_logScaleTicksAndSubticks()
{
    auto ticker = QAccelPlot::AxisTicker{};

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, true, &ticker);

    // Decades 1, 10 and 100 are major ticks; multiples 2..9 of 1 and 10 are subticks.
    QCOMPARE(ticks.majorTicks.size(), 3);
    QCOMPARE(ticks.majorTicks.at(0).value, 1.0);
    QCOMPARE(ticks.majorTicks.at(1).value, 10.0);
    QCOMPARE(ticks.majorTicks.at(2).value, 100.0);
    QCOMPARE(ticks.subtickValues.size(), 16);
}

void TestAxisTickPainter::computeTicks_logScaleMajorTicksReceiveNonZeroStep()
{
    auto formatter = RecordingTickLabelFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    QAccelPlot::AxisTickPainter::computeTicks(0.001, 100.0, true, &ticker);

    QVERIFY(!formatter.calls.isEmpty());
    for (const auto& call : formatter.calls) {
        QVERIFY2(call.second > 0.0, qPrintable(QStringLiteral("major tick %1 was formatted with tickStep %2").arg(call.first).arg(call.second)));
    }
}

void TestAxisTickPainter::computeTicks_nullTickerIsEmpty()
{
    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 1.0, false, nullptr);

    QVERIFY(ticks.majorTicks.isEmpty());
    QVERIFY(ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_degenerateViewportIsEmpty_data()
{
    QTest::addColumn<QAccelPlot::TickPlacement>("placement");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    const auto infinity = std::numeric_limits<qreal>::infinity();
    const auto nan = std::numeric_limits<qreal>::quiet_NaN();
    const auto placements = QList<std::pair<QAccelPlot::TickPlacement, const char*>>{{QAccelPlot::TickPlacement::RoundValues, "round"},
        {QAccelPlot::TickPlacement::Bounds, "bounds"}, {QAccelPlot::TickPlacement::RoundValuesAndBounds, "round-and-bounds"}};
    for (const auto& [placement, name] : placements) {
        const auto row = [name = name](const char* viewport) { return QByteArray{name} + "-" + viewport; };
        QTest::newRow(row("linear-collapsed").constData()) << placement << false << 10.0 << 10.0;
        QTest::newRow(row("linear-infinite").constData()) << placement << false << 0.0 << infinity;
        QTest::newRow(row("linear-nan").constData()) << placement << false << nan << 1.0;
        QTest::newRow(row("log-collapsed").constData()) << placement << true << 10.0 << 10.0;
        QTest::newRow(row("log-infinite").constData()) << placement << true << 1.0 << infinity;
        QTest::newRow(row("log-nan").constData()) << placement << true << 1.0 << nan;
    }
}

void TestAxisTickPainter::computeTicks_degenerateViewportIsEmpty()
{
    QFETCH(const bool, logScale);
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QAccelPlot::TickPlacement, placement);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(placement);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, logScale, &ticker);

    QVERIFY(ticks.majorTicks.isEmpty());
    QVERIFY(ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_formatterSeesLinearTickSet()
{
    auto formatter = TickSetRecordingFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setTickLabelFormatter(&formatter);

    QAccelPlot::AxisTickPainter::computeTicks(-1.0, 7.0, false, &ticker);

    QCOMPARE(formatter.tickSets.size(), 1);
    const auto& tickSet = formatter.tickSets.first();
    QCOMPARE(tickSet.values, (QList<qreal>{0.0, 2.0, 4.0, 6.0}));
    QCOMPARE(tickSet.viewportMin, -1.0);
    QCOMPARE(tickSet.viewportMax, 7.0);
    QCOMPARE(tickSet.step, 2.0);
    QCOMPARE(tickSet.logScale, false);
}

void TestAxisTickPainter::computeTicks_formatterSeesLogTickSet()
{
    auto formatter = TickSetRecordingFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);

    QAccelPlot::AxisTickPainter::computeTicks(500.0, 0.5, true, &ticker);

    QCOMPARE(formatter.tickSets.size(), 1);
    const auto& tickSet = formatter.tickSets.first();
    QCOMPARE(tickSet.values, (QList<qreal>{1.0, 10.0, 100.0}));
    QCOMPARE(tickSet.viewportMin, 0.5);
    QCOMPARE(tickSet.viewportMax, 500.0);
    QCOMPARE(tickSet.step, 0.0);
    QCOMPARE(tickSet.logScale, true);
}

void TestAxisTickPainter::computeTicks_carriesFormatterLabelsAndUnitText()
{
    auto formatter = TickSetRecordingFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setTickLabelFormatter(&formatter);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(-1.0, 7.0, false, &ticker);

    auto labels = QStringList{};
    for (const auto& tick : ticks.majorTicks) {
        labels.append(tick.label);
    }
    QCOMPARE(labels, (QStringList{QStringLiteral("t0"), QStringLiteral("t1"), QStringLiteral("t2"), QStringLiteral("t3")}));
    QCOMPARE(ticks.majorTicks.at(1).value, 2.0);
    QCOMPARE(ticks.unitText, QStringLiteral("u"));
}

void TestAxisTickPainter::computeTicks_boundsLabelTheViewportBounds_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("span below one") << -0.137 << 0.663 << QStringList{QStringLiteral("-0.137"), QStringLiteral("0.663")};
    QTest::newRow("reversed") << 0.663 << -0.137 << QStringList{QStringLiteral("-0.137"), QStringLiteral("0.663")};
    QTest::newRow("span of hundreds") << 12.3456 << 480.0 << QStringList{QStringLiteral("12"), QStringLiteral("480")};
    QTest::newRow("close bounds") << 1000.001 << 1000.002 << QStringList{QStringLiteral("1000.00100"), QStringLiteral("1000.00200")};
}

void TestAxisTickPainter::computeTicks_boundsLabelTheViewportBounds()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setSubtickCount(4);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, false, &ticker);

    QCOMPARE(ticks.majorTicks.size(), 2);
    QCOMPARE(ticks.majorTicks.at(0).value, std::min(viewportMin, viewportMax));
    QCOMPARE(ticks.majorTicks.at(1).value, std::max(viewportMin, viewportMax));
    QCOMPARE((QStringList{ticks.majorTicks.at(0).label, ticks.majorTicks.at(1).label}), labels);
    QVERIFY(ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_boundsAreMarkedInTheTickSet()
{
    auto formatter = TickSetRecordingFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    ticker.setTickLabelFormatter(&formatter);

    QAccelPlot::AxisTickPainter::computeTicks(-2.0, 7.5, false, &ticker);

    QCOMPARE(formatter.tickSets.size(), 1);
    const auto& tickSet = formatter.tickSets.first();
    QCOMPARE(tickSet.values, (QList<qreal>{-2.0, 7.5}));
    QCOMPARE(tickSet.bounds, (QList<bool>{true, true}));
}

void TestAxisTickPainter::computeTicks_boundLabelsFollowPinnedDecimals()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    ticker.tickLabelFormatter()->setDecimals(1);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(-0.137, 0.663, false, &ticker);

    QCOMPARE(ticks.majorTicks.size(), 2);
    QCOMPARE((QStringList{ticks.majorTicks.at(0).label, ticks.majorTicks.at(1).label}), (QStringList{QStringLiteral("-0.1"), QStringLiteral("0.7")}));
}

void TestAxisTickPainter::computeTicks_logBoundsLabelThreeDigitsOfTheirOwnValue_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("several decades") << 0.013249 << 4573.2 << QStringList{QStringLiteral("0.0132"), QStringLiteral("4573")};
    QTest::newRow("reversed") << 4573.2 << 0.013249 << QStringList{QStringLiteral("0.0132"), QStringLiteral("4573")};
    QTest::newRow("no decade inside") << 20.0 << 80.0 << QStringList{QStringLiteral("20.0"), QStringLiteral("80.0")};
    QTest::newRow("tiny lower bound") << 1.234e-6 << 1.0 << QStringList{QStringLiteral("0.00000123"), QStringLiteral("1.00")};
}

void TestAxisTickPainter::computeTicks_logBoundsLabelThreeDigitsOfTheirOwnValue()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setSubtickCount(4);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, true, &ticker);

    QCOMPARE(ticks.majorTicks.size(), 2);
    QCOMPARE(ticks.majorTicks.at(0).value, std::min(viewportMin, viewportMax));
    QCOMPARE(ticks.majorTicks.at(1).value, std::max(viewportMin, viewportMax));
    QCOMPARE((QStringList{ticks.majorTicks.at(0).label, ticks.majorTicks.at(1).label}), labels);
    QVERIFY(ticks.majorTicks.at(0).bound);
    QVERIFY(ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_logBoundLabelsFollowPinnedDecimals()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    ticker.tickLabelFormatter()->setDecimals(1);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.013249, 4573.2, true, &ticker);

    QCOMPARE(ticks.majorTicks.size(), 2);
    QCOMPARE((QStringList{ticks.majorTicks.at(0).label, ticks.majorTicks.at(1).label}), (QStringList{QStringLiteral("0.0"), QStringLiteral("4573.2")}));
}

void TestAxisTickPainter::computeTicks_roundValuesAndBoundsAddTheBoundsToTheRoundTicks()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setSubtickCount(1);
    const auto round = QAccelPlot::AxisTickPainter::computeTicks(-0.137, 0.663, false, &ticker);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(-0.137, 0.663, false, &ticker);

    QCOMPARE(tickValues(round).size(), 4);
    QCOMPARE(tickValues(ticks), QList<qreal>{-0.137} + tickValues(round) + QList<qreal>{0.663});
    QCOMPARE(tickLabels(ticks), (QStringList{"-0.137", "0.000", "0.200", "0.400", "0.600", "0.663"}));
    QCOMPARE(boundFlags(ticks), (QList<bool>{true, false, false, false, false, true}));
    QCOMPARE(ticks.subtickValues, round.subtickValues);
    QVERIFY(!ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_roundTickAtABoundMergesIntoTheBound()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.0, 1.0, false, &ticker);

    QCOMPARE(tickValues(ticks), (QList<qreal>{0.0, 0.5, 1.0}));
    QCOMPARE(tickLabels(ticks), (QStringList{"0.00", "0.50", "1.00"}));
    QCOMPARE(boundFlags(ticks), (QList<bool>{true, false, true}));
}

void TestAxisTickPainter::computeTicks_roundValuesAndBoundsFollowPinnedDecimals()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);
    ticker.tickLabelFormatter()->setDecimals(2);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(-0.137, 0.663, false, &ticker);

    QCOMPARE(tickLabels(ticks), (QStringList{"-0.14", "0.00", "0.20", "0.40", "0.60", "0.66"}));
}

void TestAxisTickPainter::computeTicks_logRoundValuesAndBoundsKeepDecadesAsPowersOfTen()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(0.013249, 4573.2, true, &ticker);

    QCOMPARE(tickValues(ticks), (QList<qreal>{0.013249, 0.1, 1.0, 10.0, 100.0, 1000.0, 4573.2}));
    const auto expected = QStringList{QStringLiteral("0.0132"), QStringLiteral("10\u207B\u00B9"), QStringLiteral("10\u2070"), QStringLiteral("10\u00B9"),
        QStringLiteral("10\u00B2"), QStringLiteral("10\u00B3"), QStringLiteral("4573")};
    QCOMPARE(tickLabels(ticks), expected);
    QCOMPARE(boundFlags(ticks), (QList<bool>{true, false, false, false, false, false, true}));
}

void TestAxisTickPainter::computeTickValues_applyTickPlacement()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setSubtickCount(1);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);

    const auto bounds = QAccelPlot::AxisTickPainter::computeTickValues(-0.5, 6.5, false, &ticker);

    QCOMPARE(bounds.majorValues, (QList<qreal>{-0.5, 6.5}));
    QCOMPARE(bounds.subtickValues, (QList<qreal>{0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0}));

    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);

    const auto roundAndBounds = QAccelPlot::AxisTickPainter::computeTickValues(-0.5, 6.5, false, &ticker);

    QCOMPARE(roundAndBounds.majorValues, (QList<qreal>{-0.5, 0.0, 2.0, 4.0, 6.0, 6.5}));
    QCOMPARE(roundAndBounds.subtickValues, (QList<qreal>{1.0, 3.0, 5.0}));
}

void TestAxisTickPainter::computeTicks_boundsDrawNoSubtickMarks()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);

    const auto linear = QAccelPlot::AxisTickPainter::computeTicks(-0.5, 6.5, false, &ticker);
    const auto log = QAccelPlot::AxisTickPainter::computeTicks(1.5, 25.0, true, &ticker);

    QCOMPARE(tickValues(linear), (QList<qreal>{-0.5, 6.5}));
    QCOMPARE(linear.subtickValues, QList<qreal>{});
    QCOMPARE(tickValues(log), (QList<qreal>{1.5, 25.0}));
    QCOMPARE(log.subtickValues, QList<qreal>{});
}

void TestAxisTickPainter::computeTickValues_explicitValuesReplaceCalculatedOnes_data()
{
    using QAccelPlot::TickPlacement;
    QTest::addColumn<TickPlacement>("placement");
    QTest::addColumn<ExplicitValues>("explicitTicks");
    QTest::addColumn<ExplicitValues>("explicitSubticks");
    QTest::addColumn<QList<qreal>>("majorValues");
    QTest::addColumn<QList<qreal>>("subtickValues");
    const auto unset = ExplicitValues{};
    const auto none = QList<qreal>{};
    // Calculated for this viewport: ticks at 0, 2, 4, 6 and subticks at 1, 3, 5.
    const auto roundTicks = QList<qreal>{0.0, 2.0, 4.0, 6.0};
    const auto roundSubticks = QList<qreal>{1.0, 3.0, 5.0};
    const auto allRound = QList<qreal>{0.0, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0};

    QTest::newRow("ticks") << TickPlacement::RoundValues << ExplicitValues{{1.5, 2.5}} << unset << QList<qreal>{1.5, 2.5} << allRound;
    QTest::newRow("ticks at calculated positions") << TickPlacement::RoundValues << ExplicitValues{{2.0, 3.0}} << unset << QList<qreal>{2.0, 3.0}
                                                   << QList<qreal>{0.0, 1.0, 4.0, 5.0, 6.0};
    QTest::newRow("no ticks") << TickPlacement::RoundValues << ExplicitValues{none} << unset << none << allRound;
    QTest::newRow("subticks") << TickPlacement::RoundValues << unset << ExplicitValues{{1.5}} << roundTicks << QList<qreal>{1.5};
    QTest::newRow("no subticks") << TickPlacement::RoundValues << unset << ExplicitValues{none} << roundTicks << none;
    QTest::newRow("both") << TickPlacement::RoundValues << ExplicitValues{{1.5}} << ExplicitValues{{2.5}} << QList<qreal>{1.5} << QList<qreal>{2.5};
    QTest::newRow("neither") << TickPlacement::RoundValues << unset << unset << roundTicks << roundSubticks;

    QTest::newRow("bounds, ticks") << TickPlacement::Bounds << ExplicitValues{{1.5}} << unset << QList<qreal>{-0.5, 1.5, 6.5} << allRound;
    QTest::newRow("bounds, no ticks") << TickPlacement::Bounds << ExplicitValues{none} << unset << QList<qreal>{-0.5, 6.5} << allRound;
    QTest::newRow("bounds, subticks") << TickPlacement::Bounds << unset << ExplicitValues{{1.5}} << QList<qreal>{-0.5, 6.5} << QList<qreal>{1.5};
    QTest::newRow("round and bounds, ticks") << TickPlacement::RoundValuesAndBounds << ExplicitValues{{1.5}} << unset << QList<qreal>{-0.5, 1.5, 6.5}
                                             << allRound;
    QTest::newRow("round and bounds, subticks") << TickPlacement::RoundValuesAndBounds << unset << ExplicitValues{{1.5}}
                                                << QList<qreal>{-0.5} + roundTicks + QList<qreal>{6.5} << QList<qreal>{1.5};
    QTest::newRow("ticks merge into the bounds") << TickPlacement::Bounds << ExplicitValues{{-0.5, 1.5, 6.5}} << unset << QList<qreal>{-0.5, 1.5, 6.5}
                                                 << allRound;
}

void TestAxisTickPainter::computeTickValues_explicitValuesReplaceCalculatedOnes()
{
    QFETCH(const QAccelPlot::TickPlacement, placement);
    QFETCH(const ExplicitValues, explicitTicks);
    QFETCH(const ExplicitValues, explicitSubticks);
    QFETCH(const QList<qreal>, majorValues);
    QFETCH(const QList<qreal>, subtickValues);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(4);
    ticker.setSubtickCount(1);
    ticker.setTickPlacement(placement);
    setExplicitValues(ticker, explicitTicks, explicitSubticks);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(-0.5, 6.5, false, &ticker);
    const auto reversed = QAccelPlot::AxisTickPainter::computeTickValues(6.5, -0.5, false, &ticker);

    QCOMPARE(values.majorValues, majorValues);
    QCOMPARE(values.subtickValues, subtickValues);
    QCOMPARE(reversed.majorValues, majorValues);
    QCOMPARE(reversed.subtickValues, subtickValues);
}

void TestAxisTickPainter::computeTickValues_invalidExplicitValuesAreSkipped_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<QList<qreal>>("given");
    QTest::addColumn<QList<qreal>>("drawn");
    const auto infinity = std::numeric_limits<qreal>::infinity();
    const auto nan = std::numeric_limits<qreal>::quiet_NaN();
    QTest::newRow("not finite") << false << QList<qreal>{nan, 2.0, infinity, -infinity, nan} << QList<qreal>{2.0};
    QTest::newRow("outside the viewport") << false << QList<qreal>{0.9, 2.0, 100.1, -50.0} << QList<qreal>{2.0};
    QTest::newRow("at the bounds") << false << QList<qreal>{1.0, 100.0} << QList<qreal>{1.0, 100.0};
    QTest::newRow("order and duplicates") << false << QList<qreal>{30.0, 2.0, 30.0, 0.1 + 0.2 + 2.0, 2.3, 2.0} << QList<qreal>{2.0, 2.3, 30.0};
    QTest::newRow("log scale") << true << QList<qreal>{20.0, nan, 0.0, -10.0, infinity, 3.0, 20.0, 0.5, 200.0} << QList<qreal>{3.0, 20.0};
}

void TestAxisTickPainter::computeTickValues_invalidExplicitValuesAreSkipped()
{
    QFETCH(const bool, logScale);
    QFETCH(const QList<qreal>, given);
    QFETCH(const QList<qreal>, drawn);
    auto ticker = QAccelPlot::AxisTicker{};
    setExplicitValues(ticker, given, given);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(1.0, 100.0, logScale, &ticker);

    QCOMPARE(values.majorValues, drawn);
    QCOMPARE(values.subtickValues, drawn);
}

void TestAxisTickPainter::computeTickValues_explicitValuesKeepABoundLostToRounding()
{
    // One step of double precision past each bound, as a binding that calculates a bound may be. A step is 0.0002 ms here.
    const auto viewportMin = 1.7e12 + 0.3;
    const auto viewportMax = 1.7e12 + 7.7;
    const auto infinity = std::numeric_limits<qreal>::infinity();
    const auto justBelow = std::nextafter(viewportMin, -infinity);
    const auto justAbove = std::nextafter(viewportMax, infinity);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickValues({justBelow, justAbove});

    for (const auto logScale : {false, true}) {
        ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValues);
        QCOMPARE(QAccelPlot::AxisTickPainter::computeTickValues(viewportMin, viewportMax, logScale, &ticker).majorValues.size(), 2);

        ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
        const auto merged = QAccelPlot::AxisTickPainter::computeTickValues(viewportMin, viewportMax, logScale, &ticker);
        QCOMPARE(merged.majorValues.size(), 2);
        QCOMPARE(merged.majorValues.first(), viewportMin);
        QCOMPARE(merged.majorValues.last(), viewportMax);
    }
}

void TestAxisTickPainter::computeTickValues_explicitValuesIgnoreTheCounts_data()
{
    using QAccelPlot::TickPlacement;
    QTest::addColumn<TickPlacement>("placement");
    QTest::addColumn<int>("tickCount");
    QTest::addColumn<int>("subtickCount");
    QTest::addColumn<ExplicitValues>("explicitTicks");
    QTest::addColumn<ExplicitValues>("explicitSubticks");
    QTest::addColumn<QList<qreal>>("majorValues");
    QTest::addColumn<QList<qreal>>("subtickValues");
    const auto unset = ExplicitValues{};
    const auto one = QList<qreal>{1.5};
    const auto none = QList<qreal>{};
    QTest::newRow("no counts") << TickPlacement::RoundValues << 0 << 0 << ExplicitValues{one} << ExplicitValues{one} << one << one;
    QTest::newRow("negative counts") << TickPlacement::RoundValues << -1 << -1 << ExplicitValues{one} << ExplicitValues{one} << one << one;
    QTest::newRow("no tick count, subticks") << TickPlacement::RoundValues << 0 << 1 << unset << ExplicitValues{one} << none << one;
    QTest::newRow("no tick count, bounds, subticks") << TickPlacement::Bounds << 0 << 1 << unset << ExplicitValues{one} << none << one;
    QTest::newRow("no tick count, bounds, ticks") << TickPlacement::Bounds << 0 << 1 << ExplicitValues{one} << unset << QList<qreal>{-0.5, 1.5, 6.5} << none;
    QTest::newRow("no subtick count, ticks") << TickPlacement::RoundValues << 4 << 0 << ExplicitValues{one} << unset << one << none;
    QTest::newRow("fewer counted than given") << TickPlacement::RoundValues << 1 << 1 << ExplicitValues{{1.0, 2.0, 3.0}} << ExplicitValues{{1.5, 2.5, 3.5}}
                                              << QList<qreal>{1.0, 2.0, 3.0} << QList<qreal>{1.5, 2.5, 3.5};
}

void TestAxisTickPainter::computeTickValues_explicitValuesIgnoreTheCounts()
{
    QFETCH(const QAccelPlot::TickPlacement, placement);
    QFETCH(const int, tickCount);
    QFETCH(const int, subtickCount);
    QFETCH(const ExplicitValues, explicitTicks);
    QFETCH(const ExplicitValues, explicitSubticks);
    QFETCH(const QList<qreal>, majorValues);
    QFETCH(const QList<qreal>, subtickValues);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickCount(tickCount);
    ticker.setSubtickCount(subtickCount);
    ticker.setTickPlacement(placement);
    setExplicitValues(ticker, explicitTicks, explicitSubticks);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(-0.5, 6.5, false, &ticker);

    QCOMPARE(values.majorValues, majorValues);
    QCOMPARE(values.subtickValues, subtickValues);
}

void TestAxisTickPainter::computeTickValues_limitsVisibleExplicitValues()
{
    // 60,000 values below the viewport, which do not count against the limits, and 60,001 inside it, highest first.
    auto given = QList<qreal>{};
    for (auto value = 60000; value >= -60000; --value) {
        given.append(value);
    }
    auto ticker = QAccelPlot::AxisTicker{};
    setExplicitValues(ticker, given, given);

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(0.0, 60000.0, false, &ticker);

    QCOMPARE(values.majorValues.size(), 500);
    QCOMPARE(values.majorValues.first(), 0.0);
    QCOMPARE(values.majorValues.last(), 499.0);
    QCOMPARE(values.subtickValues.size(), 50000);
    QCOMPARE(values.subtickValues.first(), 0.0);
    QCOMPARE(values.subtickValues.last(), 49999.0);
}

void TestAxisTickPainter::computeTickValues_explicitTickNextToABoundIsKept_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<qreal>("value");
    // Each value is a thousandth of the axis length or more away from the bound.
    QTest::newRow("linear") << 0.0 << 10.0 << false << 0.01;
    QTest::newRow("linear, narrow span far from zero") << 1e9 << 1e9 + 1.0 << false << 1e9 + 0.001;
    QTest::newRow("log, many decades") << 1e-9 << 1e9 << true << 1.05e-9;
    QTest::newRow("log, narrow span far from zero") << 1e9 << 1e9 + 1.0 << true << 1e9 + 0.001;
}

void TestAxisTickPainter::computeTickValues_explicitTickNextToABoundIsKept()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const bool, logScale);
    QFETCH(const qreal, value);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    ticker.setTickValues({value});

    const auto values = QAccelPlot::AxisTickPainter::computeTickValues(viewportMin, viewportMax, logScale, &ticker);

    QCOMPARE(values.majorValues, (QList<qreal>{viewportMin, value, viewportMax}));
}

void TestAxisTickPainter::computeTicks_boundsAlwaysDrawExplicitSubticks()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    ticker.setTickValues({3.0});

    QCOMPARE(QAccelPlot::AxisTickPainter::computeTicks(-0.5, 6.5, false, &ticker).subtickValues, QList<qreal>{});

    ticker.setSubtickValues({1.0, 2.0});
    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(-0.5, 6.5, false, &ticker);

    QCOMPARE(tickValues(ticks), (QList<qreal>{-0.5, 3.0, 6.5}));
    QCOMPARE(boundFlags(ticks), (QList<bool>{true, false, true}));
    QCOMPARE(ticks.subtickValues, (QList<qreal>{1.0, 2.0}));
}

void TestAxisTickPainter::computeTicks_explicitLinearLabelsHaveTheDecimalsTheyNeed_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    const auto rangeMin = -1.0;
    const auto rangeSpan = 5.0;
    QTest::newRow("one decimal") << -1.3 << 1.7 << QList<qreal>{-1.3, 1.7} << QStringList{"-1.3", "1.7"};
    QTest::newRow("whole numbers") << -0.5 << 3.5 << QList<qreal>{0.0, 1.0, 2.0, 3.0} << QStringList{"0", "1", "2", "3"};
    QTest::newRow("shared decimals") << 0.0 << 50.0 << QList<qreal>{0.0, 12.7, 50.0} << QStringList{"0.0", "12.7", "50.0"};
    QTest::newRow("at most one decimal more than a bound label") << -1.30412 << 1.73846 << QList<qreal>{-1.30412, 1.73846} << QStringList{"-1.304", "1.738"};
    QTest::newRow("reversed") << 1.73846 << -1.30412 << QList<qreal>{-1.30412, 1.73846} << QStringList{"-1.304", "1.738"};
    QTest::newRow("rounding error in a decimal") << 0.0 << 1.0 << QList<qreal>{0.1 + 0.2, 0.7} << QStringList{"0.3", "0.7"};
    QTest::newRow("rounding error at zero") << -1.0 << 4.0 << QList<qreal>{rangeMin + rangeSpan * 0.2 + 5.5e-17, 1.0} << QStringList{"0", "1"};
    QTest::newRow("only zero") << -0.002 << 0.002 << QList<qreal>{0.0} << QStringList{"0"};
    QTest::newRow("single value") << 0.0 << 1000.0 << QList<qreal>{250.0} << QStringList{"250"};
    QTest::newRow("hidden values do not count") << 0.0 << 10.0 << QList<qreal>{2.0, 4.0, 12.345} << QStringList{"2", "4"};
    QTest::newRow("small") << 0.0 << 1e-6 << QList<qreal>{2e-7, 5e-7} << QStringList{"0.0000002", "0.0000005"};
    QTest::newRow("large") << 0.0 << 5e15 << QList<qreal>{1e15, 3.5e15} << QStringList{"1000000000000000", "3500000000000000"};
    QTest::newRow("narrow span far from zero") << 1.7e9 << 1.7e9 + 10.0 << QList<qreal>{1.7e9 + 0.3, 1.7e9 + 5.0}
                                               << QStringList{"1700000000.3", "1700000005.0"};
    QTest::newRow("too fine for the span") << 0.0 << 100.0 << QList<qreal>{0.0001, 50.0} << QStringList{"0.0", "50.0"};
}

void TestAxisTickPainter::computeTicks_explicitLinearLabelsHaveTheDecimalsTheyNeed()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickValues(values);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, false, &ticker);

    QCOMPARE(tickLabels(ticks), labels);
    QVERIFY(!boundFlags(ticks).contains(true));
}

void TestAxisTickPainter::computeTicks_explicitLogLabels_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("powers and other values") << 0.001 << 5000.0 << QList<qreal>{0.01, 0.025, 1.0, 2.5, 20.0, 100.0, 1234.6}
                                             << QStringList{QStringLiteral("10\u207B\u00B2"), "0.025", QStringLiteral("10\u2070"), "2.5", "20",
                                                    QStringLiteral("10\u00B2"), "1235"};
    QTest::newRow("at most three digits") << 0.001 << 5000.0 << QList<qreal>{0.0123456, 1.23456, 98.7654} << QStringList{"0.0123", "1.23", "98.8"};
    // Labeled as on a linear axis, like the calculated ticks and the bound ticks there.
    QTest::newRow("no power of ten in the viewport") << 15.0 << 60.0 << QList<qreal>{20.0, 30.0, 45.5} << QStringList{"20.0", "30.0", "45.5"};
    QTest::newRow("no power of ten, whole numbers") << 15.0 << 60.0 << QList<qreal>{20.0, 30.0, 45.0} << QStringList{"20", "30", "45"};
    QTest::newRow("no power of ten, narrow viewport") << 1000.1 << 1000.9 << QList<qreal>{1000.2, 1000.4} << QStringList{"1000.2", "1000.4"};
    QTest::newRow("power of ten at a bound") << 10.0 << 60.0 << QList<qreal>{10.0, 45.5} << QStringList{QStringLiteral("10\u00B9"), "45.5"};
    QTest::newRow("calculated power of ten") << 0.0001 << 1.0 << QList<qreal>{0.1 * 0.1 * 0.1} << QStringList{QStringLiteral("10\u207B\u00B3")};
}

void TestAxisTickPainter::computeTicks_explicitLogLabels()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickValues(values);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, true, &ticker);

    QCOMPARE(tickLabels(ticks), labels);
    QVERIFY(!ticks.subtickValues.isEmpty());
}

void TestAxisTickPainter::computeTicks_explicitLabelsWithBoundTicks_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    // The bound labels alone would be -0.137 and 0.663.
    QTest::newRow("bound step") << -0.137 << 0.663 << false << QList<qreal>{0.0, 0.5} << QStringList{"-0.137", "0.000", "0.500", "0.663"};
    QTest::newRow("finer explicit step") << -0.137 << 0.663 << false << QList<qreal>{0.1234} << QStringList{"-0.1370", "0.1234", "0.6630"};
    QTest::newRow("merged ticks add no decimals") << -0.13712 << 0.66345 << false << QList<qreal>{-0.13712, 0.5, 0.66345}
                                                  << QStringList{"-0.137", "0.500", "0.663"};
    QTest::newRow("no explicit ticks") << -0.137 << 0.663 << false << QList<qreal>{} << QStringList{"-0.137", "0.663"};
    QTest::newRow("log") << 0.013249 << 4573.2 << true << QList<qreal>{10.0, 20.0} << QStringList{"0.0132", QStringLiteral("10\u00B9"), "20", "4573"};
    // The bound labels alone would be 1000.100 and 1000.900.
    QTest::newRow("log, no power of ten in the viewport") << 1000.1 << 1000.9 << true << QList<qreal>{} << QStringList{"1000.100", "1000.900"};
    QTest::newRow("log, explicit tick without a power of ten")
        << 1000.1 << 1000.9 << true << QList<qreal>{1000.2} << QStringList{"1000.100", "1000.200", "1000.900"};
}

void TestAxisTickPainter::computeTicks_explicitLabelsWithBoundTicks()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const bool, logScale);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickPlacement(QAccelPlot::TickPlacement::Bounds);
    ticker.setTickValues(values);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, logScale, &ticker);

    QCOMPARE(tickLabels(ticks), labels);
}

void TestAxisTickPainter::computeTicks_explicitLabelsFollowPinnedDecimals()
{
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickValues({-1.30412, 1.0});
    ticker.tickLabelFormatter()->setDecimals(2);
    QCOMPARE(tickLabels(QAccelPlot::AxisTickPainter::computeTicks(-2.0, 2.0, false, &ticker)), (QStringList{"-1.30", "1.00"}));

    ticker.setTickValues({10.0, 20.0});
    QCOMPARE(tickLabels(QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, true, &ticker)), (QStringList{QStringLiteral("10\u00B9"), "20.00"}));
}

void TestAxisTickPainter::computeTicks_explicitLabelsFollowTheUnitPrefix_data()
{
    using QAccelPlot::UnitTickLabelFormatter;
    QTest::addColumn<UnitTickLabelFormatter::PrefixMode>("prefixMode");
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    QTest::addColumn<QString>("unitText");
    const auto shared = UnitTickLabelFormatter::LargestMagnitude;
    const auto perTick = UnitTickLabelFormatter::PerTick;
    QTest::newRow("linear") << shared << false << QList<qreal>{1000.0, 1500.0} << QStringList{"1.0", "1.5"} << "kV";
    QTest::newRow("linear, whole prefixed numbers") << shared << false << QList<qreal>{0.0, 1000.0, 2000.0} << QStringList{"0", "1", "2"} << "kV";
    QTest::newRow("linear, per tick") << perTick << false << QList<qreal>{500.0, 1000.0, 1500.0} << QStringList{"500 V", "1.0 kV", "1.5 kV"} << "";
    QTest::newRow("log") << shared << true << QList<qreal>{100.0, 1000.0, 1500.0}
                         << QStringList{QStringLiteral("10\u207B\u00B9"), QStringLiteral("10\u2070"), "1.5"} << "kV";
    QTest::newRow("log, per tick") << perTick << true << QList<qreal>{25.0, 1000.0, 1500.0} << QStringList{"25 V", "1 kV", "1.5 kV"} << "";
}

void TestAxisTickPainter::computeTicks_explicitLabelsFollowTheUnitPrefix()
{
    QFETCH(const QAccelPlot::UnitTickLabelFormatter::PrefixMode, prefixMode);
    QFETCH(const bool, logScale);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    QFETCH(const QString, unitText);
    auto formatter = QAccelPlot::UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("V"));
    formatter.setPrefixMode(prefixMode);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);
    ticker.setTickValues(values);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(logScale ? 1.0 : 0.0, 2000.0, logScale, &ticker);

    QCOMPARE(tickLabels(ticks), labels);
    QCOMPARE(ticks.unitText, unitText);
}

void TestAxisTickPainter::computeTicks_explicitTicksPickTheirOwnPrefix_data()
{
    QTest::addColumn<qreal>("viewportMin");
    QTest::addColumn<qreal>("viewportMax");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("far below the span") << 0.0 << 1e6 << QList<qreal>{400.0, 500000.0} << QStringList{"400 V", "500 kV"};
    QTest::newRow("negative") << -1e6 << 0.0 << QList<qreal>{-500000.0, -400.0} << QStringList{"-500 kV", "-400 V"};
    QTest::newRow("decimals of its own") << 0.0 << 1e6 << QList<qreal>{4.5, 1500.0, 500000.0} << QStringList{"4.5 V", "1.5 kV", "500 kV"};
    QTest::newRow("at most three digits of its own") << 0.0 << 1e6 << QList<qreal>{4.5678, 500000.0} << QStringList{"4.57 V", "500 kV"};
    QTest::newRow("zero") << 0.0 << 4000.0 << QList<qreal>{0.0, 2000.0} << QStringList{"0 kV", "2 kV"};
    QTest::newRow("rounding error at zero") << -1.0 << 4.0 << QList<qreal>{5.5e-17, 1.0} << QStringList{"0 V", "1 V"};
}

void TestAxisTickPainter::computeTicks_explicitTicksPickTheirOwnPrefix()
{
    QFETCH(const qreal, viewportMin);
    QFETCH(const qreal, viewportMax);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    auto formatter = QAccelPlot::UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("V"));
    formatter.setPrefixMode(QAccelPlot::UnitTickLabelFormatter::PerTick);
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);
    ticker.setTickValues(values);

    QCOMPARE(tickLabels(QAccelPlot::AxisTickPainter::computeTicks(viewportMin, viewportMax, false, &ticker)), labels);
}

void TestAxisTickPainter::computeTicks_unitStaysWithoutVisibleExplicitTicks_data()
{
    using QAccelPlot::UnitTickLabelFormatter;
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<UnitTickLabelFormatter::PrefixMode>("prefixMode");
    QTest::addColumn<QString>("customPrefix");
    QTest::addColumn<QString>("unitText");
    QTest::addColumn<int>("prefixExponent");
    const auto outside = QList<qreal>{10000.0};
    QTest::newRow("outside the viewport") << outside << UnitTickLabelFormatter::LargestMagnitude << "" << "kV" << 3;
    QTest::newRow("empty list") << QList<qreal>{} << UnitTickLabelFormatter::LargestMagnitude << "" << "kV" << 3;
    QTest::newRow("callback gets an empty array") << outside << UnitTickLabelFormatter::Custom
                                                  << "(min, max, ticks) => min === 20000 && max === 50000 && ticks.length === 0 ? 'M' : ''" << "MV" << 6;
    QTest::newRow("callback reads a missing tick") << outside << UnitTickLabelFormatter::Custom << "(min, max, ticks) => ticks[0]" << "kV" << 3;
}

void TestAxisTickPainter::computeTicks_unitStaysWithoutVisibleExplicitTicks()
{
    QFETCH(const QList<qreal>, values);
    QFETCH(const QAccelPlot::UnitTickLabelFormatter::PrefixMode, prefixMode);
    QFETCH(const QString, customPrefix);
    QFETCH(const QString, unitText);
    QFETCH(const int, prefixExponent);
    auto engine = QJSEngine{};
    auto formatter = QAccelPlot::UnitTickLabelFormatter{};
    QJSEngine::setObjectOwnership(&formatter, QJSEngine::CppOwnership);
    engine.newQObject(&formatter);
    formatter.setUnit(QStringLiteral("V"));
    formatter.setPrefixMode(prefixMode);
    formatter.setCustomPrefix(engine.evaluate(customPrefix));
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);
    ticker.setTickValues(values);

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(20000.0, 50000.0, false, &ticker);

    QVERIFY(ticks.majorTicks.isEmpty());
    QCOMPARE(ticks.unitText, unitText);
    QCOMPARE(ticks.format.prefixExponent, prefixExponent);
}

void TestAxisTickPainter::computeTicks_zeroTickCountHasNoUnitText()
{
    auto formatter = QAccelPlot::UnitTickLabelFormatter{};
    formatter.setUnit(QStringLiteral("V"));
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);
    ticker.setTickCount(0);

    QCOMPARE(QAccelPlot::AxisTickPainter::computeTicks(20000.0, 50000.0, false, &ticker).unitText, QString{});
}

void TestAxisTickPainter::computeTicks_explicitLabelStepReachesTheCallback_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<QList<qreal>>("values");
    QTest::addColumn<QStringList>("labels");
    QTest::newRow("linear") << false << QList<qreal>{20.0, 50.5} << QStringList{"20 at 0.1", "50.5 at 0.1"};
    QTest::newRow("linear, coarse") << false << QList<qreal>{20.0, 50.0} << QStringList{"20 at 10", "50 at 10"};
    QTest::newRow("log") << true << QList<qreal>{2.5, 10.0, 20.0} << QStringList{"2.5 at 0.1", "10 at 10", "20 at 10"};
}

void TestAxisTickPainter::computeTicks_explicitLabelStepReachesTheCallback()
{
    QFETCH(const bool, logScale);
    QFETCH(const QList<qreal>, values);
    QFETCH(const QStringList, labels);
    auto engine = QJSEngine{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.tickLabelFormatter()->setTickLabel(engine.evaluate(QStringLiteral("(function(value, step) { return value + ' at ' + step; })")));
    ticker.setTickValues(values);

    QCOMPARE(tickLabels(QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, logScale, &ticker)), labels);
}

void TestAxisTickPainter::computeTicks_formatterTellsExplicitTicksFromPowersOfTen()
{
    auto formatter = TickSetRecordingFormatter{};
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&formatter);
    ticker.setTickPlacement(QAccelPlot::TickPlacement::RoundValuesAndBounds);
    ticker.setTickValues({10.0, 20.0});

    QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, true, &ticker);
    ticker.resetTickValues();
    QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, true, &ticker);

    QCOMPARE(formatter.tickSets.size(), 2);
    const auto& explicitSet = formatter.tickSets.first();
    QCOMPARE(explicitSet.values, (QList<qreal>{1.0, 10.0, 20.0, 100.0}));
    QVERIFY(explicitSet.logScale);
    const auto isExplicit = QList<bool>{explicitSet.isExplicit(0), explicitSet.isExplicit(1), explicitSet.isExplicit(2), explicitSet.isExplicit(3)};
    const auto isPower = QList<bool>{explicitSet.isPowerOfTen(0), explicitSet.isPowerOfTen(1), explicitSet.isPowerOfTen(2), explicitSet.isPowerOfTen(3)};
    QCOMPARE(isExplicit, (QList<bool>{false, true, true, false}));
    QCOMPARE(isPower, (QList<bool>{false, true, false, false}));
    const auto& calculatedSet = formatter.tickSets.last();
    QCOMPARE(calculatedSet.values, (QList<qreal>{1.0, 10.0, 100.0}));
    QVERIFY(!calculatedSet.isExplicit(1));
    QVERIFY(calculatedSet.isPowerOfTen(1));
}

void TestAxisTickPainter::computeTicks_explicitTicksUseTextLabels()
{
    auto text = QAccelPlot::TextTickLabelFormatter{};
    text.setLabels({QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")});
    auto ticker = QAccelPlot::AxisTicker{};
    ticker.setTickLabelFormatter(&text);
    ticker.setTickValues({0.0, 0.5, 2.0});

    QCOMPARE(tickLabels(QAccelPlot::AxisTickPainter::computeTicks(-0.5, 2.5, false, &ticker)), (QStringList{"a", "", "c"}));
}

void TestAxisTickPainter::computeTicks_existingFormattersHaveNoUnitText_data()
{
    QTest::addColumn<bool>("logScale");
    QTest::addColumn<bool>("textLabels");
    QTest::newRow("numeric-linear") << false << false;
    QTest::newRow("numeric-log") << true << false;
    QTest::newRow("text") << false << true;
}

void TestAxisTickPainter::computeTicks_existingFormattersHaveNoUnitText()
{
    QFETCH(const bool, logScale);
    QFETCH(const bool, textLabels);
    auto text = QAccelPlot::TextTickLabelFormatter{};
    text.setLabels({QStringLiteral("a"), QStringLiteral("b"), QStringLiteral("c")});
    auto ticker = QAccelPlot::AxisTicker{};
    if (textLabels) {
        ticker.setTickLabelFormatter(&text);
    }

    const auto ticks = QAccelPlot::AxisTickPainter::computeTicks(1.0, 100.0, logScale, &ticker);

    QVERIFY(!ticks.majorTicks.isEmpty());
    QVERIFY(ticks.unitText.isEmpty());
}

void TestAxisTickPainter::axis_keepsUnitTextOfLatestTicks()
{
    auto formatter = TickSetRecordingFormatter{};
    auto axis = PolishableAxis{nullptr, QAccelPlot::Axis::Bottom};
    axis.updatePolish();
    QVERIFY(axis.unitText().isEmpty());

    axis.ticker()->setTickLabelFormatter(&formatter);
    axis.updatePolish();
    QCOMPARE(axis.unitText(), QStringLiteral("u"));

    axis.ticker()->resetTickLabelFormatter();
    axis.updatePolish();
    QVERIFY(axis.unitText().isEmpty());
}

void TestAxisTickPainter::axis_formatsTickLabelsOnGuiThread()
{
    // Axis::paint() runs on the render thread with the threaded render loop. Tick labels must still be
    // formatted on the GUI thread, since a formatter's tickLabel JS callback is bound to the QML engine's thread.
    auto window = QQuickWindow{};
    window.resize(300, 60);
    auto formatter = ThreadRecordingTickLabelFormatter{};
    auto axis = PaintThreadRecordingAxis{window.contentItem(), QAccelPlot::Axis::Bottom};
    axis.setSize(QSizeF{300.0, 60.0});
    axis.ticker()->setTickLabelFormatter(&formatter);

    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    window.grabWindow();

    QVERIFY(axis.paintThread() != nullptr);
    if (axis.paintThread() == QThread::currentThread()) {
        QSKIP("Axis::paint() ran on the GUI thread (no threaded render loop available), so the cross-thread case is not exercised");
    }

    const auto formatThreads = formatter.formatThreads();
    QVERIFY(!formatThreads.isEmpty());
    for (const auto* thread : formatThreads) {
        QCOMPARE(thread, QThread::currentThread());
    }
}

void TestAxisTickPainter::axis_paintsTitleOnEverySide_data()
{
    QTest::addColumn<QAccelPlot::Axis::Side>("side");
    QTest::newRow("bottom") << QAccelPlot::Axis::Bottom;
    QTest::newRow("top") << QAccelPlot::Axis::Top;
    QTest::newRow("left") << QAccelPlot::Axis::Left;
    QTest::newRow("right") << QAccelPlot::Axis::Right;
}

void TestAxisTickPainter::axis_paintsTitleOnEverySide()
{
    QFETCH(const QAccelPlot::Axis::Side, side);
    const auto titleColor = QColor{Qt::red};
    const auto hoverColor = QColor{Qt::blue};
    auto axis = HoverableAxis{nullptr, side};
    axis.setSize(axis.orientation() == Qt::Horizontal ? QSizeF{200, 80} : QSizeF{80, 200});
    axis.ticker()->setTickCount(0);
    axis.setBaselineColor(Qt::green);
    axis.label()->setText(QStringLiteral("Title"));
    axis.label()->setColor(titleColor);
    axis.setHoverColor(hoverColor);
    auto hoveredSpy = QSignalSpy{&axis, &QAccelPlot::Axis::hoveredChanged};

    QVERIFY(countPaintedPixels(axis, titleColor) > 0);
    QCOMPARE(countPaintedPixels(axis, hoverColor), 0);

    auto enter = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, QPointF{}, QPointF{});
    axis.hoverEnterEvent(&enter);
    QVERIFY(axis.hovered());
    QCOMPARE(countPaintedPixels(axis, titleColor), 0);
    QVERIFY(countPaintedPixels(axis, hoverColor) > 0);

    auto leave = QAccelPlotTest::hoverEvent(QEvent::HoverLeave, QPointF{}, QPointF{});
    axis.hoverLeaveEvent(&leave);
    QVERIFY(!axis.hovered());
    QCOMPARE(hoveredSpy.count(), 2);
}

void TestAxisTickPainter::axis_hoverEnabledClearsHover()
{
    const auto hoverColor = QColor{Qt::blue};
    auto axis = HoverableAxis{nullptr, QAccelPlot::Axis::Bottom};
    axis.setSize({200, 80});
    axis.setBaselineColor(Qt::green);
    axis.setHoverColor(hoverColor);
    QVERIFY(axis.hoverEnabled());
    auto enabledSpy = QSignalSpy{&axis, &QAccelPlot::Axis::hoverEnabledChanged};
    auto hoveredSpy = QSignalSpy{&axis, &QAccelPlot::Axis::hoveredChanged};

    auto enter = QAccelPlotTest::hoverEvent(QEvent::HoverEnter, QPointF{}, QPointF{});
    axis.hoverEnterEvent(&enter);
    QVERIFY(axis.hovered());

    // Turning hover off unhovers the axis at once and stops hover events.
    axis.setHoverEnabled(false);
    QVERIFY(!axis.hovered());
    QVERIFY(!axis.acceptHoverEvents());
    QCOMPARE(countPaintedPixels(axis, hoverColor), 0);
    QCOMPARE(hoveredSpy.count(), 2);
    QCOMPARE(enabledSpy.count(), 1);

    axis.setHoverEnabled(true);
    QVERIFY(axis.acceptHoverEvents());
    QCOMPARE(enabledSpy.count(), 2);
}

QTEST_MAIN(TestAxisTickPainter)
#include "tst_axis_tick_painter.moc"
