//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/axis/internal/LabelDelegateItem.hpp"
#include "QAccelPlot/QAccelPlotLogging.hpp"

#include <QQmlContext>
#include <QVariant>

namespace QAccelPlot::Internal {

QQuickItem* LabelDelegateItem::item() const
{
    return item_;
}

void LabelDelegateItem::recreate(QQmlComponent* delegate, QQuickItem* owner, const char* ownerType)
{
    if (item_) {
        // Unparenting would re-evaluate the delegate's parent bindings against null.
        item_->setVisible(false);
        item_->deleteLater();
        item_ = nullptr;
    }
    if (!delegate) {
        return;
    }
    auto* context = delegate->creationContext();
    if (!context) {
        context = qmlContext(owner);
    }
    if (!context) {
        qCWarning(lcQAccelPlot) << ownerType << "label.delegate needs a QML context";
        return;
    }
    // Passing the parent up front lets the delegate's anchors and bindings see it on first evaluation.
    auto* object = delegate->createWithInitialProperties({{QStringLiteral("parent"), QVariant::fromValue<QObject*>(owner)}}, context);
    auto* item = qobject_cast<QQuickItem*>(object);
    if (!item) {
        qCWarning(lcQAccelPlot) << ownerType << "label.delegate must create an Item:" << delegate->errorString();
        delete object;
        return;
    }
    item->setParent(owner);
    item_ = item;
}

} // namespace QAccelPlot::Internal
