# Build Instructions

This document provides instructions for building the HM-11 Bluetooth Low Energy driver C++ migration project.

## Prerequisites

### Required Tools

- **CMake 3.20+**: Build system generator (required)
- **C++20 Compiler**: Clang 20+ (recommended) or GCC 14+
- **Conan 2.x**: Package manager for C++ dependencies (optional - see FetchContent fallback below)
- **clang-tidy-20**: Static analysis tool (optional but recommended)

### Platform Support

This build system currently supports:
- **x86-64 Linux**: For unit testing and development
- **ARM Cortex-M (STM32F429)**: Cross-compilation support (via presets in future tasks)

## Quick Start

The build system supports two workflows:

### Option A: Using CMake with FetchContent (No Conan Required)

This is the simplest approach and works out of the box:

```bash
# Configure
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build . --parallel

# Test
ctest --output-on-failure
```

### Option B: Using Conan for Dependency Management (Recommended for Production)

If you have Conan installed, you can use it for better dependency management:

#### 1. Initial Setup

First, detect your Conan profile (one-time setup):

```bash
conan profile detect --force
```

#### 2. Install Dependencies

Install project dependencies using Conan:

```bash
# For Release build (default)
conan install . --build=missing

# For Debug build (with sanitizers)
conan install . --build=missing -s build_type=Debug
```

This will download and build the following dependencies:
- Google Test (gtest) 1.14.0
- fmt 10.1.1
- spdlog 1.12.0

#### 3. Configure with CMake

Use the Conan-generated CMake preset:

```bash
cmake --preset conan-default
```

#### 4. Build

Build the project (automatically runs clang-tidy checks if available):

```bash
# Release build
cmake --build --preset conan-release --parallel

# Debug build
cmake --build --preset conan-debug --parallel
```

#### 5. Run Tests

Execute unit tests with CTest:

```bash
# Release tests
ctest --preset conan-release --parallel

# Debug tests (with sanitizers)
ctest --preset conan-debug --parallel
```

## Dependency Management

### FetchContent Fallback

The build system includes an automatic FetchContent fallback mechanism. If Conan packages are not found via `find_package()`, CMake will automatically download and build dependencies from their GitHub repositories:

- **fmt**: https://github.com/fmtlib/fmt.git (tag 10.1.1)
- **spdlog**: https://github.com/gabime/spdlog.git (tag v1.12.0)
- **googletest**: https://github.com/google/googletest.git (tag v1.14.0)

This means the build system works in environments without Conan installed, but Conan is still recommended for:
- Better dependency caching and reuse across projects
- More control over dependency configuration
- Faster rebuilds (Conan caches built packages)

### Which Approach to Use?

- **Use FetchContent (Option A)** if:
  - You don't have Conan installed
  - You want the simplest setup
  - You're doing quick testing or CI/CD

- **Use Conan (Option B)** if:
  - You have Conan installed
  - You work on multiple C++ projects (benefits from caching)
  - You need fine-grained control over dependencies

## Build Targets

### Main Targets

- **hm11_headers**: Header-only interface library containing type system and HAL abstractions
- **unit_tests**: Test executable with Google Test framework

### Custom Targets

- **clang-tidy**: Run clang-tidy static analysis on all source files manually
  ```bash
  cmake --build --preset conan-release --target clang-tidy
  ```

## Development Workflow

### Full Clean Rebuild

```bash
# Remove all Conan packages and rebuild
conan remove "*" --confirm
conan install . --build=missing

# Clean CMake build and rebuild
cmake --build --preset conan-release --clean-first
```

### Update Dependencies

```bash
conan install . --build=missing
cmake --preset conan-default
```

### Debug Build with Sanitizers

Debug builds automatically enable AddressSanitizer and UndefinedBehaviorSanitizer when using Clang:

```bash
conan install . --build=missing -s build_type=Debug
cmake --preset conan-default
cmake --build --preset conan-debug
ctest --preset conan-debug
```

## Static Analysis

The build system integrates clang-tidy for static analysis when available.

### Availability

clang-tidy integration is **optional**. CMake will search for:
1. `clang-tidy-20` (preferred)
2. `clang-tidy` (fallback)

If neither is found, the build continues with a warning but without static analysis. To enable clang-tidy:

```bash
# Ubuntu/Debian
sudo apt install clang-tidy-20

# Verify installation
which clang-tidy-20
```

### Configuration

When clang-tidy is available, static analysis rules from `.clang-tidy` are applied:
- C++ Core Guidelines
- Modernize (C++20 patterns)
- Performance
- Readability
- Bug-prone patterns

### Behavior

- **During Build**: If clang-tidy is found, it runs automatically on each compiled file
- **Manual Run**: Use the custom target to run clang-tidy on all source files at once:
  ```bash
  cmake --build build --target clang-tidy
  # Or with Conan presets:
  cmake --build --preset conan-release --target clang-tidy
  ```

## Code Formatting

Format source code using clang-format:

```bash
# Format a single file
clang-format-20 -i src/file.cpp

# Format all source files
find include src tests -name "*.hpp" -o -name "*.cpp" | xargs clang-format-20 -i
```

Configuration is in `.clang-format` (based on Google style with embedded customizations).

## Compiler Warnings

The build system enables comprehensive warnings:

### Clang/GCC
- `-Wall -Wextra -Wpedantic`
- `-Wconversion -Wshadow`
- `-Wnon-virtual-dtor` (Clang)
- `-Wold-style-cast -Wcast-align` (Clang)

### MSVC
- `/W4 /permissive-`

## Troubleshooting

### Conan Profile Issues

If Conan fails to detect your profile:

```bash
conan profile show default
```

Create a custom profile if needed:

```bash
conan profile detect --force
```

### CMake Preset Not Found

Ensure you've run `conan install` first to generate presets:

```bash
conan install . --build=missing
```

### clang-tidy Not Found

Install clang-tidy-20 or adjust CMakeLists.txt to find `clang-tidy`:

```bash
# Ubuntu/Debian
sudo apt install clang-tidy-20

# Verify installation
which clang-tidy-20
```

### Build Failures

1. Check compiler version meets requirements (Clang 20+, GCC 14+)
2. Verify all dependencies installed successfully
3. Try a clean rebuild:
   ```bash
   rm -rf build/
   conan install . --build=missing
   cmake --preset conan-default
   cmake --build --preset conan-release
   ```

## Directory Structure

```
hm11-v2/
├── CMakeLists.txt          # Main build configuration
├── conanfile.py            # Dependency specification
├── .clang-tidy             # Static analysis rules
├── .clang-format           # Code formatting rules
├── .gitignore              # Git ignore patterns
├── BUILD.md                # This file
├── include/                # Public headers
│   └── hm11/               # Namespace hierarchy
│       ├── hal/            # Hardware abstraction
│       ├── sync/           # Synchronization primitives
│       ├── platform/       # Platform abstractions
│       ├── types/          # Strong type system
│       └── util/           # Utilities
├── src/                    # Implementation files (future)
├── tests/                  # Unit tests
│   └── test_main.cpp       # Basic test file
└── examples/               # Example applications (future)
```

## Next Steps

After completing this initial build system setup:
1. Task 2 will add platform-specific CMake presets for STM32F429
2. Milestone 1 continues with HAL base types and strong type system templates
3. Future milestones will add driver implementation and examples

## References

- [CMake Documentation](https://cmake.org/documentation/)
- [Conan Documentation](https://docs.conan.io/)
- [Google Test](https://google.github.io/googletest/)
- [Clang-Tidy Checks](https://clang.llvm.org/extra/clang-tidy/checks/list.html)
