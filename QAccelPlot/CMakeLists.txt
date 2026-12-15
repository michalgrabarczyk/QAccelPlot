#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

# ---------------------------------------------------------------------------
# Sources
# ---------------------------------------------------------------------------
file(GLOB_RECURSE QACCELPLOT_SOURCES
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    CONFIGURE_DEPENDS
    "src/QAccelPlot/*.hpp"
    "src/QAccelPlot/*.cpp"
)

# Preserve directory structure in IDE project views
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot" PREFIX "Source Files" FILES ${QACCELPLOT_SOURCES})

file(GLOB QACCELPLOT_SHADER_FILES
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    CONFIGURE_DEPENDS
    "shaders/*.vert"
    "shaders/*.frag"
)

file(GLOB QACCELPLOT_QML_FILES
    RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}
    CONFIGURE_DEPENDS
    "qml/*.qml"
)

set_source_files_properties(qml/LegendSymbol.qml
    PROPERTIES QT_QML_INTERNAL_TYPE TRUE
)

# ---------------------------------------------------------------------------
# Library target
# ---------------------------------------------------------------------------
qt_add_library(QAccelPlot STATIC ${QACCELPLOT_SOURCES})
set_target_properties(QAccelPlot PROPERTIES EXPORT_NAME Core)
add_library(QAccelPlot::Core ALIAS QAccelPlot)

qt_add_shaders(QAccelPlot "shaders"
    PRECOMPILE
    OPTIMIZED
    GLSL "300 es,330"
    HLSL "50"
    MSL "12"
    PREFIX "/qaccelplot"
    FILES
        ${QACCELPLOT_SHADER_FILES}
)

# Older Qt rebuilds a .qsb only when its .vert/.frag changes, not when a .glsl
# it #includes does. Add the includes, followed transitively, as dependencies.
# The shader sources are configure dependencies so new #include lines are seen.
function(qaccelplot_add_shader_include_dependencies)
    set(include_regex "^[ \t]*#[ \t]*include[ \t]*\"([^\"]+)\"")
    foreach(shader IN LISTS ARGN)
        set(includes "")
        set(pending "${CMAKE_CURRENT_SOURCE_DIR}/${shader}")
        while(pending)
            list(POP_FRONT pending current)
            set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${current}")
            file(STRINGS "${current}" include_lines REGEX "${include_regex}")
            get_filename_component(current_dir "${current}" DIRECTORY)
            foreach(line IN LISTS include_lines)
                string(REGEX MATCH "${include_regex}" include_match "${line}")
                get_filename_component(include_path "${current_dir}/${CMAKE_MATCH_1}" ABSOLUTE)
                if(NOT include_path IN_LIST includes)
                    list(APPEND includes "${include_path}")
                    list(APPEND pending "${include_path}")
                endif()
            endforeach()
        endwhile()
        if(includes)
            add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/.qsb/${shader}.qsb"
                APPEND DEPENDS ${includes}
            )
        endif()
    endforeach()
endfunction()

qaccelplot_add_shader_include_dependencies(${QACCELPLOT_SHADER_FILES})

foreach(QML_FILE ${QACCELPLOT_QML_FILES})
    get_filename_component(QML_FILENAME ${QML_FILE} NAME)
    set_source_files_properties(${QML_FILE}
        PROPERTIES QT_RESOURCE_ALIAS ${QML_FILENAME}
    )
endforeach()

qt_add_qml_module(QAccelPlot
    OUTPUT_TARGETS _qaccelplot_qml_targets
    URI QAccelPlot
    VERSION ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    DEPENDENCIES QtQuick
    RESOURCE_PREFIX /qt-project.org/imports
    QML_FILES
        ${QACCELPLOT_QML_FILES}
    OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/QAccelPlot"
)

# QAccelPlotplugin is created by qt_add_qml_module above; alias it into the
# QAccelPlot:: namespace so consumers can reference it consistently.
add_library(QAccelPlot::QAccelPlotplugin ALIAS QAccelPlotplugin)

# Present the complete static QML module as the canonical consumer target.
# The backing library and plugin remain separate internally,
# while applications receive their combined usage requirements through a single target.
add_library(QAccelPlotInterface INTERFACE)
set_target_properties(QAccelPlotInterface PROPERTIES EXPORT_NAME QAccelPlot)
target_link_libraries(QAccelPlotInterface INTERFACE
    QAccelPlot
    QAccelPlotplugin
)
add_library(QAccelPlot::QAccelPlot ALIAS QAccelPlotInterface)

target_link_libraries(QAccelPlot
    PUBLIC Qt6::Core Qt6::Gui Qt6::Quick
)

