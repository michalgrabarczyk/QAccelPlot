//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/formatters/TickLabelFormatter.hpp"
#include "QAccelPlot/formatters/internal/UnitPrefix.hpp"

#include <QJSValue>
#include <QList>
#include <QString>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

#include <optional>

namespace QAccelPlot {

/// \brief Numeric tick label formatter that writes the tick labels in a unit with an automatic SI unit prefix.
///
/// The data stays in the base \c unit. All tick labels share one unit prefix chosen from the visible major ticks,
/// and the axis label shows the prefixed unit: \c unit "m" over 0–0.004 gives the tick labels 0, 1, 2, 3, 4 and
/// the axis label "Distance (mm)". Decimals follow the tick step in the prefixed unit, as with
/// \c NumericTickLabelFormatter, unless \c decimals pins them. On a logarithmic axis the tick labels stay powers of
/// ten in the prefixed unit: 0.000001–0.001 gives 10⁻³ to 10⁰ with "Distance (mm)". The prefix depends only on the
/// visible range, so each axis sharing one formatter picks its own.
///
/// With \c unitPosition \c TickLabels, each tick label carries the prefixed unit instead ("0 mm", "1 mm") and the
/// axis label shows only its text. With \c prefixMode \c PerTick, each tick label picks its own prefix and carries
/// it: "500 mm, 1.0 m, 1.5 m".
///
/// A \c tickLabel callback receives the value and the tick step in the prefixed unit; for a power of ten on a
/// logarithmic axis the tick step is the value itself. Its result replaces only the number: with \c unitPosition \c TickLabels the
/// prefixed unit is still appended, as in \c formatValue().
///
/// \sa NumericTickLabelFormatter, TickLabelFormatter
class UnitTickLabelFormatter : public TickLabelFormatter {
    Q_OBJECT
    QML_NAMED_ELEMENT(UnitTickLabelFormatter)

    /// \brief Base unit symbol of the axis values, such as "m". Default: empty.
    Q_PROPERTY(QString unit READ unit WRITE setUnit NOTIFY unitChanged)
    /// \brief Rule that picks the unit prefix from the visible range. Default: \c LargestMagnitude.
    Q_PROPERTY(PrefixMode prefixMode READ prefixMode WRITE setPrefixMode NOTIFY prefixModeChanged)
    /// \brief Unit prefix symbol the tick labels use with \c prefixMode \c Fixed, such as "m". Default: "", the bare
    /// unit.
    ///
    /// A prefix outside \c allowedPrefixes snaps to the allowed prefix with the largest power of ten not above it,
    /// or to the smallest allowed prefix. "µ" (U+00B5), "μ" (U+03BC), and "u" all mean micro and read back as "µ"
    /// (U+00B5). An unknown symbol is ignored with a warning.
    Q_PROPERTY(QString fixedPrefix READ fixedPrefix WRITE setFixedPrefix NOTIFY fixedPrefixChanged)
    /// \brief JavaScript callback \c function(min, max, ticks) that returns the unit prefix symbol with \c prefixMode
    /// \c Custom. Default: \c undefined.
    ///
    /// Receives the visible range and an array of the visible major tick values, all in the base unit. The array is
    /// empty when \c AxisTicker::tickValues is set and none of its values is visible. Called on the GUI thread once
    /// per tick computation. A result outside \c allowedPrefixes snaps as with \c fixedPrefix. An exception, a
    /// result that is not a string, or an unknown symbol falls back to \c LargestMagnitude with a warning.
    Q_PROPERTY(QJSValue customPrefix READ customPrefix WRITE setCustomPrefix NOTIFY customPrefixChanged)
    /// \brief Unit prefix symbols the tick labels may use, with "" for the bare unit. Default: every power-of-1000
    /// prefix from quecto ("q") to quetta ("Q"), and "".
    ///
    /// Any SI prefix may be listed, including "c", "d", "da", and "h". "µ" (U+00B5), "μ" (U+03BC), and "u" all mean
    /// micro, written as "µ" (U+00B5). An unknown symbol is ignored with a warning. An empty list turns prefixing
    /// off: values are written unscaled in the bare unit.
    ///
    /// Reads back the prefixes in effect, sorted by ascending power of ten, without duplicates or unknown symbols,
    /// and with micro as "µ" (U+00B5). Assign \c undefined to restore the default.
    Q_PROPERTY(QStringList allowedPrefixes READ allowedPrefixes WRITE setAllowedPrefixes RESET resetAllowedPrefixes NOTIFY allowedPrefixesChanged)
    /// \brief Where the prefixed unit is written. Default: \c AxisLabel.
    ///
    /// Ignored with \c prefixMode \c PerTick, which always writes the unit on the tick labels.
    Q_PROPERTY(UnitPosition unitPosition READ unitPosition WRITE setUnitPosition NOTIFY unitPositionChanged)

public:
    /// \brief Rule that picks the unit prefix.
    enum PrefixMode {
        /// \brief The allowed prefix with the largest power of ten at which the largest visible major tick is still
        /// at least 1, or the smallest allowed prefix when none qualifies, shared by all tick labels. Without visible
        /// major ticks, the viewport bounds take their place.
        LargestMagnitude,
        /// \brief \c fixedPrefix, shared by all tick labels at every zoom level.
        Fixed,
        /// \brief The result of \c customPrefix, shared by all tick labels.
        Custom,
        /// \brief The \c LargestMagnitude rule applied to each tick label and each \c formatValue() readout on its
        /// own, such as "500 mm, 1.0 m, 1.5 m".
        ///
        /// The unit is always on the tick labels, whatever \c unitPosition says, and \c label.unitText is empty.
        /// Decimals follow the tick step in each label's own prefix. An explicit tick that this step would round shows
        /// up to three significant digits of its own value, as in "4.5 V, 500 kV". A zero tick takes the prefix of the
        /// tick step, as in "0 mm, 2 mm, 4 mm", and a zero readout the prefix of its resolution. On a logarithmic axis
        /// each decade is a plain number in its own prefix: "1 mm, 10 mm, 100 mm, 1 m". \c allowedPrefixes applies
        /// to each label, and \c customPrefix is not called.
        PerTick,
    };
    Q_ENUM(PrefixMode)

