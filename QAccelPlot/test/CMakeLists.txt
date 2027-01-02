#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
# QAccelPlot library unit tests.
#
# Visual acceptance tests for example applications live in examples/test/.
#
include("${CMAKE_SOURCE_DIR}/cmake/QAccelPlotTestHelpers.cmake")

add_qaccelplot_test(tst_graphics_context     core tst_graphics_context.cpp)
add_qaccelplot_test(tst_software_backend     core tst_software_backend.cpp)
add_qaccelplot_test(tst_axis_tick_painter    core tst_axis_tick_painter.cpp)
add_qaccelplot_test(tst_calendar_ticks       core tst_calendar_ticks.cpp)
add_qaccelplot_test(tst_grid_node            core tst_grid_node.cpp)
add_qaccelplot_test(tst_spatial_grid         core tst_spatial_grid.cpp)
add_qaccelplot_test(tst_data_point_store     core tst_data_point_store.cpp)
add_qaccelplot_test(tst_range                core tst_range.cpp)
add_qaccelplot_test(tst_spatial_grid_memory  core tst_spatial_grid_memory.cpp)
add_qaccelplot_test(tst_hover_index_budget   core tst_hover_index_budget.cpp)
add_qaccelplot_test(tst_data_point_hover     core tst_data_point_hover.cpp)
add_qaccelplot_test(tst_categories           core tst_categories.cpp)
add_qaccelplot_test(tst_uncategorized_data_points core tst_uncategorized_data_points.cpp)
add_qaccelplot_test(tst_formatters           core tst_formatters.cpp)
add_qaccelplot_test(tst_unit_tick_label_formatter core tst_unit_tick_label_formatter.cpp)
add_qaccelplot_test(tst_transitions          core tst_transitions.cpp)
add_qaccelplot_test(tst_transition_runner    core tst_transition_runner.cpp)
add_qaccelplot_test(tst_axis_mapping         core tst_axis_mapping.cpp)
add_qaccelplot_test(tst_axis_pixel           core tst_axis_pixel.cpp)
add_qaccelplot_test(tst_axis_layout          core tst_axis_layout.cpp)
add_qaccelplot_test(tst_range_gesture        core tst_range_gesture.cpp)
add_qaccelplot_test(tst_axis_ticker          core tst_axis_ticker.cpp)
add_qaccelplot_test(tst_axis_label           core tst_axis_label.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_axis_label PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_axis_label)
add_qaccelplot_test(tst_plot_appearance      core tst_plot_appearance.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_plot_appearance PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_plot_appearance)
add_qaccelplot_test(tst_plot_interaction     core tst_plot_interaction.cpp)
# Assigns interaction flags from QML, so it needs the QML module plugin.
target_link_libraries(tst_plot_interaction PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_plot_interaction)
add_qaccelplot_test(tst_aspect_lock          core tst_aspect_lock.cpp)
add_qaccelplot_test(tst_axis_limits          core tst_axis_limits.cpp)
add_qaccelplot_test(tst_axis_auto_scroll     core tst_axis_auto_scroll.cpp)
# Sets the grouped property from QML, so it needs the QML module plugin.
target_link_libraries(tst_axis_auto_scroll PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_axis_auto_scroll)
add_qaccelplot_test(tst_axis_log_viewport    core tst_axis_log_viewport.cpp)
# Declares axes in QML, so it needs the QML module plugin.
target_link_libraries(tst_axis_log_viewport PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_axis_log_viewport)
add_qaccelplot_test(tst_rectangle_zoom       core tst_rectangle_zoom.cpp)
add_qaccelplot_test(tst_rectangle_zoom_rendering core tst_rectangle_zoom_rendering.cpp)
target_link_libraries(tst_rectangle_zoom_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_rectangle_zoom_rendering)
add_qaccelplot_standalone_test(tst_math_utils core tst_math_utils.cpp)
target_include_directories(tst_math_utils PRIVATE "${CMAKE_SOURCE_DIR}/QAccelPlot/src")
add_qaccelplot_test(tst_gradient_coordinates core tst_gradient_coordinates.cpp)
add_qaccelplot_test(tst_gradient_value_range core tst_gradient_value_range.cpp)
add_qaccelplot_test(tst_gradient_range_rendering core tst_gradient_range_rendering.cpp)
add_qaccelplot_test(tst_gradient_effect_threads core tst_gradient_effect_threads.cpp)
add_qaccelplot_test(tst_gradient_alpha       core tst_gradient_alpha.cpp)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_gradient_alpha PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_gradient_alpha)
add_qaccelplot_test(tst_gradient_log_interpolation core tst_gradient_log_interpolation.cpp)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_gradient_log_interpolation PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_gradient_log_interpolation)
add_qaccelplot_test(tst_line_curve_data      core tst_line_curve_data.cpp)
add_qaccelplot_test(tst_line_curve_gaps      core tst_line_curve_gaps.cpp)
add_qaccelplot_test(tst_line_curve_rendering core tst_line_curve_rendering.cpp)
add_qaccelplot_test(tst_line_curve_hover     core tst_line_curve_hover.cpp)
add_qaccelplot_test(tst_render_origin_precision core tst_render_origin_precision.cpp)
add_qaccelplot_test(tst_line_curve_transitions core tst_line_curve_transitions.cpp)
add_qaccelplot_test(tst_material_comparison  core tst_material_comparison.cpp)
add_qaccelplot_test(tst_line_curve_point_renderer core tst_line_curve_point_renderer.cpp)
add_qaccelplot_test(tst_line_curve_line_renderer core tst_line_curve_line_renderer.cpp)
add_qaccelplot_test(tst_line_curve_steps     core tst_line_curve_steps.cpp)
add_qaccelplot_test(tst_line_curve_joins     core tst_line_curve_joins.cpp)
add_qaccelplot_test(tst_line_curve_append    core tst_line_curve_append.cpp)
add_qaccelplot_test(tst_long_line_segments   core tst_long_line_segments.cpp)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_long_line_segments PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_long_line_segments)
add_qaccelplot_test(tst_marker_shapes        core tst_marker_shapes.cpp)
add_qaccelplot_test(tst_rectangle_series_data  core tst_rectangle_series_data.cpp)
add_qaccelplot_test(tst_rectangle_hover      core tst_rectangle_hover.cpp)
add_qaccelplot_test(tst_rectangle_series_rendering core tst_rectangle_series_rendering.cpp)
add_qaccelplot_test(tst_rect_vertex_cache    core tst_rect_vertex_cache.cpp)
add_qaccelplot_test(tst_bar_series_data      core tst_bar_series_data.cpp)
add_qaccelplot_test(tst_bar_hover            core tst_bar_hover.cpp)
add_qaccelplot_test(tst_bar_series_rendering core tst_bar_series_rendering.cpp)
add_qaccelplot_test(tst_bar_series_transitions core tst_bar_series_transitions.cpp)
add_qaccelplot_test(tst_band_series_data     core tst_band_series_data.cpp)
add_qaccelplot_test(tst_band_series_rendering core tst_band_series_rendering.cpp)
add_qaccelplot_test(tst_band_series_capacity core tst_band_series_capacity.cpp)
add_qaccelplot_test(tst_error_bar_series_data core tst_error_bar_series_data.cpp)
add_qaccelplot_test(tst_error_bar_series_rendering core tst_error_bar_series_rendering.cpp)
add_qaccelplot_test(tst_error_bar_series_transitions core tst_error_bar_series_transitions.cpp)
add_qaccelplot_test(tst_candlestick_series_data core tst_candlestick_series_data.cpp)
add_qaccelplot_test(tst_candlestick_series_rendering core tst_candlestick_series_rendering.cpp)
add_qaccelplot_test(tst_candlestick_series_transitions core tst_candlestick_series_transitions.cpp)
add_qaccelplot_test(tst_point_spatial_index  core tst_point_spatial_index.cpp)
add_qaccelplot_test(tst_point_cloud_data     core tst_point_cloud_data.cpp)
add_qaccelplot_test(tst_point_cloud_capacity core tst_point_cloud_capacity.cpp)
add_qaccelplot_test(tst_point_cloud_rendering core tst_point_cloud_rendering.cpp)
add_qaccelplot_test(tst_series_capacity      core tst_series_capacity.cpp)
add_qaccelplot_test(tst_data_texture_limit   core tst_data_texture_limit.cpp)
add_qaccelplot_test(tst_max_texture_size     core tst_max_texture_size.cpp)
add_qaccelplot_test(tst_point_cloud_transitions core tst_point_cloud_transitions.cpp)
add_qaccelplot_test(tst_fade_trail           core tst_fade_trail.cpp)
add_qaccelplot_test(tst_glow                 core tst_glow.cpp)
add_qaccelplot_test(tst_series_effects       core tst_series_effects.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_series_effects PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_series_effects)
add_qaccelplot_test(tst_opacity_animations   core tst_opacity_animations.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_opacity_animations PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_opacity_animations)
add_qaccelplot_test(tst_heatmap_series_data  core tst_heatmap_series_data.cpp)
add_qaccelplot_test(tst_heatmap_series_rendering core tst_heatmap_series_rendering.cpp)
add_qaccelplot_test(tst_heatmap_append       core tst_heatmap_append.cpp)
add_qaccelplot_test(tst_heatmap_append_rendering core tst_heatmap_append_rendering.cpp)
add_qaccelplot_test(tst_legend_model         core tst_legend_model.cpp)
add_qaccelplot_test(tst_line_styles          core tst_line_styles.cpp)
add_qaccelplot_test(tst_dash_line_rendering  core tst_dash_line_rendering.cpp)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_dash_line_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_dash_line_rendering)
add_qaccelplot_test(tst_data_anchor          core tst_data_anchor.cpp)
add_qaccelplot_test(tst_axis_rescale         core tst_axis_rescale.cpp)
add_qaccelplot_test(tst_data_fit_room        core tst_data_fit_room.cpp)
add_qaccelplot_test(tst_plot_series_data_ranges core tst_plot_series_data_ranges.cpp)
add_qaccelplot_test(tst_series_data_points   core tst_series_data_points.cpp)
add_qaccelplot_test(tst_plot_series_registration core tst_plot_series_registration.cpp)
add_qaccelplot_test(tst_default_series_axes core tst_default_series_axes.cpp)
# Loads QML scenes, so it needs the QML module plugin.
target_link_libraries(tst_default_series_axes PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_default_series_axes)
add_qaccelplot_test(tst_color_palette        core tst_color_palette.cpp)
add_qaccelplot_test(tst_colormap             core tst_colormap.cpp)
add_qaccelplot_test(tst_color_bar            core tst_color_bar.cpp)
add_qaccelplot_test(tst_property_notifications core tst_property_notifications.cpp)
add_qaccelplot_test(tst_resettable_properties core tst_resettable_properties.cpp)
# Assigns undefined from QML, so it needs the QML module plugin.
target_link_libraries(tst_resettable_properties PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_resettable_properties)
add_qaccelplot_test(tst_plot_rendering       core tst_plot_rendering.cpp)
add_qaccelplot_test(tst_series_opacity       core tst_series_opacity.cpp)
add_qaccelplot_test(tst_frame_work           core tst_frame_work.cpp)
# Instantiates Colormap from QML, so it needs the QML module plugin.
target_link_libraries(tst_colormap PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_colormap)
# Renders ColorBar and loads it inside Plot.qml, so it needs the QML module plugin.
target_link_libraries(tst_color_bar PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_color_bar)
# Sets marker groups from QML and loads Legend.qml, so it needs the QML module plugin.
target_link_libraries(tst_marker_shapes PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_marker_shapes)
# Loads Legend.qml to check QML-side palette defaults, so it needs the QML module plugin.
target_link_libraries(tst_color_palette PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_color_palette)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_plot_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_plot_rendering)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_series_opacity PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_series_opacity)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_frame_work PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_frame_work)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_rectangle_series_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_rectangle_series_rendering)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_bar_series_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_bar_series_rendering)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_line_curve_hover PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_line_curve_hover)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_band_series_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_band_series_rendering)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_error_bar_series_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_error_bar_series_rendering)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_candlestick_series_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_candlestick_series_rendering)
target_link_libraries(tst_line_curve_steps PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_line_curve_steps)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_heatmap_series_rendering PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_heatmap_series_rendering)
# Loads a QML object, so it needs the QML module plugin.
target_link_libraries(tst_heatmap_append PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_heatmap_append)
# Loads Plot.qml and its legend, so it needs the QML module plugin.
target_link_libraries(tst_legend_model PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_legend_model)

