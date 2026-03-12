# STM32F429 Cross-Compilation Setup

This document explains how to set up your development environment for cross-compiling the HM11 driver for the STM32F429 Discovery board.

## Overview

The HM11 driver supports cross-compilation to ARM Cortex-M4 targets, specifically the STM32F429 Discovery board. This is achieved through CMake presets that configure the ARM toolchain, CMSIS headers, and platform-specific compiler flags while keeping the main build system platform-agnostic.

## Prerequisites

### 1. ARM Toolchain

You need the ARM GNU Toolchain (arm-none-eabi) installed on your system.

**Ubuntu/Debian:**
```bash
sudo apt-get update
sudo apt-get install gcc-arm-none-eabi gdb-arm-none-eabi binutils-arm-none-eabi
```

**Fedora/RHEL:**
```bash
sudo dnf install arm-none-eabi-gcc-cs arm-none-eabi-newlib
```

**macOS (via Homebrew):**
```bash
brew install arm-none-eabi-gcc
```

**Windows:**
Download and install from: https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm/downloads

**Verification:**
```bash
arm-none-eabi-gcc --version
```

### 2. CMSIS Headers

The Cortex Microcontroller Software Interface Standard (CMSIS) headers are required for STM32 development.

**Option A: Download STM32CubeF4 Package (Recommended)**

1. Download STM32CubeF4 from ST:
   https://www.st.com/en/embedded-software/stm32cubef4.html

2. Extract the package to a known location, e.g., `~/STM32Cube/STM32CubeF4`

3. The CMSIS headers will be at:
   - Core: `STM32CubeF4/Drivers/CMSIS/Include/`
   - Device: `STM32CubeF4/Drivers/CMSIS/Device/ST/STM32F4xx/Include/`

**Option B: Use git repository**

```bash
# Clone STM32CubeF4 repository
git clone https://github.com/STMicroelectronics/STM32CubeF4.git ~/STM32Cube/STM32CubeF4

# CMSIS paths:
# - Core: ~/STM32Cube/STM32CubeF4/Drivers/CMSIS/Include/
# - Device: ~/STM32Cube/STM32CubeF4/Drivers/CMSIS/Device/ST/STM32F4xx/Include/
```

### 3. CMake

Ensure you have CMake 3.20 or newer:

```bash
cmake --version
```

If you need to upgrade, see https://cmake.org/download/

## Configuration

### Environment Variables

Set the CMSIS include paths as environment variables. Add these to your shell profile (`.bashrc`, `.zshrc`, etc.):

```bash
# CMSIS Core headers (ARM Cortex-M common definitions)
export CMSIS_INCLUDE_DIR="$HOME/STM32Cube/STM32CubeF4/Drivers/CMSIS/Include"

# CMSIS Device headers (STM32F4-specific definitions)
export STM32_CMSIS_DEVICE_INCLUDE_DIR="$HOME/STM32Cube/STM32CubeF4/Drivers/CMSIS/Device/ST/STM32F4xx/Include"
```

After adding these, reload your shell or source the profile:
```bash
source ~/.bashrc  # or ~/.zshrc
```

### Alternative: Per-Project Configuration

You can also set these variables per-project by creating a local CMake preset override. Create `CMakeUserPresets.json` (git-ignored):

```json
{
  "version": 3,
  "configurePresets": [
    {
      "name": "my-stm32f429-debug",
      "inherits": "stm32f429-debug",
      "cacheVariables": {
        "CMSIS_INCLUDE_DIR": "/path/to/your/STM32CubeF4/Drivers/CMSIS/Include",
        "STM32_CMSIS_DEVICE_INCLUDE_DIR": "/path/to/your/STM32CubeF4/Drivers/CMSIS/Device/ST/STM32F4xx/Include"
      }
    }
  ]
}
```

## Building for STM32F429

### Using CMake Presets (Recommended)

1. **List available presets:**
   ```bash
   cmake --list-presets
   ```

   You should see:
   - `stm32f429-debug` - Debug build for STM32F429
   - `stm32f429-release` - Release build for STM32F429
   - `host-debug` - Native build for your development machine
   - `host-release` - Native optimized build for your development machine

2. **Configure for STM32F429 (Debug):**
   ```bash
   cmake --preset stm32f429-debug
   ```

3. **Build:**
   ```bash
   cmake --build --preset stm32f429-debug
   ```

4. **For Release builds:**
   ```bash
   cmake --preset stm32f429-release
   cmake --build --preset stm32f429-release
   ```

### Manual Configuration (Advanced)

If you prefer not to use presets:

