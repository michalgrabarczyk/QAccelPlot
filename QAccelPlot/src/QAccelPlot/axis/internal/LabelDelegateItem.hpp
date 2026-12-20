//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#pragma once

#include <QPointer>
#include <QQmlComponent>
#include <QQuickItem>

namespace QAccelPlot::Internal {

/// \brief The instance of a \c label.delegate, owned by the item whose label it replaces.
class LabelDelegateItem {
public:
    /// \brief Returns the current instance, or \c nullptr when there is none.
    [[nodiscard]] QQuickItem* item() const;

    /// \brief Replaces the instance with one created from \a delegate as a child item of \a owner.
    ///
    /// The previous instance is hidden and deleted later. \c parent is passed to the new instance as an
    /// initial property, so its anchors and bindings see \a owner on first evaluation. A \c nullptr
    /// \a delegate leaves no instance. Warns, naming \a ownerType, and leaves no instance when there is
    /// no QML context or \a delegate doesn't create an Item.
    void recreate(QQmlComponent* delegate, QQuickItem* owner, const char* ownerType);

private:
    QPointer<QQuickItem> item_;
};

} // namespace QAccelPlot::Internal