add_qaccelplot_test(tst_series_inspection  core tst_series_inspection.cpp)
add_qaccelplot_test(tst_inspection_row_model core tst_inspection_row_model.cpp)
add_qaccelplot_test(tst_plot_inspector     core tst_plot_inspector.cpp InspectionPlotRig.cpp)
# Loads the tooltip component, so it needs the QML module plugin.
target_link_libraries(tst_plot_inspector PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_plot_inspector)
add_qaccelplot_test(tst_selection_tool     core tst_selection_tool.cpp InspectionPlotRig.cpp)
add_qaccelplot_test(tst_heatmap_cell_selection core tst_heatmap_cell_selection.cpp)
# Reads the selection from QML, so it needs the QML module plugin.
target_link_libraries(tst_heatmap_cell_selection PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_heatmap_cell_selection)
add_qaccelplot_test(tst_heatmap_cell_selection_gestures core tst_heatmap_cell_selection_gestures.cpp)
# Drives a QML plot in a window, so it needs the QML module plugin.
target_link_libraries(tst_heatmap_cell_selection_gestures PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_heatmap_cell_selection_gestures)
add_qaccelplot_test(tst_inspection_qml     core tst_inspection_qml.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_inspection_qml PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_inspection_qml)

add_qaccelplot_test(tst_histogram          core tst_histogram.cpp)
add_qaccelplot_test(tst_histogram_qml      core tst_histogram_qml.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_histogram_qml PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_histogram_qml)

