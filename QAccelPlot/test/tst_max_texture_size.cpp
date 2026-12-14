//
// SPDX-FileCopyrightText: 2026 Michal Grabarczyk
// SPDX-License-Identifier: MIT
//
#include "QAccelPlot/internal/MaxTextureSize.hpp"

#include <QMutex>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QQuickWindow>
#include <QSGRendererInterface>
#include <QtTest/QtTest>

namespace {

struct RenderThreadLimits {
    int openGl = 0;
    int reported = 0;
};

} // namespace

// Checks that the texture limit QAccelPlot sizes data textures by is the GPU's real limit, not a
// guess, in every build mode (public or private Qt API) and Qt version.
class MaxTextureSizeTest : public QObject {
    Q_OBJECT

private slots:
    void matchesOpenGlLimit();
};

void MaxTextureSizeTest::matchesOpenGlLimit()
{
    auto window = QQuickWindow{};
    window.resize(64, 64);
    auto mutex = QMutex{};
    auto limits = std::optional<RenderThreadLimits>{};
    // Series read the limit while the scene graph syncs, on the render thread with the context current.
    connect(
        &window, &QQuickWindow::beforeRendering, &window,
        [&window, &mutex, &limits]() {
            auto* context = QOpenGLContext::currentContext();
            if (!context || window.rendererInterface()->graphicsApi() != QSGRendererInterface::OpenGL) {
                return;
            }
            auto openGlLimit = GLint{0};
            context->functions()->glGetIntegerv(GL_MAX_TEXTURE_SIZE, &openGlLimit);
            const auto reported = QAccelPlot::Internal::maxTextureSize(&window);
            const auto locker = QMutexLocker{&mutex};
            limits = RenderThreadLimits{openGlLimit, reported};
        },
        Qt::DirectConnection);
    window.show();
    QVERIFY(QTest::qWaitForWindowExposed(&window));
    QVERIFY(!window.grabWindow().isNull());
    if (window.rendererInterface()->graphicsApi() != QSGRendererInterface::OpenGL) {
        QSKIP("The window does not render with OpenGL; set QSG_RHI_BACKEND=opengl");
    }

    const auto locker = QMutexLocker{&mutex};
    QVERIFY2(limits.has_value(), "The window did not render with a current OpenGL context");
    QVERIFY(limits->openGl > 0);
    QCOMPARE(limits->reported, limits->openGl);
    // The GUI thread, as used by image export, gets the same limit.
    QCOMPARE(QAccelPlot::Internal::maxTextureSize(&window), limits->openGl);
}

int main(int argc, char* argv[])
{
    // The override would hide the queried limit.
    qunsetenv("QACCELPLOT_MAX_TEXTURE_SIZE");
    auto app = QGuiApplication{argc, argv};
    auto test = MaxTextureSizeTest{};
    return QTest::qExec(&test, argc, argv);
}

#include "tst_max_texture_size.moc"
