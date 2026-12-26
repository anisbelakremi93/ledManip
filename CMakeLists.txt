# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Anis Belakermi
# CMakeList.txt : CMake project for LedManip,

cmake_minimum_required (VERSION 3.18)

project(
    ledmanip
    VERSION 1.0.0
    LANGUAGES CXX
)

include(GNUInstallDirs)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_APP "Build ledManip application" ON)
option(BUILD_TESTING "Build unit tests" OFF)

include(CTest)

if(BUILD_APP)
    find_path(
        BCM2835_INCLUDE_DIR
        NAMES bcm2835.h
        REQUIRED
    )

    find_library(
        BCM2835_LIBRARY
        NAMES bcm2835
        REQUIRED
    )

    # Add source to this project's executable.
    add_executable( ledmanip
            src/main.cpp
            src/Led_Manip.cpp
            src/Gpio_Manager.cpp
            src/Gpio_Led.cpp
            src/Gpio_Button.cpp
            src/Scenario_Led.cpp
    )

    target_include_directories( ledmanip
            PRIVATE
                ${CMAKE_CURRENT_SOURCE_DIR}/include
                ${BCM2835_INCLUDE_DIR}
    )

    target_link_libraries( ledmanip
            PRIVATE
                ${BCM2835_LIBRARY}
    )

    target_compile_options( ledmanip
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
            -Werror=unused-result
    )

    install(
        TARGETS ledmanip
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    )
    install(
        FILES LICENSE
        DESTINATION ${CMAKE_INSTALL_DATADIR}/licenses/${PROJECT_NAME}
    )

endif()

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
