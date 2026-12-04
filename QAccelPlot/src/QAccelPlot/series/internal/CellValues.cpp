//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/CellValues.hpp"

#include "QAccelPlot/internal/PreciseOrFloat.hpp"

#include <utility>

namespace QAccelPlot::Internal {

void CellValues::assign(std::vector<float>&& values)
{
    floats_ = std::move(values);
    precise_ = {};
    isPrecise_ = false;
}

void CellValues::assign(std::vector<double>&& values)
{
    precise_ = std::move(values);
    floats_ = {};
    isPrecise_ = true;
}

std::size_t CellValues::size() const noexcept
{
    return isPrecise_ ? precise_.size() : floats_.size();
}

bool CellValues::empty() const noexcept
{
    return size() == 0;
}

bool CellValues::isPrecise() const noexcept
{
    return isPrecise_;
}

const float* CellValues::floats() const noexcept
{
    return isPrecise_ ? nullptr : floats_.data();
}

const double* CellValues::precise() const noexcept
{
    return isPrecise_ ? precise_.data() : nullptr;
}

double CellValues::at(const std::size_t index) const noexcept
{
    return preciseOrFloat(precise(), floats(), index);
}

int CellValues::floatsPerValue() const noexcept
{
    return isPrecise_ ? 2 : 1;
}

} // namespace QAccelPlot::Internal
