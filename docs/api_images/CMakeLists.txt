#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
# Renders docs/api_images/scenes/*.qml to the images of the API reference:
#   cmake --build <build-dir> --config Release --target qaccelplot_api_images
qt_add_executable(QAccelPlotApiImages MANUAL_FINALIZATION main.cpp)
target_link_libraries(QAccelPlotApiImages PRIVATE Qt6::Gui Qt6::Quick QAccelPlot::QAccelPlot)
qt_import_qml_plugins(QAccelPlotApiImages)
qt_finalize_executable(QAccelPlotApiImages)
set_target_properties(QAccelPlotApiImages PROPERTIES EXCLUDE_FROM_ALL TRUE)

add_custom_target(qaccelplot_api_images
    COMMAND QAccelPlotApiImages "${CMAKE_CURRENT_SOURCE_DIR}/scenes" "${PROJECT_SOURCE_DIR}/docs/guide/assets/api"
    COMMENT "Rendering the API reference images"
    VERBATIM
)