    /// \brief Where the prefixed unit is written.
    enum UnitPosition {
        /// \brief The axis label shows the prefixed unit through \c label.unitText, and the tick labels show only
        /// numbers.
        AxisLabel,
        /// \brief Each tick label is followed by a space and the prefixed unit, such as "10 mm", or "10³ mm" on a
        /// logarithmic axis, and \c label.unitText is empty. An empty prefixed unit adds nothing.
        TickLabels,
    };
    Q_ENUM(UnitPosition)

    /// \brief Constructs a UnitTickLabelFormatter with the given \a parent.
    explicit UnitTickLabelFormatter(QObject* parent = nullptr);

    /// \brief Returns the base unit symbol.
    QString unit() const;
    /// \brief Sets the base unit symbol to \a unit.
    void setUnit(const QString& unit);

    /// \brief Returns the rule that picks the unit prefix.
    PrefixMode prefixMode() const;
    /// \brief Sets the rule that picks the unit prefix to \a mode.
    void setPrefixMode(PrefixMode mode);

    /// \brief Returns the unit prefix symbol used with \c prefixMode \c Fixed.
    QString fixedPrefix() const;
    /// \brief Sets the unit prefix symbol used with \c prefixMode \c Fixed to \a symbol; an unknown symbol is
    /// ignored with a warning.
    void setFixedPrefix(const QString& symbol);

    /// \brief Returns the JavaScript callback that picks the unit prefix with \c prefixMode \c Custom.
    QJSValue customPrefix() const;
    /// \brief Sets the JavaScript callback that picks the unit prefix with \c prefixMode \c Custom to \a callback.
    void setCustomPrefix(const QJSValue& callback);

    /// \brief Returns the allowed unit prefix symbols in effect, sorted by ascending power of ten.
    QStringList allowedPrefixes() const;
    /// \brief Sets the allowed unit prefix symbols to \a symbols; unknown symbols are ignored with a warning.
    void setAllowedPrefixes(const QStringList& symbols);
    /// \brief Restores every power-of-1000 prefix from quecto to quetta, and the bare unit.
    void resetAllowedPrefixes();

    /// \brief Returns where the prefixed unit is written.
    UnitPosition unitPosition() const;
    /// \brief Sets where the prefixed unit is written to \a position.
    void setUnitPosition(UnitPosition position);

signals:
    /// \brief Emitted when the unit property changes.
    void unitChanged();
    /// \brief Emitted when the prefixMode property changes.
    void prefixModeChanged();
    /// \brief Emitted when the fixedPrefix property changes.
    void fixedPrefixChanged();
    /// \brief Emitted when the customPrefix property changes.
    void customPrefixChanged();
    /// \brief Emitted when the allowedPrefixes property changes.
    void allowedPrefixesChanged();
    /// \brief Emitted when the unitPosition property changes.
    void unitPositionChanged();

protected:
    /// \brief Returns a numeric string for \a value, precision matched to \a tickStep.
    QString doFormat(qreal value, qreal tickStep) const override;
    /// \brief Returns a decade tick as a superscript power of ten, for example "10²" for 100.
    QString doFormatLogTick(qreal value) const override;
    /// \brief Returns a numeric string for \a value with \c decimals() places, or matched to \a tickStep while
    /// automatic.
    QString doFormatTick(qreal value, qreal tickStep) const override;
    /// \brief Returns the tick labels in the shared unit prefix of \a tickSet, with the prefixed unit as unit text or
    /// on each tick label, as \c unitPosition says, or each in its own prefix with \c prefixMode \c PerTick.
    TickSetLabels doFormatTicks(const TickSet& tickSet) const override;
    /// \brief Returns \a value in the unit prefix of \a tickSetFormat, or in its own prefix with \c prefixMode
    /// \c PerTick, followed by a space and the prefixed unit, such as "12.3 mm".
    QString doFormatValue(qreal value, qreal resolution, const TickSetFormat& tickSetFormat) const override;

private:
    void applyAllowedPrefixes(const QList<Internal::UnitPrefix>& prefixes);
    Internal::UnitPrefix sharedPrefix(const TickSet& tickSet) const;
    Internal::UnitPrefix ownPrefix(qreal value, qreal precision) const;
    TickSetLabels perTickLabels(const TickSet& tickSet) const;
    std::optional<Internal::UnitPrefix> callCustomPrefix(const TickSet& tickSet) const;

    QString unit_;
    PrefixMode prefixMode_{LargestMagnitude};
    Internal::UnitPrefix fixedPrefix_;
    QJSValue customPrefix_;
    QList<Internal::UnitPrefix> allowedPrefixes_;
    UnitPosition unitPosition_{AxisLabel};
};

} // namespace QAccelPlot
