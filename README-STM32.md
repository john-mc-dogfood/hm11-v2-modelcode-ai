# STM32F429 Cross-Compilation Setup

This document describes how to set up cross-compilation for the STM32F429 Discovery board target.

## Overview

The HM11 driver can be built for ARM Cortex-M4 processors, specifically targeting the STM32F429 Discovery board. This requires:

1. ARM GNU Toolchain (arm-none-eabi-gcc) **OR** Clang with ARM target support
2. CMSIS Core and Device headers for STM32F4
3. CMake 3.20+ with preset support

## Target Platform

- **Board**: STM32F429 Discovery (STM32F429ZIT6)
- **Processor**: ARM Cortex-M4F (32-bit RISC, 180 MHz)
- **FPU**: Single-precision FPv4-SP-D16
- **Memory**:
  - 2 MB Flash
  - 256 KB SRAM
  - 64 KB CCM (Core Coupled Memory)

## Prerequisites

### 1. Install Toolchain (ARM GCC or Clang)

Choose **one** of the following toolchains:

#### Option A: ARM GNU Toolchain (Recommended)

The ARM GNU Toolchain (arm-none-eabi-gcc) is the standard toolchain for ARM embedded development.

#### Ubuntu/Debian

```bash
# Install from package repository
sudo apt-get update
sudo apt-get install gcc-arm-none-eabi binutils-arm-none-eabi

# Verify installation
arm-none-eabi-gcc --version
```

#### Manual Installation (All Platforms)

Download the latest ARM GNU Toolchain from:
https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads

```bash
# Extract to /opt or ~/tools
tar xjf arm-gnu-toolchain-*-x86_64-arm-none-eabi.tar.bz2 -C /opt

# Add to PATH in ~/.bashrc or ~/.zshrc
export PATH="/opt/arm-gnu-toolchain-*/bin:$PATH"
export ARM_TOOLCHAIN_PATH="/opt/arm-gnu-toolchain-*/bin"

# Reload shell configuration
source ~/.bashrc

# Verify installation
arm-none-eabi-gcc --version
```

#### Option B: Clang with ARM Target Support

Clang can also be used for ARM cross-compilation using the `--target=arm-none-eabi` flag.

```bash
# Ubuntu/Debian
sudo apt-get update
sudo apt-get install clang llvm

# Verify installation
clang --version

# To use Clang, set environment variable
export USE_CLANG_ARM=ON
```

**Note**: Clang requires the ARM GNU Toolchain's libraries and headers for linking, so you may still need to install `gcc-arm-none-eabi` for the runtime libraries.

### 2. Obtain CMSIS Headers

CMSIS (Cortex Microcontroller Software Interface Standard) headers are required for Cortex-M development.

#### Option A: Download STM32CubeF4 (Recommended)

STM32CubeF4 includes CMSIS Core, CMSIS Device headers, and ST peripheral drivers.

```bash
# Download from STMicroelectronics website
# https://www.st.com/en/embedded-software/stm32cubef4.html

# Or clone from GitHub
cd vendor/
git clone https://github.com/STMicroelectronics/STM32CubeF4.git
cd ..

# Set environment variable
export STM32CUBE_PATH="$(pwd)/vendor/STM32CubeF4"
```

#### Option B: Download CMSIS from ARM

```bash
# Clone CMSIS repository
cd vendor/
git clone https://github.com/ARM-software/CMSIS_5.git CMSIS
cd ..

# Set environment variable
export CMSIS_PATH="$(pwd)/vendor/CMSIS"
```

**Note**: For full STM32F4 support, Option A (STM32CubeF4) is recommended as it includes both CMSIS and STM32-specific device headers.

### 3. Project Structure

Place vendor dependencies in the `vendor/` directory (already in .gitignore):

```
hm11-v2/
├── vendor/
│   ├── STM32CubeF4/           # STM32Cube firmware (Option A)
│   │   └── Drivers/
│   │       └── CMSIS/
│   │           ├── Core/Include/
│   │           └── Device/ST/STM32F4xx/Include/
│   │
│   └── CMSIS/                 # ARM CMSIS (Option B, if not using STM32Cube)
│       └── Core/Include/
├── cmake/
│   └── toolchain-arm-none-eabi.cmake
└── CMakePresets.json
```

## Building for STM32F429

### Configuration

Configure the build using the STM32F429 preset:

```bash
# Set environment variables (if not already set)
export STM32CUBE_PATH="$(pwd)/vendor/STM32CubeF4"

# For ARM GCC (default)
export ARM_TOOLCHAIN_PATH="/opt/arm-gnu-toolchain-*/bin"

# OR for Clang with ARM target
export USE_CLANG_ARM=ON

# Configure for debug build
cmake --preset stm32f429-debug

# Or for release build
cmake --preset stm32f429-release
```

### Optional: Linker Script

By default, no linker script is specified (it will be added in a later milestone). To use a custom linker script:

```bash
# Set linker script path
export LINKER_SCRIPT_PATH="$(pwd)/cmake/STM32F429ZITx_FLASH.ld"

# Then configure normally
cmake --preset stm32f429-debug
```

The toolchain will automatically use the linker script if `LINKER_SCRIPT_PATH` is set.

### Build

```bash
# Build debug version
cmake --build --preset stm32f429-debug

# Or build release version
cmake --build --preset stm32f429-release
```

### Build Artifacts

The build produces:
- **ELF binary**: `build/stm32f429-debug/hm11_driver.elf`
- **Memory map**: Printed during linking
- **Compile commands**: `build/stm32f429-debug/compile_commands.json`

To generate additional formats:

