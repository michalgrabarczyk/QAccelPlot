#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
qaccelplot_add_example(Performance
    SOURCES
        src/BarSeriesFeed.cpp
        src/BenchmarkCollector.cpp
        src/BenchmarkOptions.cpp
        src/BenchmarkReport.cpp
        src/BenchmarkRunner.cpp
        src/CapacityRamp.cpp
        src/Clocks.cpp
        src/DatasetParts.cpp
        src/DisplayController.cpp
        src/DisplayOptions.cpp
        src/FrameMetricsRecorder.cpp
        src/FrameMetricsReporter.cpp
        src/GalaxyGenerator.cpp
        src/HeatmapSeriesFeed.cpp
        src/Ingestion.cpp
        src/InterferenceGenerator.cpp
        src/LineCurveFeed.cpp
        src/PageScene.cpp
        src/ParallelFor.cpp
        src/PlasmaGenerator.cpp
        src/PointCloudFeed.cpp
        src/RectangleSeriesFeed.cpp
        src/ShowcaseController.cpp
        src/SineLookup.cpp
        src/SineWaveGenerator.cpp
        src/SnapshotMetrics.cpp
        src/SpectrogramGenerator.cpp
        src/main.cpp
    QML_FILES
        qml/BarSeriesOptions.qml
        qml/BarSeriesPage.qml
        qml/BarSeriesSettings.qml
        qml/ControlPanel.qml
        qml/HeatmapSeriesOptions.qml
        qml/HeatmapSeriesPage.qml
        qml/HeatmapSeriesSettings.qml
        qml/LineCurveOptions.qml
        qml/LineCurvePage.qml
        qml/LineCurveSettings.qml
        qml/MetricsPanel.qml
        qml/OptionChoice.qml
        qml/OptionSwitch.qml
        qml/PageSettings.qml
        qml/PointCloudOptions.qml
        qml/PointCloudPage.qml
        qml/PointCloudSettings.qml
        qml/RectangleSeriesOptions.qml
        qml/RectangleSeriesPage.qml
        qml/RectangleSeriesSettings.qml
        qml/main.qml
)

# GPU time comes from QRhi, whose header is on the include path only through the private Gui
# module, and Qt Quick collects GPU timestamps from Qt 6.6 on. Elsewhere the GPU row reads n/a.
if(QACCELPLOT_USE_QT_PRIVATE_API AND TARGET Qt6::GuiPrivate AND Qt6_VERSION VERSION_GREATER_EQUAL 6.6)
    target_link_libraries(QAccelPlotExamplePerformance PRIVATE Qt6::GuiPrivate)
    target_compile_definitions(QAccelPlotExamplePerformance PRIVATE QACCELPLOT_LAB_GPU_TIME=1)
endif()
