//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/CellValues.hpp"

#include <utility>

namespace QAccelPlot::Internal {

void CellValues::assign(std::vector<float>&& values)
{
    floats_ = std::move(values);
    doubles_ = {};
    isDouble_ = false;
}

void CellValues::assign(std::vector<double>&& values)
{
    doubles_ = std::move(values);
    floats_ = {};
    isDouble_ = true;
}

std::size_t CellValues::size() const noexcept
{
    return isDouble_ ? doubles_.size() : floats_.size();
}

bool CellValues::empty() const noexcept
{
    return size() == 0;
}

bool CellValues::isDouble() const noexcept
{
    return isDouble_;
}

const float* CellValues::floats() const noexcept
{
    return isDouble_ ? nullptr : floats_.data();
}

const double* CellValues::doubles() const noexcept
{
    return isDouble_ ? doubles_.data() : nullptr;
}

NumberView CellValues::view() const noexcept
{
    return NumberView{doubles(), floats(), 1};
}

double CellValues::at(const std::size_t index) const noexcept
{
    return isDouble_ ? doubles_[index] : static_cast<double>(floats_[index]);
}

int CellValues::floatsPerValue() const noexcept
{
    return isDouble_ ? 2 : 1;
}

} // namespace QAccelPlot::Internal
