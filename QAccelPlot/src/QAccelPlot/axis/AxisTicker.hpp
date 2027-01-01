//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/formatters/TickLabelFormatter.hpp"
#include "QAccelPlot/internal/ResettableValue.hpp"
#include "QAccelPlot/theme/ColorPalette.hpp"

#include <QColor>
#include <QFont>
#include <QList>
#include <QObject>
#include <QPointer>
#include <QtQml/qqmlregistration.h>

#include <optional>

namespace QAccelPlot {

/// \brief Namespace exposing the \c TickPlacement enum to QML.
namespace TickPlacementNS {
Q_NAMESPACE
QML_NAMED_ELEMENT(TickPlacement)

/// \brief Where an axis or color bar places its labeled major ticks.
enum class Mode {
    RoundValues,          ///< \brief Major ticks at round values: 1, 2, 5 x 10^n steps, decades on a logarithmic axis, or
                          ///< round times and dates for date-time labels.
    Bounds,               ///< \brief Two bound ticks, at the lower and upper viewport bound, and no calculated subtick marks.
    RoundValuesAndBounds, ///< \brief The round-value ticks and subticks plus the two bound ticks.
};
Q_ENUM_NS(Mode)
} // namespace TickPlacementNS

using TickPlacement = TickPlacementNS::Mode;

/// \brief Position and appearance of ticks, sub-ticks, and tick labels, grouped as the \c ticker property of an
/// \c Axis or a \c ColorBar.
///
/// \sa Axis, ColorBar
class AxisTicker : public QObject {
    Q_OBJECT
    QML_ANONYMOUS
    /// \brief Color of major tick marks. Default: \c Colors.dark.tick.
    Q_PROPERTY(QColor tickColor READ tickColor WRITE setTickColor NOTIFY tickColorChanged)
    /// \brief Color of tick labels. Default: \c tickColor. Assign \c undefined to return to it.
    Q_PROPERTY(QColor tickLabelColor READ tickLabelColor WRITE setTickLabelColor RESET resetTickLabelColor NOTIFY tickLabelColorChanged)
    /// \brief Target number of major ticks, capped at 500. Default: 5.
    ///
    /// The step is rounded up to a round value, so the actual count differs. A logarithmic axis has a tick at every
    /// visible power of ten instead, if there is one. 0 leaves no calculated ticks or subticks.
    Q_PROPERTY(int tickCount READ tickCount WRITE setTickCount NOTIFY tickCountChanged)
    /// \brief Number of subticks between adjacent major ticks, capped at 100. Default: 10.
    ///
    /// Between powers of ten on a logarithmic axis, any number above 0 gives the eight subticks at 2 to 9 times the
    /// lower one.
    Q_PROPERTY(int subtickCount READ subtickCount WRITE setSubtickCount NOTIFY subtickCountChanged)
    /// \brief Where the labeled major ticks go. Default: \c TickPlacement.RoundValues.
    ///
    /// \c TickPlacement.Bounds places ticks at the lower and upper viewport bound and draws no other calculated ticks or
    /// subtick marks. Explicit \c tickValues and \c subtickValues are drawn in every placement.
    ///
    /// On a linear axis a bound label resolves to the third significant digit of the visible span: to 0.1 for a span of
    /// 10, and to 1 for a span of 480. On a logarithmic axis each bound label is a plain number with at least three
    /// significant digits of its own value.
    ///
    /// \c TickPlacement.RoundValuesAndBounds adds the two bound ticks to the round-value ticks and subticks; on a linear
    /// axis the round labels take the decimals of the bound labels.
    ///
    /// Labels that do not fit side by side overlap.
    ///
    /// Major grid lines are at the major ticks, and sub-grid lines at the subticks. With \c TickPlacement.Bounds the
    /// sub-grid still shows the subticks and also the round values, unless \c subtickCount is 0.
    Q_PROPERTY(TickPlacement tickPlacement READ tickPlacement WRITE setTickPlacement NOTIFY tickPlacementChanged)
    /// \brief Data-space values of the explicit ticks, which replace the calculated major ticks, their labels, and
    /// major grid lines. Default: unset.
    ///
    /// Assign \c undefined to return to the calculated ticks. While unset, this reads as an empty list. Setting an
    /// empty list instead draws no ticks.
    ///
    /// Order and duplicates do not matter. Values that are not finite, outside the viewport, or not positive on a
    /// logarithmic axis are skipped; the lowest 500 of the others are drawn, whatever \c tickCount says.
    ///
    /// \c tickPlacement adds the bound ticks to explicit ticks as it does to round values, and never hides explicit
    /// ticks. Unless \c subtickValues is set or \c subtickCount is 0, the round values that are no longer major ticks
    /// join the calculated subticks. \c tickCount still sets the spacing of both, and 0 leaves no calculated subticks.
    ///
    /// On a linear axis the labels share the decimals their values need, up to one more than a bound label has. On a
    /// logarithmic axis a power of ten is labeled as one, and any other value as a plain number with decimals up to its
    /// third significant digit; while no power of ten is visible, the labels are as on a linear axis.
    Q_PROPERTY(QList<qreal> tickValues READ tickValues WRITE setTickValues RESET resetTickValues NOTIFY tickValuesChanged)
    /// \brief Data-space values that replace the calculated subticks and sub-grid lines. Default: unset.
    ///
    /// Assign \c undefined to return to the calculated subticks. While unset, this reads as an empty list. Setting an
    /// empty list instead draws no subticks.
    ///
    /// Values are skipped as for \c tickValues; the lowest 50,000 of the others are drawn in every \c tickPlacement,
    /// whatever \c tickCount and \c subtickCount say.
    Q_PROPERTY(QList<qreal> subtickValues READ subtickValues WRITE setSubtickValues RESET resetSubtickValues NOTIFY subtickValuesChanged)
    /// \brief Total length in pixels of major tick marks, \c tickLengthIn plus \c tickLengthOut. Default: 16.
    ///
    /// Setting it gives each of the two half the length.
    Q_PROPERTY(qreal tickLength READ tickLength WRITE setTickLength NOTIFY tickLengthChanged)
    /// \brief Total length in pixels of sub-tick marks, \c subtickLengthIn plus \c subtickLengthOut. Default: 8.
    ///
    /// Setting it gives each of the two half the length.
    Q_PROPERTY(qreal subtickLength READ subtickLength WRITE setSubtickLength NOTIFY subtickLengthChanged)
    /// \brief Length in pixels of the portion of a major tick that extends into the plot area. Default: 8.
    Q_PROPERTY(qreal tickLengthIn READ tickLengthIn WRITE setTickLengthIn NOTIFY tickLengthInChanged)
    /// \brief Length in pixels of the portion of a major tick that extends outside the plot area. Default: 8.
    Q_PROPERTY(qreal tickLengthOut READ tickLengthOut WRITE setTickLengthOut NOTIFY tickLengthOutChanged)
    /// \brief Inward length in pixels of sub-tick marks. Default: 4.
    Q_PROPERTY(qreal subtickLengthIn READ subtickLengthIn WRITE setSubtickLengthIn NOTIFY subtickLengthInChanged)
    /// \brief Outward length in pixels of sub-tick marks. Default: 4.
    Q_PROPERTY(qreal subtickLengthOut READ subtickLengthOut WRITE setSubtickLengthOut NOTIFY subtickLengthOutChanged)
    /// \brief Color of sub-tick marks. Default: \c Colors.dark.subtick.
    Q_PROPERTY(QColor subtickColor READ subtickColor WRITE setSubtickColor NOTIFY subtickColorChanged)
    /// \brief Width in pixels of major tick mark lines. Default: 2.
    Q_PROPERTY(qreal tickWidth READ tickWidth WRITE setTickWidth NOTIFY tickWidthChanged)
    /// \brief Width in pixels of sub-tick mark lines. Default: 1.
    Q_PROPERTY(qreal subtickWidth READ subtickWidth WRITE setSubtickWidth NOTIFY subtickWidthChanged)
    /// \brief Spacing in pixels between a tick mark and its label. Default: 5.
    Q_PROPERTY(qreal tickLabelPadding READ tickLabelPadding WRITE setTickLabelPadding NOTIFY tickLabelPaddingChanged)
    /// \brief Clockwise rotation in degrees of each tick label. Default: 0.
    ///
    /// A rotated label is centered on its tick, and its rotated bounding box starts \c tickLabelPadding past the
    /// outward tick. Use -90 or 90 on a vertical axis for labels that run along the axis.
    Q_PROPERTY(qreal tickLabelRotation READ tickLabelRotation WRITE setTickLabelRotation NOTIFY tickLabelRotationChanged)
    /// \brief Font used to render tick labels. Default: application default font.
    Q_PROPERTY(QFont tickLabelFont READ tickLabelFont WRITE setTickLabelFont NOTIFY tickLabelFontChanged)
    /// \brief Formatter that turns tick values into label text. Default: a \c NumericTickLabelFormatter owned by
    /// the ticker. Assign \c undefined to return to it.
    Q_PROPERTY(TickLabelFormatter* tickLabelFormatter READ tickLabelFormatter WRITE setTickLabelFormatter RESET resetTickLabelFormatter NOTIFY
            tickLabelFormatterChanged)

public:
    /// \brief Constructs an AxisTicker with the given \a parent.
    explicit AxisTicker(QObject* parent = nullptr);

