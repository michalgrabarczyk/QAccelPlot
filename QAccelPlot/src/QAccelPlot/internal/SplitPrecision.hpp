//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QVector2D>

#include <cstddef>
#include <vector>

namespace QAccelPlot::Internal {

/// \brief A double carried to the GPU as two floats, \c high + \c low.
///
/// shaders/split_precision.glsl subtracts two of them part by part, which resolves differences
/// far below the float spacing of \c high.
struct SplitPrecisionValue {
    float high{0.0f}; ///< \brief The value rounded to float.
    float low{0.0f};  ///< \brief The remainder of the value minus \c high, rounded to float.
};

/// \brief Returns \a value split into a float high part and the float remainder.
///
/// A value that is not finite as a float (NaN, infinite, or beyond the float range) keeps that
/// high part and a zero low part.
SplitPrecisionValue splitPrecision(double value);

/// \brief Returns \a value split by \c splitPrecision() as the (high, low) pair of a shader uniform.
QVector2D splitPrecisionUniform(double value);

/// \brief Returns \a count values from \a values split by \c splitPrecision(), interleaved as high, low.
std::vector<float> splitPrecisionValues(const double* values, std::size_t count);

} // namespace QAccelPlot::Internal
