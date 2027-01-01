//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/axis/AxisTickValues.hpp"

#include <QJSValue>
#include <QList>
#include <QObject>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

#include <optional>

namespace QAccelPlot {

/// \brief The visible range of a linear axis and its tick counts, passed to \c TickLabelFormatter::tickValues().
struct TickRequest {
    qreal viewportMin{0.0}; ///< \brief Lower bound of the visible range.
    qreal viewportMax{0.0}; ///< \brief Upper bound of the visible range, above \c viewportMin.
    int tickCount{1};       ///< \brief Target number of major ticks, at least 1.
    int subtickCount{0};    ///< \brief Number of subticks between neighboring major ticks.
};

/// \brief The visible major ticks of one axis viewport, passed to \c TickLabelFormatter::formatTicks().
struct TickSet {
    /// \brief Returns whether the value at \a index is a bound tick.
    bool isBound(qsizetype index) const;

    /// \brief Returns whether the value at \a index is an explicit tick, set by \c AxisTicker::tickValues.
    bool isExplicit(qsizetype index) const;

    /// \brief Returns whether the value at \a index is labeled as a power of ten: a round-value tick on a logarithmic
    /// scale, or an explicit tick there whose value is a power of ten.
    bool isPowerOfTen(qsizetype index) const;

    /// \brief Data-space values of the visible major ticks, in ascending order.
    ///
    /// Empty when \c AxisTicker::tickValues is set and none of its values is visible. The formatter then still chooses
    /// the unit text and the \c TickSetFormat, for example from the visible range.
    QList<qreal> values;
    qreal viewportMin{0.0}; ///< \brief Lower bound of the visible range.
    qreal viewportMax{0.0}; ///< \brief Upper bound of the visible range.
    /// \brief Step that sets the decimals of the tick labels on a linear scale; 0 with \c logScale.
    ///
    /// - Calculated ticks: the distance between two round values.
    /// - Explicit ticks, which may be unevenly spaced: the place of the last digit any of them needs, such as 0.1 for
    ///   12.7 and 50, or 100 for 400 and 1500. Never finer than a tenth of the step of the bound labels described in
    ///   \c bounds. 0 when every visible tick is a bound tick, or none is visible.
    qreal step{0.0};
    /// \brief Whether the ticks are on a logarithmic axis, whose round-value ticks sit at powers of ten.
    ///
    /// False when the viewport of a logarithmic axis holds no power of ten: its ticks are labeled as on a linear axis.
    /// Bound ticks, marked in \c bounds, are plain numbers on either scale. Explicit ticks can have any value; see
    /// \c isPowerOfTen().
    bool logScale{false};
    /// \brief Whether each value is a bound tick, at a viewport bound, in the same order as \c values.
    ///
    /// May be empty or shorter than \c values; a missing entry is not a bound tick. On a linear axis with bound ticks,
    /// all labels share the finer of \c step and the step of the third significant digit of the visible span, such as
    /// 0.1 for a span of 10. On a logarithmic axis, each bound label shows at least three significant digits of its own
    /// value.
    QList<bool> bounds;
    /// \brief Whether the values other than bound ticks are explicit ticks instead of calculated ones.
    bool explicitValues{false};
};

/// \brief What a formatter decided for a whole \c TickSet that a single value formatted later must follow.
///
/// The axis keeps it with its latest ticks and passes it to \c TickLabelFormatter::formatValue().
struct TickSetFormat {
    int prefixExponent{0}; ///< \brief Power of ten of the unit prefix shared by the tick labels; 0 for none.
};

/// \brief The text a formatter returns for a \c TickSet.
struct TickSetLabels {
    QStringList labels;   ///< \brief One tick label per tick value, in the same order.
    QString unitText;     ///< \brief Unit text for the axis label, shared by the whole tick set; empty for none.
    TickSetFormat format; ///< \brief What single values formatted for this tick set must follow.
};

/// \brief Abstract base class for tick label formatters.
///
/// Subclasses implement \c doFormat() to produce a display string for each tick value, and may override
/// \c doFormatTicks() to label all visible major ticks at once and add unit text for the axis label.
/// A \c tickLabel JavaScript callback overrides the formatting from QML.
///
/// \sa NumericTickLabelFormatter, UnitTickLabelFormatter, DateTimeTickLabelFormatter, TextTickLabelFormatter
class TickLabelFormatter : public QObject {
    Q_OBJECT
    QML_ANONYMOUS

    /// \brief Optional JavaScript callback \c function(value, tickStep) that overrides \c doFormat().
    ///
    /// With bound ticks, \c tickStep may be finer than the round-tick step; see \c TickSet::bounds.
    Q_PROPERTY(QJSValue tickLabel READ tickLabel WRITE setTickLabel NOTIFY tickLabelChanged)
    /// \brief Number of decimal places of the tick labels, counted in the displayed unit. Default: automatic,
    /// matched to the tick step.
    ///
    /// With \c UnitTickLabelFormatter the decimals count in the prefixed unit: \c 2 gives "12.35 mm". Honored by
    /// \c NumericTickLabelFormatter and \c UnitTickLabelFormatter. Ignored by \c DateTimeTickLabelFormatter,
    /// \c TextTickLabelFormatter, a \c tickLabel callback, powers of ten on a logarithmic axis, and
    /// \c Axis.formatValue() readouts such as the crosshair, tooltips, and the inspector.
    ///
    /// Reads \c -1 while automatic. Assign \c undefined to restore automatic decimals.
    Q_PROPERTY(int decimals READ decimals WRITE setDecimals RESET resetDecimals NOTIFY decimalsChanged)

public:
    /// \brief Constructs a TickLabelFormatter with the given \a parent.
    explicit TickLabelFormatter(QObject* parent = nullptr);