add_qaccelplot_test(tst_index_lookup_qml   core tst_index_lookup_qml.cpp)
# Loads a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_index_lookup_qml PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_index_lookup_qml)

add_qaccelplot_test(tst_date_coordinates_qml core tst_date_coordinates_qml.cpp)
# Creates series from QML, so it needs the QML module plugin.
target_link_libraries(tst_date_coordinates_qml PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_date_coordinates_qml)

add_qaccelplot_test(tst_point_lists_qml    core tst_point_lists_qml.cpp)
# Creates series from QML, so it needs the QML module plugin.
target_link_libraries(tst_point_lists_qml PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_point_lists_qml)

add_qaccelplot_test(tst_plot_exporter      core tst_plot_exporter.cpp)
# Renders a QML scene, so it needs the QML module plugin.
target_link_libraries(tst_plot_exporter PRIVATE QAccelPlot::QAccelPlot)
qt_import_qml_plugins(tst_plot_exporter)
# Marks a window unexposed while it stays shown, as a platform does for a window on another desktop.
if(QACCELPLOT_USE_QT_PRIVATE_API)
    target_link_libraries(tst_plot_exporter PRIVATE Qt6::GuiPrivate)
    target_compile_definitions(tst_plot_exporter PRIVATE QACCELPLOT_TEST_GUI_PRIVATE=1)
endif()
# Runs again at a device pixel ratio of 2, where Qt 6.2 and later versions size item grabs differently.
add_test(NAME tst_plot_exporter_hidpi COMMAND tst_plot_exporter)
set(_hidpi_environment "QT_FORCE_STDERR_LOGGING=1" "QT_SCALE_FACTOR=2")
if(WIN32)
    list(PREPEND _hidpi_environment "${_qaccelplot_windows_path_environment}")
endif()
set_tests_properties(tst_plot_exporter_hidpi PROPERTIES
    LABELS "unit-test;unit-test-core"
    ENVIRONMENT "${_hidpi_environment}"
)
set_property(TEST tst_plot_exporter_hidpi PROPERTY FAIL_REGULAR_EXPRESSION ${_qaccelplot_unexpected_warnings})
