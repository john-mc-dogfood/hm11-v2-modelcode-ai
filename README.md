# HM-11 Bluetooth Low Energy Driver (C++ Migration)

C++ migration of the HM-11 BLE driver from Ada, preserving safety-critical features while leveraging modern C++ capabilities.

## Overview

This project migrates an Ada-based HM-11 Bluetooth Low Energy module driver to C++20, maintaining the original's strong type safety and reliability while taking advantage of C++'s performance, ecosystem, and modern language features. The driver targets STM32F429 microcontrollers with ARM Cortex-M4 architecture.

## Quick Start

Detailed build instructions are available in [BUILD.md](BUILD.md).

### Prerequisites

- CMake 3.20+
- C++20 compiler (Clang 20+ recommended, GCC 14+ supported)
- Conan 2.x (optional - FetchContent fallback available)
- clang-tidy-20 (optional - for static analysis)

### Building

```bash
# Option 1: Using CMake directly (FetchContent for dependencies)
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .

# Option 2: Using Conan for dependency management
conan install . --build=missing
cmake --preset conan-default
cmake --build --preset conan-release
```

### Running Tests

```bash
cd build
ctest --output-on-failure
```

## Project Structure

```
hm11-v2/
├── include/hm11/     # Public headers organized by namespace
│   ├── hal/          # Hardware abstraction layer
│   ├── sync/         # Synchronization primitives
│   ├── platform/     # Platform abstractions
│   ├── types/        # Strong type system templates
│   └── util/         # Utilities
├── src/              # Implementation files
├── tests/            # Unit tests (Google Test)
├── examples/         # Example applications
└── BUILD.md          # Comprehensive build documentation
```

## Documentation

- **[BUILD.md](BUILD.md)**: Comprehensive build system documentation
  - Prerequisites and setup
  - Build configuration and targets
  - Testing and debugging
  - Static analysis with clang-tidy
  - Troubleshooting guide

## Migration Status

This is an active migration project from Ada to C++. Current milestone focuses on:
- ✅ Build system infrastructure (CMake + Conan)
- ✅ Project structure and tooling
- 🚧 HAL base types
- 🚧 Strong type system templates
- 🚧 Driver implementation

## Key Features

- **Type Safety**: Strong typedef wrappers enforcing Ada-style constraints at compile time
- **Zero-Cost Abstractions**: constexpr and noexcept throughout for embedded efficiency
- **ISR-Safe**: Custom synchronization primitives for interrupt-driven communication
- **Memory Safety**: RAII patterns, smart pointers, and sanitizers for validation
- **Static Analysis**: Integrated clang-tidy with C++ Core Guidelines checks

## Architecture

The migration follows key architectural decisions:
- Direct register access (CMSIS) without HAL library overhead (Decision 30)
- Template-based strong type system (Decision 2)
- ISR-safe synchronization with custom BinarySemaphore (Decision 19)
- Hierarchical namespace organization matching Ada packages (Decision 24)
- Unique ownership with deleted copy/move operations (Decision 22)

## Source

Original Ada implementation: https://github.com/john-mc-dogfood/hm11-v2.git

## License

Inherited from source repository.
