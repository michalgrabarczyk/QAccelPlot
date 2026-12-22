#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
# Example component unit tests and visual tests.
#
include("${CMAKE_SOURCE_DIR}/cmake/QAccelPlotTestHelpers.cmake")

# ── Component unit tests ──────────────────────────────────────────────────────
add_qaccelplot_standalone_test(tst_screenshot_capture
    examples
    tst_screenshot_capture.cpp
    "${CMAKE_SOURCE_DIR}/examples/common/src/ExampleUtils.cpp"
)
target_include_directories(tst_screenshot_capture PRIVATE "${CMAKE_SOURCE_DIR}/examples/common/include")
target_link_libraries(tst_screenshot_capture PRIVATE Qt6::Quick)
# Keep the context-affinity assertion active in Release CI builds too.
target_compile_definitions(tst_screenshot_capture PRIVATE QT_FORCE_ASSERTS)

add_qaccelplot_standalone_test(tst_generation_worker
    examples
    tst_generation_worker.cpp
)
target_include_directories(tst_generation_worker PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

add_qaccelplot_test(tst_performance_generators
    examples
    tst_performance_generators.cpp
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/DatasetParts.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/GalaxyGenerator.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/Ingestion.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/InterferenceGenerator.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/ParallelFor.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/PlasmaGenerator.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/SineLookup.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/SineWaveGenerator.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/SpectrogramGenerator.cpp"
)
target_include_directories(tst_performance_generators PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

add_qaccelplot_test(tst_series_feeder
    examples
    tst_series_feeder.cpp
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/DatasetParts.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/FrameMetricsRecorder.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/Ingestion.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/PageScene.cpp"
)
target_include_directories(tst_series_feeder PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

add_qaccelplot_standalone_test(tst_display_options
    examples
    tst_display_options.cpp
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/DisplayOptions.cpp"
)
target_include_directories(tst_display_options PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

add_qaccelplot_standalone_test(tst_benchmark_options
    examples
    tst_benchmark_options.cpp
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/BenchmarkOptions.cpp"
)
target_include_directories(tst_benchmark_options PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

add_qaccelplot_standalone_test(tst_benchmark
    examples
    tst_benchmark.cpp
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/BenchmarkCollector.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/BenchmarkReport.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/CapacityRamp.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/FrameMetricsRecorder.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/SnapshotMetrics.cpp"
)
target_include_directories(tst_benchmark PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

add_qaccelplot_standalone_test(tst_frame_metrics_recorder
    examples
    tst_frame_metrics_recorder.cpp
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/BenchmarkReport.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/CapacityRamp.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/FrameMetricsRecorder.cpp"
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src/SnapshotMetrics.cpp"
)
target_include_directories(tst_frame_metrics_recorder PRIVATE
    "${CMAKE_SOURCE_DIR}/examples/showcases/performance/src"
)

# ── Visual tests (screenshot capture + validation) ────────────────────────────
if(QACCELPLOT_BUILD_VISUAL_TESTS)
    # Scenario names are described in cmake/QAccelPlotTestHelpers.cmake.
    add_qaccelplot_example_visual_tests(QAccelPlotExampleQuickstart             quickstart)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleAxisLabels             axis_labels PAGES painted delegate)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleMultipleAxes           multiple_axes PAGES dualScale multiRate sharedTime)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleTickFormats            tick_formats PAGES dateTime logarithmic categories)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleUnitTickLabels         unit_tick_labels PAGES axisLabel tickLabels perTick)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleRealtime               realtime)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleLockFreeQueue          lock_free_queue)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleExport                 export)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleMissingData            missing_data)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleAnnotations            annotations)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleMeasurementTools       measurement_tools)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleDataInspection         data_inspection)
    add_qaccelplot_example_visual_tests(QAccelPlotExamplePointCloud             point_cloud)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleHeatmap                heatmap PAGES interference logBins microscope)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleParametricCurves       parametric_curves)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleStateTimeline          state_timeline)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleBarChart               bar_chart)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleBands                  bands PAGES forecast rollingStats)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleErrorBars              error_bars PAGES measurements groupedBars)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleCandlestick            candlestick)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleHistogram              histogram)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleStepLines              step_lines PAGES modes setPoint)
    add_qaccelplot_example_visual_tests(QAccelPlotExamplePerformance            performance PAGES lineCurve pointCloud rectangleSeries barSeries heatmapSeries)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleVibrationMonitoring    vibration_monitoring)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleLineStyles             line_styles)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleMarkers                markers)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleEffects                effects)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleGradients              gradients)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleTransitions            transitions)
    add_qaccelplot_example_visual_tests(QAccelPlotExampleTheming                theming)

    add_qaccelplot_example_visual_scenario(QAccelPlotExampleTheming theming light
        ARGS --light-theme
    )
endif()

find_package(Python3 COMPONENTS Interpreter QUIET)
if(Python3_Interpreter_FOUND)
    add_test(
        NAME tst_validate_capture
        COMMAND "${Python3_EXECUTABLE}" "${CMAKE_CURRENT_SOURCE_DIR}/visual/tst_validate_capture.py"
    )
    # Offline checks of the visual tooling: no screenshots are captured.
    set_tests_properties(tst_validate_capture PROPERTIES
        LABELS "unit-test;unit-test-examples"
    )
endif()
