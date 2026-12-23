

# File ResettableValue.hpp

[**File List**](files.md) **>** [**internal**](dir_78f1acf6f1aae410b1e370fefb18a5f4.md) **>** [**ResettableValue.hpp**](ResettableValue_8hpp.md)

[Go to the documentation of this file](ResettableValue_8hpp.md)


```C++
//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include "QAccelPlot/MathUtils.hpp"

#include <optional>
#include <type_traits>
#include <utility>

namespace QAccelPlot::Internal {

template <typename T> class ResettableValue {
public:
    explicit ResettableValue(T fallback = T{});

    [[nodiscard]] const T& value() const;

    [[nodiscard]] bool isSet() const;

    bool set(const T& value);

    bool reset();

    bool setFallback(const T& fallback);

private:
    static bool equal(const T& left, const T& right);

    std::optional<T> explicit_;
    T fallback_;
};

template <typename T>
ResettableValue<T>::ResettableValue(T fallback)
    : fallback_(std::move(fallback))
{
}

template <typename T> const T& ResettableValue<T>::value() const
{
    return explicit_ ? *explicit_ : fallback_;
}

template <typename T> bool ResettableValue<T>::isSet() const
{
    return explicit_.has_value();
}

template <typename T> bool ResettableValue<T>::set(const T& value)
{
    if (explicit_ && equal(*explicit_, value)) {
        return false;
    }
    const auto changed = !equal(this->value(), value);
    explicit_ = value;
    return changed;
}

template <typename T> bool ResettableValue<T>::reset()
{
    if (!explicit_) {
        return false;
    }
    const auto changed = !equal(*explicit_, fallback_);
    explicit_.reset();
    return changed;
}

template <typename T> bool ResettableValue<T>::setFallback(const T& fallback)
{
    if (equal(fallback_, fallback)) {
        return false;
    }
    fallback_ = fallback;
    return !explicit_;
}

template <typename T> bool ResettableValue<T>::equal(const T& left, const T& right)
{
    if constexpr (std::is_floating_point_v<T>) {
        return nearlyEqual(left, right);
    } else {
        return left == right;
    }
}

} // namespace QAccelPlot::Internal
```