    /// \brief Returns the display string for \a value at the given \a tickStep.
    ///
    /// Calls the \c tickLabel JS callback if set; otherwise delegates to \c doFormat().
    QString format(qreal value, qreal tickStep) const;

    /// \brief Returns the display string for a major tick at \a value on a logarithmic axis.
    ///
    /// Log-scale ticks have no single step, so the \c tickLabel JS callback receives \a value as
    /// its \c tickStep. Without a callback this delegates to \c doFormatLogTick().
    QString formatLogTick(qreal value) const;

    /// \brief Returns the tick labels and unit text for the visible major ticks in \a tickSet.
    ///
    /// Delegates to \c doFormatTicks(). The result has exactly one label per tick value: missing labels are
    /// empty and extra ones are dropped. Called on the GUI thread, once per tick computation. The formatter may
    /// be shared by several axes, so anything decided for one tick set belongs in the result, not in the formatter.
    TickSetLabels formatTicks(const TickSet& tickSet) const;

    /// \brief Returns the readout text for \a value, resolved to \a resolution, following \a tickSetFormat.
    ///
    /// \a tickSetFormat is what \c formatTicks() returned for the axis's latest tick set. Delegates to
    /// \c doFormatValue(). Used for tooltips, the crosshair, and inspector rows.
    QString formatValue(qreal value, qreal resolution, const TickSetFormat& tickSetFormat) const;

    /// \brief Returns the smallest major tick step a linear axis may use with this formatter.
    ///
    /// The axis raises a smaller "nice" step to this value. The default is \c 0, no minimum.
    /// Called from the scene graph sync as well as the GUI thread, so overrides must not call into QML.
    virtual qreal minimumTickStep() const;

    /// \brief Returns the values that get ticks on a linear axis showing the range in \a request.
    ///
    /// Override when round numbers are not round in the unit the labels show. Return visible values in ascending order
    /// and a positive \c AxisTickValues::step. The default is \c std::nullopt: the axis uses steps of 1, 2, 5 x 10^n, no
    /// finer than \c minimumTickStep(), which an override applies itself.
    /// Called from the scene graph sync as well as the GUI thread, so overrides must not call into QML.
    virtual std::optional<AxisTickValues> tickValues(const TickRequest& request) const;

    /// \brief Returns the optional JavaScript override callback.
    QJSValue tickLabel() const;
    /// \brief Sets the JavaScript override callback to \a tickLabel.
    void setTickLabel(const QJSValue& tickLabel);

    /// \brief Returns the number of decimal places of the tick labels, or \c -1 while automatic.
    int decimals() const;
    /// \brief Sets the number of decimal places of the tick labels to \a decimals.
    void setDecimals(int decimals);
    /// \brief Restores automatic decimals, matched to the tick step.
    void resetDecimals();

signals:
    /// \brief Emitted when the tickLabel property changes.
    void tickLabelChanged();
    /// \brief Emitted when the decimals property changes.
    void decimalsChanged();
    /// \brief Emitted whenever a property that affects formatted output changes.
    void formatChanged();

protected:
    /// \brief Subclass entry point — returns the formatted label for \a value.
    virtual QString doFormat(qreal value, qreal tickStep) const = 0;

    /// \brief Subclass entry point for log-scale major ticks — returns the label for \a value.
    ///
    /// The default implementation returns \c doFormat(value, value), using the tick's own
    /// magnitude as a proxy for the precision it needs.
    virtual QString doFormatLogTick(qreal value) const;

    /// \brief Subclass entry point for a whole tick set — returns its tick labels and unit text.
    ///
    /// Override to decide something once for all visible major ticks, such as a shared unit prefix. The default
    /// implementation labels each tick with \c formatTick() at the step described in \c TickSet::bounds, or
    /// \c formatLogTick() when \c TickSet::isPowerOfTen(), and returns no unit text.
    virtual TickSetLabels doFormatTicks(const TickSet& tickSet) const;

    /// \brief Subclass entry point for readouts — returns the text for \a value at \a resolution.
    ///
    /// The default implementation returns \c format(value, resolution) and ignores \a tickSetFormat.
    virtual QString doFormatValue(qreal value, qreal resolution, const TickSetFormat& tickSetFormat) const;

    /// \brief Returns the label for a major tick at \a value with \a tickStep, the step its label resolves to.
    ///
    /// Labels every major tick except a power of ten on a logarithmic axis, which \c formatLogTick() labels.
    ///
    /// Calls the \c tickLabel JS callback if set; otherwise delegates to \c doFormatTick().
    QString formatTick(qreal value, qreal tickStep) const;

    /// \brief Subclass entry point for a major tick label — returns the label for \a value at \a tickStep.
    ///
    /// Override to honor \c decimals(). The default implementation returns \c doFormat(value, tickStep).
    virtual QString doFormatTick(qreal value, qreal tickStep) const;

private:
    /// \brief Calls the \c tickLabel JS callback; returns \c true and sets \a label on success.
    bool callTickLabel(qreal value, qreal tickStep, QString& label) const;

    QJSValue tickLabel_;
    int decimals_{-1};
};

} // namespace QAccelPlot
