#===============================================================================
# ARM Cortex-M4 Toolchain File for STM32F429
#===============================================================================
# This toolchain file configures CMake for cross-compilation to ARM Cortex-M4
# processors (specifically STM32F429 Discovery board).
#
# Usage:
#   cmake -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-arm-none-eabi.cmake ...
#   OR use via CMakePresets.json preset configuration
#
# Prerequisites:
#   - ARM GNU Toolchain (arm-none-eabi-gcc) installed and in PATH
#   - Alternative: Clang with ARM target support
#===============================================================================

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# Prevent CMake from testing the compiler (requires runtime, which we don't have for bare-metal)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

#-------------------------------------------------------------------------------
# Toolchain Paths
#-------------------------------------------------------------------------------
# Try to find the ARM toolchain. Users can override by setting environment
# variables: ARM_TOOLCHAIN_PATH, CC, CXX

if(DEFINED ENV{ARM_TOOLCHAIN_PATH})
    set(TOOLCHAIN_PREFIX "$ENV{ARM_TOOLCHAIN_PATH}/arm-none-eabi-")
else()
    set(TOOLCHAIN_PREFIX "arm-none-eabi-")
endif()

# Set compilers
set(CMAKE_C_COMPILER "${TOOLCHAIN_PREFIX}gcc")
set(CMAKE_CXX_COMPILER "${TOOLCHAIN_PREFIX}g++")
set(CMAKE_ASM_COMPILER "${TOOLCHAIN_PREFIX}gcc")

# Set other tools
set(CMAKE_AR "${TOOLCHAIN_PREFIX}ar")
set(CMAKE_OBJCOPY "${TOOLCHAIN_PREFIX}objcopy")
set(CMAKE_OBJDUMP "${TOOLCHAIN_PREFIX}objdump")
set(CMAKE_SIZE "${TOOLCHAIN_PREFIX}size")
set(CMAKE_RANLIB "${TOOLCHAIN_PREFIX}ranlib")

#-------------------------------------------------------------------------------
# Target-Specific Compiler Flags
#-------------------------------------------------------------------------------
# These flags match the Ada target configuration: arm-eabi, Cortex-M4 with FPU

# CPU and architecture flags for Cortex-M4 with hardware FPU
set(CPU_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16")

# Common flags for both C and C++
set(COMMON_FLAGS "${CPU_FLAGS} -ffunction-sections -fdata-sections")

# C-specific flags
set(CMAKE_C_FLAGS_INIT "${COMMON_FLAGS}")

# C++-specific flags
set(CMAKE_CXX_FLAGS_INIT "${COMMON_FLAGS} -fno-exceptions -fno-rtti")

# Linker flags
set(CMAKE_EXE_LINKER_FLAGS_INIT "${CPU_FLAGS} -Wl,--gc-sections -specs=nano.specs -specs=nosys.specs")

#-------------------------------------------------------------------------------
# Search Paths
#-------------------------------------------------------------------------------
# Configure where CMake should look for libraries and includes

set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

#-------------------------------------------------------------------------------
# Build Configuration
#-------------------------------------------------------------------------------

# Disable position-independent code (not applicable for bare-metal)
set(CMAKE_POSITION_INDEPENDENT_CODE OFF)

message(STATUS "ARM Toolchain configured:")
message(STATUS "  Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "  CPU Flags: ${CPU_FLAGS}")
message(STATUS "  System: ${CMAKE_SYSTEM_NAME}")
message(STATUS "  Processor: ${CMAKE_SYSTEM_PROCESSOR}")