if(QACCELPLOT_USE_QT_PRIVATE_API)
    # Used only by the internal data-texture upload implementation. No private
    # Qt types are present in QAccelPlot's public headers or ABI.
    target_link_libraries(QAccelPlot PRIVATE Qt6::QuickPrivate)
    target_compile_definitions(QAccelPlot PRIVATE QACCELPLOT_USE_QT_PRIVATE_API=1)
else()
    target_compile_definitions(QAccelPlot PRIVATE QACCELPLOT_USE_QT_PRIVATE_API=0)
endif()

# Public interface: the include root containing QAccelPlot/, so consumers write
# #include <QAccelPlot/series/LineCurve.hpp> in both build and install trees.
# Private subdirectory entries are required by the auto-generated
# qaccelplot_qmltyperegistrations.cpp, which Qt emits with bare #include <Foo.hpp>.
target_include_directories(QAccelPlot
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/annotations>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/axis>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/data>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/effects>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/export>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/formatters>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/grid>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/inspection>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/legend>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/linestyles>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/materials>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/renderers>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/series>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/theme>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/transitions>
)

# ---------------------------------------------------------------------------
# Install rules (opt-in via QACCELPLOT_INSTALL)
# ---------------------------------------------------------------------------
if(QACCELPLOT_INSTALL)
    # Include Qt's complete list of QML helper targets, including the separate
    # QML cache object library generated by Qt 6.2.
    set(_qaccelplot_aux_targets ${_qaccelplot_qml_targets})
    # Older qt_add_shaders versions do not expose OUTPUT_TARGETS. Collect its
    # resource libraries as well, then remove overlaps with the QML helpers.
    foreach(_n RANGE 1 10)
        if(TARGET "QAccelPlot_resources_${_n}")
            list(APPEND _qaccelplot_aux_targets "QAccelPlot_resources_${_n}")
        endif()
    endforeach()
    if(TARGET QAccelPlotplugin_init)
        list(APPEND _qaccelplot_aux_targets QAccelPlotplugin_init)
    endif()
    list(REMOVE_DUPLICATES _qaccelplot_aux_targets)

    # --- Binaries ---
    install(TARGETS QAccelPlotInterface QAccelPlot QAccelPlotplugin ${_qaccelplot_aux_targets}
        EXPORT QAccelPlotTargets
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        OBJECTS DESTINATION "${CMAKE_INSTALL_LIBDIR}/objects"
    )

    # --- Headers (preserves subdirectory structure) ---
    install(
        DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/QAccelPlot"
        FILES_MATCHING PATTERN "*.hpp"
        PATTERN "internal" EXCLUDE
    )
    # Internal headers that the installed headers include.
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/internal/GlowStyle.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/internal/ItemFade.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/internal/NumberView.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/internal/ResettableValue.hpp"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/QAccelPlot/internal"
    )
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/series/internal/CellValues.hpp"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/QAccelPlot/series/internal"
    )
    install(FILES
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/transitions/internal/OpacityTimeline.hpp"
        "${CMAKE_CURRENT_SOURCE_DIR}/src/QAccelPlot/transitions/internal/TransitionFrame.hpp"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/QAccelPlot/transitions/internal"
    )

    # --- QML module directory (qmldir, typeinfo, QML files) ---
    install(
        DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/QAccelPlot/"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/qml/QAccelPlot"
        FILES_MATCHING
            PATTERN "qmldir"
            PATTERN "*.qmltypes"
            PATTERN "*.qml"
    )

    # --- CMake export targets ---
    install(EXPORT QAccelPlotTargets
        FILE      QAccelPlotTargets.cmake
        NAMESPACE QAccelPlot::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QAccelPlot"
    )

    # --- Package config + version file ---
    configure_package_config_file(
        "${PROJECT_SOURCE_DIR}/cmake/QAccelPlotConfig.cmake.in"
        "${CMAKE_CURRENT_BINARY_DIR}/QAccelPlotConfig.cmake"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QAccelPlot"
    )

    # Before 1.0 each minor release may break the API (docs/guide/versioning.md).
    if(PROJECT_VERSION_MAJOR EQUAL 0)
        set(_qaccelplot_version_compat SameMinorVersion)
    else()
        set(_qaccelplot_version_compat SameMajorVersion)
    endif()

    write_basic_package_version_file(
        "${CMAKE_CURRENT_BINARY_DIR}/QAccelPlotConfigVersion.cmake"
        VERSION     ${PROJECT_VERSION}
        COMPATIBILITY ${_qaccelplot_version_compat}
    )

    install(FILES
        "${CMAKE_CURRENT_BINARY_DIR}/QAccelPlotConfig.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/QAccelPlotConfigVersion.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/QAccelPlot"
    )

    # --- License ---
    install(FILES
        "${PROJECT_SOURCE_DIR}/LICENSE"
        DESTINATION "${CMAKE_INSTALL_DATAROOTDIR}/licenses/QAccelPlot"
    )
endif()
