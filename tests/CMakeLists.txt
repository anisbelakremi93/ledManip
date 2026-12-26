# SPDX-License-Identifier: GPL-3.0-only
# Copyright (C) 2026 Anis Belakermi
# CMakeList.txt : CMake for tests directory

# Download GoogleTest and GoogleMock
include(FetchContent)

FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

set(LEDMANIP_ROOT ${CMAKE_CURRENT_SOURCE_DIR}/..)

# Generate the substitute BCM2835 header
configure_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/mocks/Mock_Bcm2835.hpp
    ${CMAKE_CURRENT_BINARY_DIR}/generated/bcm2835.h
    COPYONLY
)

# Test executable
add_executable(ledmanip_tests
    # Production sources
    ${LEDMANIP_ROOT}/src/Gpio_Manager.cpp
    ${LEDMANIP_ROOT}/src/Gpio_Led.cpp
    ${LEDMANIP_ROOT}/src/Led_Manip.cpp
    ${LEDMANIP_ROOT}/src/Gpio_Button.cpp
    ${LEDMANIP_ROOT}/src/Scenario_Led.cpp

    # Mock implementation
    src/Mock_Bcm2835.cpp

    #Unit tests
    src/Test_Gpio_Manager.cpp
    src/Test_Gpio_Button.cpp
    src/Test_Gpio_Led.cpp
    src/Test_Scenario_Led.cpp
)

# Include directories
target_include_directories( ledmanip_tests
        PRIVATE
        ${CMAKE_CURRENT_BINARY_DIR}/generated
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${CMAKE_CURRENT_SOURCE_DIR}/mocks
        ${LEDMANIP_ROOT}/include
)

# Link GoogleTest and GoogleMock
target_link_libraries( ledmanip_tests
        PRIVATE
        GTest::gmock_main
)

# Compiler warnings
target_compile_options( ledmanip_tests
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
)

# Register GoogleTest cases with CTest
include(GoogleTest)

gtest_discover_tests(ledmanip_tests)
