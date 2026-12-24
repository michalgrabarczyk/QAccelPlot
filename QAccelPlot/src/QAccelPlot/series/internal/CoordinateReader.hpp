//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QString>
#include <QVariant>
#include <QtGlobal>

namespace QAccelPlot::Internal {

/// \brief Reads the coordinates in a QML list of data points, and logs a warning for the first unreadable one.
///
/// Use one reader per list.
class CoordinateReader {
public:
    /// \brief Constructs a reader whose warning starts with \a seriesName.
    explicit CoordinateReader(const char* seriesName);

    /// \brief Returns coordinate \a key of data point \a index as a double.
    ///
    /// A date is its milliseconds since the Unix epoch. An unset or null \a value is \a missing.
    /// Any other \a value that is not a number is NaN.
    double read(const QVariant& value, const QString& key, qsizetype index, double missing);

private:
    const char* seriesName_;
    bool warned_ = false;
};

} // namespace QAccelPlot::Internal
