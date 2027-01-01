//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//

// Renders every Class_property.qml in a scene directory to Class_property.webp in an output directory.

#include <QCoreApplication>
#include <QDeadlineTimer>
#include <QDir>
#include <QEventLoop>
#include <QGuiApplication>
#include <QHoverEvent>
#include <QImage>
#include <QLocale>
#include <QQmlComponent>
#include <QQmlEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QtDebug>

#include <memory>

namespace {

// Items with this objectName are drawn as if the mouse cursor were over them.
constexpr auto kHoveredObjectName = "hovered";
constexpr auto kExposeTimeoutMs = 5000;
constexpr auto kExposePollMs = 10;

/// \brief Renders the scene at \a scenePath to \a imagePath. Returns whether it succeeded.
bool renderScene(QQmlEngine& engine, const QString& scenePath, const QString& imagePath)
{
    auto component = QQmlComponent(&engine, QUrl::fromLocalFile(scenePath));
    auto root = std::unique_ptr<QObject>(component.create());
    auto* scene = qobject_cast<QQuickItem*>(root.get());
    if (!scene) {
        qCritical().noquote() << component.errorString();
        return false;
    }

    auto window = QQuickWindow{};
    // Keeps the real mouse cursor from hovering the scene.
    window.setFlags(window.flags() | Qt::WindowTransparentForInput | Qt::WindowDoesNotAcceptFocus);
    window.resize(scene->size().toSize());
    scene->setParentItem(window.contentItem());
    const auto hoveredItems = scene->findChildren<QQuickItem*>(QLatin1String(kHoveredObjectName));
    for (auto* item : hoveredItems) {
        auto event = QHoverEvent(QEvent::HoverEnter, QPointF{1.0, 1.0}, QPointF{1.0, 1.0}, QPointF{});
        QCoreApplication::sendEvent(item, &event);
    }

    // grabWindow() renders a hidden window without its device pixel ratio.
    window.show();
    const auto deadline = QDeadlineTimer(kExposeTimeoutMs);
    while (!window.isExposed() && !deadline.hasExpired()) {
        QCoreApplication::processEvents(QEventLoop::AllEvents, kExposePollMs);
    }

    // The first grab sizes the axes and plot area; changes they queue are applied before the second one.
    window.grabWindow();
    QCoreApplication::processEvents();
    const auto image = window.grabWindow();
    scene->setParentItem(nullptr);

    // Quality 100 selects lossless WebP.
    if (image.isNull() || !image.save(imagePath, nullptr, 100)) {
        qCritical().noquote() << "Cannot render" << scenePath << "to" << imagePath;
        return false;
    }
    return true;
}

} // namespace

int main(int argc, char* argv[])
{
    // Two image pixels per logical pixel, on any screen, keep the images sharp on high-density displays.
    qputenv("QT_ENABLE_HIGHDPI_SCALING", "0");
    qputenv("QT_SCALE_FACTOR", "2");
    QLocale::setDefault(QLocale::c());

    const auto application = QGuiApplication(argc, argv);
    const auto arguments = QCoreApplication::arguments();
    if (arguments.size() != 3) {
        qCritical("Usage: QAccelPlotApiImages <scene directory> <output directory>");
        return 1;
    }

    const auto scenes = QDir(arguments.at(1));
    const auto output = QDir(arguments.at(2));
    auto engine = QQmlEngine{};
    auto succeeded = true;
    // Only scenes have an underscore in their name; other files are components they share.
    const auto sceneFiles = scenes.entryInfoList({QStringLiteral("*_*.qml")}, QDir::Files, QDir::Name);
    for (const auto& file : sceneFiles) {
        succeeded = renderScene(engine, file.absoluteFilePath(), output.absoluteFilePath(file.baseName() + QStringLiteral(".webp"))) && succeeded;
    }
    return succeeded ? 0 : 1;
}