```bash
# Generate binary file for flashing
arm-none-eabi-objcopy -O binary \
    build/stm32f429-debug/hm11_driver.elf \
    build/stm32f429-debug/hm11_driver.bin

# Generate hex file
arm-none-eabi-objcopy -O ihex \
    build/stm32f429-debug/hm11_driver.elf \
    build/stm32f429-debug/hm11_driver.hex

# Display size information
arm-none-eabi-size build/stm32f429-debug/hm11_driver.elf
```

## Compiler Flags

The toolchain file configures the following ARM Cortex-M4 flags:

### CPU and Architecture
- `-mcpu=cortex-m4` - Target Cortex-M4 processor
- `-mthumb` - Use Thumb instruction set (required for Cortex-M)
- `-mfloat-abi=hard` - Use hardware floating point ABI
- `-mfpu=fpv4-sp-d16` - Single-precision FPU with 16 double registers

### Optimization
- **Debug**: `-O0 -g3 -gdwarf-2` - No optimization, full debug symbols
- **Release**: `-Os -flto` - Optimize for size with link-time optimization

### Linker Flags
- `-Wl,--gc-sections` - Remove unused code sections
- `-Wl,--print-memory-usage` - Print memory usage after linking
- `--specs=nano.specs` - Use newlib-nano (smaller C library)
- `--specs=nosys.specs` - Disable system calls (bare-metal)

### Preprocessor Definitions
- `STM32F429xx` - STM32F429 device family
- `USE_FULL_ASSERT` - Enable runtime assertions
- `ARM_MATH_CM4` - Use ARM CMSIS DSP for Cortex-M4
- `__FPU_PRESENT=1`, `__FPU_USED=1` - FPU configuration

## CMake Preset Configuration

The `CMakePresets.json` file defines two presets:

### stm32f429-debug
- Debug symbols enabled
- No optimization (`-O0`)
- Assertions enabled
- Suitable for development and debugging

### stm32f429-release
- Size optimization (`-Os`)
- Link-time optimization (LTO)
- Suitable for production deployment

### Custom Preset

To create a custom preset, add to `CMakePresets.json`:

```json
{
  "name": "stm32f429-custom",
  "inherits": "stm32f429-debug",
  "cacheVariables": {
    "MY_CUSTOM_OPTION": "ON"
  }
}
```

## Coexistence with Host Builds

The CMake configuration supports both cross-compilation (ARM) and host builds (x86/x64) simultaneously:

```bash
# Host build for testing on x86 Linux
cmake -B build/host -DCMAKE_BUILD_TYPE=Debug
cmake --build build/host

# ARM cross-compilation for STM32F429
cmake --preset stm32f429-debug
cmake --build --preset stm32f429-debug
```

The main `CMakeLists.txt` remains platform-agnostic. Platform-specific settings come from:
- Toolchain file (`cmake/toolchain-arm-none-eabi.cmake`)
- CMake presets (`CMakePresets.json`)

## Troubleshooting

### ARM Toolchain Not Found

```
CMake Error: Could not find toolchain file
```

**Solution**: Ensure `arm-none-eabi-gcc` is in PATH or set `ARM_TOOLCHAIN_PATH`:
```bash
export ARM_TOOLCHAIN_PATH="/opt/arm-gnu-toolchain-13.2.rel1/bin"
```

**Alternative (Clang)**: To use Clang instead:
```bash
export USE_CLANG_ARM=ON
cmake --preset stm32f429-debug
```

### CMSIS Headers Not Found

```
fatal error: core_cm4.h: No such file or directory
```

**Solution**: Set `CMSIS_PATH` or `STM32CUBE_PATH` environment variables:
```bash
export STM32CUBE_PATH="$(pwd)/vendor/STM32CubeF4"
```

### Linker Errors

```
undefined reference to `_sbrk'
```

**Solution**: This is expected for bare-metal builds. The `--specs=nosys.specs` flag provides stubs for system calls. If you need custom implementations, provide your own syscalls.c.

### Memory Overflow

```
region `FLASH' overflowed by XXX bytes
```

**Solution**:
1. Check linker script memory regions
2. Enable size optimization (`-Os`)
3. Enable link-time optimization (`-flto`)
4. Remove unused code/features

## Flashing and Debugging

### Flashing with OpenOCD

```bash
# Install OpenOCD
sudo apt-get install openocd

# Flash the binary
openocd -f board/stm32f429discovery.cfg \
    -c "program build/stm32f429-debug/hm11_driver.elf verify reset exit"
```

### Debugging with GDB

```bash
# Terminal 1: Start OpenOCD
openocd -f board/stm32f429discovery.cfg

# Terminal 2: Connect GDB
arm-none-eabi-gdb build/stm32f429-debug/hm11_driver.elf
(gdb) target extended-remote localhost:3333
(gdb) monitor reset halt
(gdb) load
(gdb) continue
```

## Next Steps

After successful cross-compilation:
1. Review examples in `examples/` directory for STM32-specific usage
2. Implement platform-specific code in `src/platform/stm32/`
3. Add linker scripts for memory layout configuration
4. Integrate with OpenOCD/ST-Link for flashing and debugging

## References

- [ARM GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads)
- [STM32CubeF4 Firmware](https://www.st.com/en/embedded-software/stm32cubef4.html)
- [CMSIS Documentation](https://arm-software.github.io/CMSIS_5/)
- [STM32F429 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00031020.pdf)
- [STM32F429 Discovery User Manual](https://www.st.com/resource/en/user_manual/dm00093903.pdf)
- [CMake Cross-Compiling](https://cmake.org/cmake/help/latest/manual/cmake-toolchains.7.html)