    /// \brief Returns the major tick color.
    QColor tickColor() const;
    /// \brief Sets the major tick color to \a c.
    void setTickColor(const QColor& c);

    /// \brief Returns the tick-label color in effect.
    QColor tickLabelColor() const;
    /// \brief Sets the tick-label color to \a c. An invalid color restores the \c tickColor default.
    void setTickLabelColor(const QColor& c);
    /// \brief Makes the tick-label color follow \c tickColor again.
    void resetTickLabelColor();

    /// \brief Returns the target number of major ticks.
    int tickCount() const;
    /// \brief Sets the target major tick count to \a count.
    void setTickCount(int count);

    /// \brief Returns the number of subticks between adjacent major ticks.
    int subtickCount() const;
    /// \brief Sets the number of subticks between adjacent major ticks to \a count.
    void setSubtickCount(int count);

    /// \brief Returns where the labeled major ticks go.
    TickPlacement tickPlacement() const;
    /// \brief Sets where the labeled major ticks go to \a placement.
    void setTickPlacement(TickPlacement placement);

    /// \brief Returns the values of the explicit ticks as set; empty while unset.
    QList<qreal> tickValues() const;
    /// \brief Returns whether \c tickValues is set, also when it is set to an empty list.
    bool hasTickValues() const;
    /// \brief Replaces the calculated major ticks with explicit ticks at \a values.
    ///
    /// An empty list draws none.
    void setTickValues(const QList<qreal>& values);
    /// \brief Returns to the calculated major ticks.
    void resetTickValues();

