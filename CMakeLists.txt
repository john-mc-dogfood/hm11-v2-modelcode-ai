cmake_minimum_required(VERSION 3.20)
project(HM11Driver VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#===============================================================================
# Platform-Specific Configuration
#===============================================================================
# This section handles platform-specific settings that come from CMake presets.
# The main build logic remains platform-agnostic, with presets providing
# platform-specific paths, definitions, and compiler flags.
#
# Platform Detection:
# - PLATFORM_STM32F429: Set by stm32f429-* presets for cross-compilation
# - Host builds: No platform flag set, uses native toolchain
#===============================================================================

# STM32F429 Platform Configuration
if(PLATFORM_STM32F429)
    message(STATUS "Configuring for STM32F429 platform")

    # STM32 Device Definition (set by preset)
    if(DEFINED STM32_DEVICE)
        add_compile_definitions(${STM32_DEVICE})
        message(STATUS "  STM32 Device: ${STM32_DEVICE}")
    endif()

    # CMSIS Core include directory
    if(DEFINED CMSIS_INCLUDE_DIR AND EXISTS ${CMSIS_INCLUDE_DIR})
        include_directories(${CMSIS_INCLUDE_DIR})
        message(STATUS "  CMSIS Include: ${CMSIS_INCLUDE_DIR}")
    else()
        message(WARNING "CMSIS_INCLUDE_DIR not set or does not exist. "
                       "Set environment variable or pass via preset.")
    endif()

    # CMSIS Device-specific headers (STM32F4xx)
    if(DEFINED STM32_CMSIS_DEVICE_INCLUDE_DIR AND EXISTS ${STM32_CMSIS_DEVICE_INCLUDE_DIR})
        include_directories(${STM32_CMSIS_DEVICE_INCLUDE_DIR})
        message(STATUS "  STM32 CMSIS Device Include: ${STM32_CMSIS_DEVICE_INCLUDE_DIR}")
    else()
        message(WARNING "STM32_CMSIS_DEVICE_INCLUDE_DIR not set or does not exist. "
                       "Set environment variable or pass via preset.")
    endif()

    # Disable certain features for bare-metal embedded builds
    set(ENABLE_TESTING OFF)
    message(STATUS "  Testing disabled for embedded platform")
endif()

# Prefer Clang for development (if not already specified)
if(NOT CMAKE_CXX_COMPILER_ID)
    find_program(CLANG_CXX clang++)
    if(CLANG_CXX)
        set(CMAKE_CXX_COMPILER ${CLANG_CXX})
    endif()
endif()

# Enable modern C++ warnings
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
        -Wnon-virtual-dtor
        -Wold-style-cast
        -Wcast-align
        -Wunused
        -Woverloaded-virtual
    )
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
    add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wshadow
    )
elseif(MSVC)
    add_compile_options(/W4 /permissive-)
endif()

# Set up clang-tidy for static analysis
find_program(CLANG_TIDY_EXE NAMES "clang-tidy-20" "clang-tidy")
if(CLANG_TIDY_EXE)
    set(CMAKE_CXX_CLANG_TIDY
        "${CLANG_TIDY_EXE};-checks=-*,readability-*,performance-*,modernize-*,cppcoreguidelines-*,bugprone-*,clang-analyzer-*"
    )
    message(STATUS "Found clang-tidy: ${CLANG_TIDY_EXE}")
else()
    message(WARNING "clang-tidy not found, static analysis will be skipped")
endif()

# Try to find dependencies (Conan or system-provided)
# These are optional for the header-only library but required for tests
find_package(fmt QUIET)
find_package(spdlog QUIET)
find_package(GTest QUIET)

# Fallback: Use FetchContent if Conan packages not found
if(NOT fmt_FOUND)
    message(STATUS "fmt not found via find_package, will use FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        fmt
        GIT_REPOSITORY https://github.com/fmtlib/fmt.git
        GIT_TAG 10.1.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(fmt)
endif()

if(NOT spdlog_FOUND)
    message(STATUS "spdlog not found via find_package, will use FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        spdlog
        GIT_REPOSITORY https://github.com/gabime/spdlog.git
        GIT_TAG v1.12.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(spdlog)
endif()

if(NOT GTest_FOUND)
    message(STATUS "GTest not found via find_package, will use FetchContent")
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
endif()

# Header-only library for templates (types, HAL)
add_library(hm11_headers INTERFACE)
target_include_directories(hm11_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(hm11_headers INTERFACE cxx_std_20)

# Link dependencies to header library
target_link_libraries(hm11_headers INTERFACE
    fmt::fmt
    spdlog::spdlog
)

# Enable sanitizers in Debug builds with Clang
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Enabling sanitizers for Debug build")
    target_compile_options(hm11_headers INTERFACE
        -fsanitize=address,undefined
        -fno-omit-frame-pointer
    )
    target_link_options(hm11_headers INTERFACE
        -fsanitize=address,undefined
    )
endif()

# Tests
enable_testing()

# Unit tests executable
add_executable(unit_tests
    tests/test_main.cpp
    tests/hal/test_base_types.cpp
    tests/types/test_fixed_string.cpp
    tests/types/test_driver_types.cpp
)

target_link_libraries(unit_tests PRIVATE
    hm11_headers
    GTest::gtest
    GTest::gtest_main
)

# Register tests with CTest
add_test(NAME unit_tests COMMAND unit_tests)

# Custom target for running clang-tidy manually on all source files
if(CLANG_TIDY_EXE)
    file(GLOB_RECURSE ALL_SOURCE_FILES
        ${CMAKE_SOURCE_DIR}/include/*.hpp
        ${CMAKE_SOURCE_DIR}/src/*.cpp
        ${CMAKE_SOURCE_DIR}/tests/*.cpp
    )

    add_custom_target(clang-tidy
        COMMAND ${CLANG_TIDY_EXE}
        -p ${CMAKE_BINARY_DIR}
        ${ALL_SOURCE_FILES}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        COMMENT "Running clang-tidy on all source files"
    )
endif()

# Installation rules (simplified for now - will be expanded later)
install(DIRECTORY include/hm11
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)
