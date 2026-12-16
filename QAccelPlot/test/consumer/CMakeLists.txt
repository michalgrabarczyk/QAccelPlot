#
# SPDX-FileCopyrightText: 2026 Michal Grabarczyk
# SPDX-License-Identifier: MIT
#
# A standalone application that consumes QAccelPlot the way a user project does.
# It is not part of the QAccelPlot build: configure it on its own, either against
# an installed package (-DCMAKE_PREFIX_PATH=<install prefix>) or against this
# checkout (-DQACCELPLOT_CONSUMER_ADD_SUBDIRECTORY=ON). Against an installed
# package it also compiles every installed header on its own.
#
cmake_minimum_required(VERSION 3.16)

project(QAccelPlotConsumer LANGUAGES CXX)

option(QACCELPLOT_CONSUMER_ADD_SUBDIRECTORY
    "Consume this checkout with add_subdirectory instead of an installed package"
    OFF
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Gui Quick)

if(QACCELPLOT_CONSUMER_ADD_SUBDIRECTORY)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/../../.." QAccelPlot)
else()
    find_package(QAccelPlot REQUIRED)
endif()

qt_add_executable(QAccelPlotConsumer MANUAL_FINALIZATION
    main.cpp
)

qt_add_resources(QAccelPlotConsumer "app_qml"
    PREFIX "/app"
    FILES Main.qml
)

target_link_libraries(QAccelPlotConsumer PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Quick
    QAccelPlot::QAccelPlot
)

# Against an installed package, compile every installed header on its own, as a
# user project including just that header would. This catches headers that
# include something the install rules leave out.
if(NOT QACCELPLOT_CONSUMER_ADD_SUBDIRECTORY)
    get_target_property(_include_dirs QAccelPlot::Core INTERFACE_INCLUDE_DIRECTORIES)
    set(_include_root "")
    foreach(_dir IN LISTS _include_dirs)
        if(IS_DIRECTORY "${_dir}/QAccelPlot")
            set(_include_root "${_dir}")
        endif()
    endforeach()
    if(NOT _include_root)
        message(FATAL_ERROR "No QAccelPlot headers in ${_include_dirs}")
    endif()

    file(GLOB_RECURSE _headers RELATIVE "${_include_root}" "${_include_root}/QAccelPlot/*.hpp")
    set(_header_sources "")
    foreach(_header IN LISTS _headers)
        string(REGEX REPLACE "[/.]" "_" _name "${_header}")
        set(_source "${CMAKE_CURRENT_BINARY_DIR}/header_check/${_name}.cpp")
        set(_content "#include <${_header}>\n")
        set(_existing "")
        if(EXISTS "${_source}")
            file(READ "${_source}" _existing)
        endif()
        if(NOT _existing STREQUAL _content)
            file(WRITE "${_source}" "${_content}")
        endif()
        list(APPEND _header_sources "${_source}")
    endforeach()

    add_library(QAccelPlotConsumerHeaders OBJECT ${_header_sources})
    target_link_libraries(QAccelPlotConsumerHeaders PRIVATE QAccelPlot::QAccelPlot)
endif()

qt_import_qml_plugins(QAccelPlotConsumer)
qt_finalize_executable(QAccelPlotConsumer)

enable_testing()
add_test(NAME consumer_renders_plot COMMAND QAccelPlotConsumer)
set_tests_properties(consumer_renders_plot PROPERTIES
    ENVIRONMENT "QT_FORCE_STDERR_LOGGING=1"
)
