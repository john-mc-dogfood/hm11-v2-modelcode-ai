cmake_minimum_required(VERSION 3.20)
project(hm11-driver VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Prefer Clang for development
if(NOT DEFINED CMAKE_CXX_COMPILER)
    find_program(CLANG_CXX NAMES clang++-20 clang++)
    if(CLANG_CXX)
        set(CMAKE_CXX_COMPILER ${CLANG_CXX})
    endif()
endif()

# Export compile commands for clang-tidy and IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Enable modern C++ warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        -Werror=return-type
    )
elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
    )
elseif(MSVC)
    add_compile_options(/W4 /permissive-)
endif()

# Set up clang-tidy
find_program(CLANG_TIDY_EXE NAMES clang-tidy-20 clang-tidy)
if(CLANG_TIDY_EXE)
    message(STATUS "Found clang-tidy: ${CLANG_TIDY_EXE}")
    set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE}")
else()
    message(STATUS "clang-tidy not found, static analysis disabled")
endif()

# Platform detection
if(CMAKE_CROSSCOMPILING)
    message(STATUS "Cross-compiling for ${CMAKE_SYSTEM_PROCESSOR}")
    set(BUILD_TESTING OFF CACHE BOOL "Disable testing for cross-compilation" FORCE)
else()
    message(STATUS "Building for host platform")
    set(BUILD_TESTING ON CACHE BOOL "Enable testing for host builds" FORCE)
endif()

# Find packages (only for host builds)
if(NOT CMAKE_CROSSCOMPILING)
    find_package(fmt REQUIRED)
    find_package(spdlog REQUIRED)
    find_package(GTest REQUIRED)
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Library target (header-only for now, will add sources later)
add_library(hm11-driver INTERFACE)
target_include_directories(hm11-driver INTERFACE
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(hm11-driver INTERFACE cxx_std_20)

# Enable sanitizers in debug mode for Clang
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Enabling sanitizers for Debug build")
    add_compile_options(-fsanitize=address,undefined)
    add_link_options(-fsanitize=address,undefined)
endif()

# Tests (only for host builds)
if(BUILD_TESTING)
    enable_testing()

    add_executable(hm11_tests
        tests/test_main.cpp
        tests/hal/test_base_types.cpp
        tests/types/test_fixed_string.cpp
        tests/types/test_ranged_integer.cpp
        tests/types/test_driver_types.cpp
    )

    target_link_libraries(hm11_tests
        PRIVATE
        hm11-driver
        GTest::gtest
        GTest::gtest_main
        fmt::fmt
        spdlog::spdlog
    )

    add_test(NAME hm11_unit_tests COMMAND hm11_tests)
endif()

# Custom target for running clang-tidy manually (only on host builds)
if(CLANG_TIDY_EXE AND NOT CMAKE_CROSSCOMPILING)
    file(GLOB_RECURSE ALL_CXX_SOURCE_FILES
        ${CMAKE_SOURCE_DIR}/src/*.cpp
        ${CMAKE_SOURCE_DIR}/src/*.hpp
        ${CMAKE_SOURCE_DIR}/include/*.hpp
        ${CMAKE_SOURCE_DIR}/tests/*.cpp
    )

    add_custom_target(
        clang-tidy-check
        COMMAND ${CLANG_TIDY_EXE}
        -p ${CMAKE_BINARY_DIR}
        ${ALL_CXX_SOURCE_FILES}
        COMMENT "Running clang-tidy on all source files"
    )
endif()

# Installation rules
install(DIRECTORY include/hm11
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)

install(TARGETS hm11-driver
    EXPORT hm11-driver-targets
    INCLUDES DESTINATION include
)

install(EXPORT hm11-driver-targets
    FILE hm11-driver-targets.cmake
    NAMESPACE hm11::
    DESTINATION lib/cmake/hm11-driver
)
