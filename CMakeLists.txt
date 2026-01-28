cmake_minimum_required(VERSION 3.20)
project(hm11-driver VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard to C++20
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile commands for tooling (clangd, clang-tidy, etc.)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Prefer Clang for development (if not already set)
if(NOT CMAKE_CXX_COMPILER_ID)
    find_program(CLANG_CXX clang++-20)
    if(NOT CLANG_CXX)
        find_program(CLANG_CXX clang++)
    endif()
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
    message(STATUS "clang-tidy found: ${CLANG_TIDY_EXE}")
    set(CMAKE_CXX_CLANG_TIDY
        "${CLANG_TIDY_EXE}"
        "-checks=-*,readability-*,performance-*,modernize-*,cppcoreguidelines-*,bugprone-*,clang-analyzer-*"
        "-header-filter=.*"
    )
else()
    message(WARNING "clang-tidy not found - static analysis disabled")
endif()

# Find Conan-provided dependencies
find_package(Boost REQUIRED COMPONENTS system thread)
find_package(fmt REQUIRED)
find_package(spdlog REQUIRED)
find_package(GTest REQUIRED)

# Header-only library for templates (to be added in future tasks)
# This will contain the strong type system templates and other header-only components
add_library(hm11_headers INTERFACE)
target_include_directories(hm11_headers INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(hm11_headers INTERFACE cxx_std_20)

# Enable sanitizers for Debug builds with Clang
if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(STATUS "Enabling sanitizers for Debug build")
    add_compile_options(-fsanitize=address,undefined,memory)
    add_link_options(-fsanitize=address,undefined,memory)
endif()

# Testing configuration
enable_testing()

# Test executable
add_executable(hm11_tests
    tests/test_main.cpp
    tests/hal/test_base_types.cpp
    tests/types/test_fixed_string.cpp
    tests/types/test_driver_types.cpp
)

target_link_libraries(hm11_tests
    PRIVATE
        hm11_headers
        Boost::boost
        GTest::gtest_main
        fmt::fmt
        spdlog::spdlog
)

# Register tests with CTest
add_test(NAME unit_tests COMMAND hm11_tests)

# Custom target for running clang-tidy manually (if not integrated into build)
if(CLANG_TIDY_EXE AND NOT CMAKE_CXX_CLANG_TIDY)
    add_custom_target(clang-tidy
        COMMAND ${CLANG_TIDY_EXE}
        -p ${CMAKE_BINARY_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/include/**/*.hpp
        ${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/**/*.cpp
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Running clang-tidy..."
    )
endif()

# Installation rules (for future use)
install(TARGETS hm11_headers
    EXPORT HM11DriverTargets
)

install(DIRECTORY include/
    DESTINATION include
)

# Print configuration summary
message(STATUS "")
message(STATUS "HM11 Driver Configuration Summary:")
message(STATUS "  C++ Standard: C++${CMAKE_CXX_STANDARD}")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER_ID} ${CMAKE_CXX_COMPILER_VERSION}")
message(STATUS "  Build Type: ${CMAKE_BUILD_TYPE}")
message(STATUS "  clang-tidy: ${CLANG_TIDY_EXE}")
message(STATUS "")