```bash
mkdir -p build/stm32f429-debug
cd build/stm32f429-debug

cmake ../.. \
  -DCMAKE_TOOLCHAIN_FILE=../../cmake/toolchain-arm-none-eabi.cmake \
  -DCMAKE_BUILD_TYPE=Debug \
  -DPLATFORM_STM32F429=ON \
  -DSTM32_DEVICE=STM32F429xx \
  -DCMSIS_INCLUDE_DIR="$CMSIS_INCLUDE_DIR" \
  -DSTM32_CMSIS_DEVICE_INCLUDE_DIR="$STM32_CMSIS_DEVICE_INCLUDE_DIR"

cmake --build . --parallel
```

## Verifying the Build

After a successful build, you should see output like:

```
-- ARM Toolchain configured:
--   Compiler: arm-none-eabi-g++
--   CPU Flags: -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
--   System: Generic
--   Processor: ARM
-- Configuring for STM32F429 platform
--   STM32 Device: STM32F429xx
--   CMSIS Include: /path/to/CMSIS/Include
--   STM32 CMSIS Device Include: /path/to/STM32F4xx/Include
```

## Target Hardware

**Board:** STM32F429 Discovery
**MCU:** STM32F429ZIT6
**Architecture:** ARM Cortex-M4F
**Clock:** Up to 180 MHz
**Flash:** 2 MB
**RAM:** 256 KB
**FPU:** Yes (hardware floating-point, fpv4-sp-d16)

## Compiler Flags

The toolchain automatically applies these flags for STM32F429:

- `-mcpu=cortex-m4` - Target Cortex-M4 processor
- `-mthumb` - Use Thumb instruction set (required for Cortex-M)
- `-mfloat-abi=hard` - Use hardware floating-point ABI
- `-mfpu=fpv4-sp-d16` - FPU configuration (single-precision, 16 double registers)
- `-ffunction-sections` - Place each function in its own section
- `-fdata-sections` - Place each data item in its own section
- `-fno-exceptions` - Disable C++ exceptions (embedded)
- `-fno-rtti` - Disable runtime type information (embedded)

Linker flags:
- `-Wl,--gc-sections` - Remove unused sections (reduces binary size)
- `-specs=nano.specs` - Use newlib-nano (smaller C library)
- `-specs=nosys.specs` - No system calls (bare-metal)

## Troubleshooting

### Toolchain Not Found

**Error:** `CMake Error: Could not find toolchain file`

**Solution:** Ensure arm-none-eabi-gcc is in your PATH:
```bash
which arm-none-eabi-gcc
export PATH=$PATH:/path/to/arm-toolchain/bin
```

### CMSIS Headers Not Found

**Error:** `CMSIS_INCLUDE_DIR not set or does not exist`

**Solution:**
1. Verify environment variables are set:
   ```bash
   echo $CMSIS_INCLUDE_DIR
   echo $STM32_CMSIS_DEVICE_INCLUDE_DIR
   ```

2. Check paths exist:
   ```bash
   ls $CMSIS_INCLUDE_DIR/core_cm4.h
   ls $STM32_CMSIS_DEVICE_INCLUDE_DIR/stm32f4xx.h
   ```

3. If missing, download STM32CubeF4 and update environment variables

### Wrong Toolchain Selected

**Error:** Building with wrong compiler (e.g., system gcc instead of arm-none-eabi-gcc)

**Solution:** Clean build directory and reconfigure:
```bash
rm -rf build/stm32f429-debug
cmake --preset stm32f429-debug
```

## Testing on Host vs Target

**Host builds** (x86/x64) are for unit testing and development:
```bash
cmake --preset host-debug
cmake --build --preset host-debug
ctest --preset host-debug
```

**Target builds** (STM32F429) are for deployment:
```bash
cmake --preset stm32f429-debug
cmake --build --preset stm32f429-debug
# Deploy to hardware (future milestone)
```

Note: Unit tests are automatically disabled for embedded builds since they cannot run on the target without a test harness.

## Next Steps

- See [BUILD.md](BUILD.md) for general build system documentation
- See [README.md](README.md) for project overview
- Future milestones will add linker scripts, startup code, and example applications

## References

- [ARM GNU Toolchain Documentation](https://developer.arm.com/tools-and-software/open-source-software/developer-tools/gnu-toolchain/gnu-rm)
- [CMSIS Documentation](https://arm-software.github.io/CMSIS_5/)
- [STM32CubeF4 Repository](https://github.com/STMicroelectronics/STM32CubeF4)
- [STM32F429 Reference Manual](https://www.st.com/resource/en/reference_manual/dm00031020-stm32f405-415-stm32f407-417-stm32f427-437-and-stm32f429-439-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf)
- [CMake Toolchains Documentation](https://cmake.org/cmake/help/latest/manual/cmake-toolchains.7.html)