    /// \brief Returns the values of the explicit subticks as set; empty while unset.
    QList<qreal> subtickValues() const;
    /// \brief Returns whether \c subtickValues is set, also when it is set to an empty list.
    bool hasSubtickValues() const;
    /// \brief Replaces the calculated subticks with subticks at \a values.
    ///
    /// An empty list draws none.
    void setSubtickValues(const QList<qreal>& values);
    /// \brief Returns to the calculated subticks.
    void resetSubtickValues();

    /// \brief Returns the sum of \c tickLengthIn and \c tickLengthOut.
    qreal tickLength() const;
    /// \brief Sets \c tickLengthIn and \c tickLengthOut to half of \a length each.
    void setTickLength(qreal length);

    /// \brief Returns the sum of \c subtickLengthIn and \c subtickLengthOut.
    qreal subtickLength() const;
    /// \brief Sets \c subtickLengthIn and \c subtickLengthOut to half of \a length each.
    void setSubtickLength(qreal length);

    /// \brief Returns the inward major tick length.
    qreal tickLengthIn() const;
    /// \brief Sets the inward major tick length to \a length.
    void setTickLengthIn(qreal length);

    /// \brief Returns the outward major tick length.
    qreal tickLengthOut() const;
    /// \brief Sets the outward major tick length to \a length.
    void setTickLengthOut(qreal length);

    /// \brief Returns the inward sub-tick length.
    qreal subtickLengthIn() const;
    /// \brief Sets the inward sub-tick length to \a length.
    void setSubtickLengthIn(qreal length);

    /// \brief Returns the outward sub-tick length.
    qreal subtickLengthOut() const;
    /// \brief Sets the outward sub-tick length to \a length.
    void setSubtickLengthOut(qreal length);

    /// \brief Returns the sub-tick color.
    QColor subtickColor() const;
    /// \brief Sets the sub-tick color to \a c.
    void setSubtickColor(const QColor& c);

    /// \brief Returns the major tick line width.
    qreal tickWidth() const;
    /// \brief Sets the major tick line width to \a width.
    void setTickWidth(qreal width);

