//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/series/internal/CellValues.hpp"

#include <algorithm>
#include <utility>

namespace QAccelPlot::Internal {

void CellValues::assign(std::vector<float>&& values)
{
    floats_.assign(std::move(values));
    doubles_ = {};
    isDouble_ = false;
}

void CellValues::assign(std::vector<double>&& values)
{
    doubles_.assign(std::move(values));
    floats_ = {};
    isDouble_ = true;
}

void CellValues::append(const float* values, const std::size_t count)
{
    if (isDouble_) {
        std::copy_n(values, count, doubles_.extend(count));
    } else {
        std::copy_n(values, count, floats_.extend(count));
    }
}

void CellValues::append(const double* values, const std::size_t count)
{
    if (!isDouble_) {
        assign(std::vector<double>(floats_.data(), floats_.data() + floats_.size()));
    }
    std::copy_n(values, count, doubles_.extend(count));
}

void CellValues::dropFront(const std::size_t count)
{
    if (isDouble_) {
        doubles_.dropFront(count);
    } else {
        floats_.dropFront(count);
    }
}

void CellValues::truncate(const std::size_t count)
{
    if (isDouble_) {
        doubles_.truncate(count);
    } else {
        floats_.truncate(count);
    }
}

std::size_t CellValues::size() const noexcept
{
    return isDouble_ ? doubles_.size() : floats_.size();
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

double CellValues::at(const std::size_t index) const noexcept
{
    return isDouble_ ? doubles_.data()[index] : static_cast<double>(floats_.data()[index]);
}

int CellValues::floatsPerValue() const noexcept
{
    return isDouble_ ? 2 : 1;
}

} // namespace QAccelPlot::Internal
