# HM11 Driver - Build Instructions

This document provides instructions for building the HM11 Bluetooth Low Energy driver C++ project.

## Prerequisites

### Required Tools

- **CMake 3.20+** - Build system generator
- **Conan 2.x** - C++ package manager for dependency management
- **Clang 20+** - Primary compiler (recommended for development)
  - Includes `clang-tidy-20` for static analysis
  - Alternative: GCC 14+ for compatibility testing
- **Python 3.7+** - Required by Conan

### Installing Prerequisites

#### Ubuntu/Debian
```bash
# Install CMake
sudo apt-get update
sudo apt-get install cmake

# Install Python and pip
sudo apt-get install python3 python3-pip

# Install Conan
pip3 install conan

# Install Clang 20 (if not already installed)
# Note: You may need to add LLVM repositories for Clang 20
sudo apt-get install clang-20 clang-tidy-20
```

#### macOS
```bash
# Install Homebrew if not already installed
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install CMake
brew install cmake

# Install Conan
pip3 install conan

# Install Clang (comes with Xcode Command Line Tools)
xcode-select --install
```

## Quick Start

### 1. Initialize Conan Profile (First Time Only)

```bash
# Detect and create default Conan profile
conan profile detect --force
```

This creates a profile at `~/.conan2/profiles/default` with detected system settings.

### 2. Install Dependencies

```bash
# Navigate to project directory
cd /path/to/hm11-v2

# Install dependencies and generate build files
conan install . --build=missing --output-folder=build
```

This command:
- Downloads and builds required dependencies (GTest, fmt, spdlog)
- Generates CMake toolchain files in the `build/` directory
- Creates CMake presets for easy configuration

### 3. Configure CMake

```bash
# Configure using Conan-generated preset
cmake --preset conan-release
```

For debug builds with sanitizers:
```bash
# Install with Debug build type
conan install . --build=missing --output-folder=build -s build_type=Debug

# Configure debug build
cmake --preset conan-debug
```

### 4. Build

```bash
# Build the project
cmake --build --preset conan-release

# Or for parallel builds (faster)
cmake --build --preset conan-release --parallel
```

### 5. Run Tests

```bash
# Run all tests
ctest --preset conan-release

# Run with verbose output
ctest --preset conan-release --verbose

# Run tests in parallel
ctest --preset conan-release --parallel
```

## Development Workflow

### Building with Static Analysis

The build system automatically runs `clang-tidy` during compilation if it's installed. This provides real-time feedback on code quality issues.

```bash
# Build with integrated clang-tidy
cmake --build --preset conan-release
```

### Running clang-tidy Manually

```bash
# Run clang-tidy on all source files
cmake --build --preset conan-release --target clang-tidy
```

### Debug Builds with Sanitizers

Debug builds automatically enable AddressSanitizer and UndefinedBehaviorSanitizer when using Clang:

```bash
# Configure and build debug version
conan install . --build=missing --output-folder=build -s build_type=Debug
cmake --preset conan-debug
cmake --build --preset conan-debug

# Run tests with sanitizers
ctest --preset conan-debug --verbose
```

Sanitizers help detect:
- Memory leaks and use-after-free bugs (AddressSanitizer)
- Undefined behavior like integer overflows (UndefinedBehaviorSanitizer)
- Data races (ThreadSanitizer, when enabled)

### Clean Rebuild

```bash
# Remove build directory
rm -rf build/

# Rebuild from scratch
conan install . --build=missing --output-folder=build
cmake --preset conan-release
cmake --build --preset conan-release
```

## Build Configuration

### CMake Options

The build system supports various configuration options through CMake:

- **CMAKE_BUILD_TYPE**: `Release`, `Debug`, `RelWithDebInfo`, `MinSizeRel`
- **CMAKE_CXX_COMPILER**: Override compiler (e.g., `clang++-20`, `g++-14`)

Example with custom compiler:
```bash
cmake --preset conan-release -DCMAKE_CXX_COMPILER=clang++-20
```

### Conan Options

Conan dependencies can be configured through command-line options:

```bash
# Use shared libraries instead of static (not recommended for embedded)
conan install . --build=missing -o "*:shared=True"

# Build only specific dependencies from source
conan install . --build=fmt --build=spdlog
```

## Troubleshooting

### Conan Not Found

```bash
# Verify Conan installation
conan --version

# If not found, install with pip
pip3 install conan
```

### CMake Presets Not Found

If `cmake --preset conan-release` fails, ensure you've run `conan install` first:

```bash
conan install . --build=missing --output-folder=build
```

### clang-tidy Not Found

The build will work without clang-tidy, but you'll miss static analysis:

```bash
# Install clang-tidy on Ubuntu/Debian
sudo apt-get install clang-tidy-20

# Or use any available version
sudo apt-get install clang-tidy
```

### Dependency Build Failures

If Conan fails to build dependencies:

```bash
# Clean Conan cache
conan remove "*" --confirm

# Retry installation
conan install . --build=missing --output-folder=build
```

### Compiler Not Found

Ensure your compiler is in PATH:

```bash
# Check compiler availability
which clang++-20
which g++

# If missing, install (Ubuntu/Debian)
sudo apt-get install clang-20 g++-14
```

## Build Artifacts

After a successful build, you'll find:

- **build/Release/hm11_tests** - Test executable
- **build/compile_commands.json** - Compilation database for IDE tools
- **build/Testing/** - CTest results and logs

## Next Steps

After verifying the build system works:

1. **Task 2**: Add platform-specific CMake presets for STM32F429 cross-compilation
2. **Milestone 1 continuation**: Implement HAL base types and strong type system templates
3. **Milestone 2+**: Add synchronization primitives, UART HAL, and driver core

## Additional Resources

- [CMake Documentation](https://cmake.org/documentation/)
- [Conan Documentation](https://docs.conan.io/)
- [Google Test Documentation](https://google.github.io/googletest/)
- [clang-tidy Checks](https://clang.llvm.org/extra/clang-tidy/checks/list.html)