    /// \brief Returns the sub-tick line width.
    qreal subtickWidth() const;
    /// \brief Sets the sub-tick line width to \a width.
    void setSubtickWidth(qreal width);

    /// \brief Returns the tick label padding.
    qreal tickLabelPadding() const;
    /// \brief Sets the tick label padding to \a padding.
    void setTickLabelPadding(qreal padding);

    /// \brief Returns the tick label rotation in degrees.
    qreal tickLabelRotation() const;
    /// \brief Sets the tick label rotation to \a rotation degrees.
    void setTickLabelRotation(qreal rotation);

    /// \brief Returns the tick label font.
    QFont tickLabelFont() const;
    /// \brief Sets the tick label font to \a f.
    void setTickLabelFont(const QFont& f);

    /// \brief Returns the tick label formatter in effect: the custom one, or the default.
    TickLabelFormatter* tickLabelFormatter() const;
    /// \brief Sets the tick label formatter to \a formatter. \c nullptr restores the default.
    void setTickLabelFormatter(TickLabelFormatter* formatter);
    /// \brief Restores the default tick label formatter.
    void resetTickLabelFormatter();

signals:
    /// \brief Emitted when the tickColor property changes.
    void tickColorChanged();
    /// \brief Emitted when the tickLabelColor property changes.
    void tickLabelColorChanged();
    /// \brief Emitted when the tickCount property changes.
    void tickCountChanged();
    /// \brief Emitted when the subtickCount property changes.
    void subtickCountChanged();
    /// \brief Emitted when the tickPlacement property changes.
    void tickPlacementChanged();
    /// \brief Emitted when the tickValues property changes, including between unset and empty.
    void tickValuesChanged();
    /// \brief Emitted when the subtickValues property changes, including between unset and empty.
    void subtickValuesChanged();
    /// \brief Emitted when the tickLength property changes.
    void tickLengthChanged();
    /// \brief Emitted when the subtickLength property changes.
    void subtickLengthChanged();
    /// \brief Emitted when the tickLengthIn property changes.
    void tickLengthInChanged();
    /// \brief Emitted when the tickLengthOut property changes.
    void tickLengthOutChanged();
    /// \brief Emitted when the subtickLengthIn property changes.
    void subtickLengthInChanged();
    /// \brief Emitted when the subtickLengthOut property changes.
    void subtickLengthOutChanged();
    /// \brief Emitted when the subtickColor property changes.
    void subtickColorChanged();
    /// \brief Emitted when the tickWidth property changes.
    void tickWidthChanged();
    /// \brief Emitted when the subtickWidth property changes.
    void subtickWidthChanged();
    /// \brief Emitted when the tickLabelPadding property changes.
    void tickLabelPaddingChanged();
    /// \brief Emitted when the tickLabelRotation property changes.
    void tickLabelRotationChanged();
    /// \brief Emitted when the tickLabelFont property changes.
    void tickLabelFontChanged();
    /// \brief Emitted when the tickLabelFormatter property changes.
    void tickLabelFormatterChanged();
    /// \brief Emitted when the current formatter's output configuration changes.
    void tickLabelFormatChanged();

private:
    QColor tickColor_{ColorPalette::dark().tick};
    Internal::ResettableValue<QColor> tickLabelColor_{tickColor_};
    int tickCount_{5};
    int subtickCount_{10};
    TickPlacement tickPlacement_{TickPlacement::RoundValues};
    // Not a ResettableValue: unset and empty read the same, but a change between them must be announced.
    std::optional<QList<qreal>> tickValues_;
    std::optional<QList<qreal>> subtickValues_;
    qreal tickLengthIn_{8.0};
    qreal tickLengthOut_{8.0};
    qreal subtickLengthIn_{4.0};
    qreal subtickLengthOut_{4.0};
    QColor subtickColor_{ColorPalette::dark().subtick};
    qreal tickWidth_{2.0};
    qreal subtickWidth_{1.0};
    qreal tickLabelPadding_{5.0};
    qreal tickLabelRotation_{0.0};
    QFont tickLabelFont_;
    TickLabelFormatter* defaultTickLabelFormatter_{nullptr};
    QPointer<TickLabelFormatter> customTickLabelFormatter_;
    QMetaObject::Connection customFormatterDestroyedConnection_;
};

} // namespace QAccelPlot
