# ARM Cortex-M Toolchain File for STM32F429
#
# This toolchain file configures CMake for cross-compilation to ARM Cortex-M4
# processors, specifically targeting the STM32F429 Discovery board.
#
# Usage:
#   cmake -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-arm-none-eabi.cmake ..
#
# Or use via CMake preset:
#   cmake --preset stm32f429-debug
#
# Prerequisites:
#   - ARM GNU Toolchain (arm-none-eabi-gcc) installed and in PATH
#   - OR Clang with ARM target support (clang --target=arm-none-eabi)
#
# Environment Variables:
#   USE_CLANG_ARM        - Set to ON to use Clang instead of GCC
#   ARM_TOOLCHAIN_PATH   - Optional path to ARM GCC toolchain bin directory
#   CLANG_PATH           - Optional path to Clang installation bin directory
#   LINKER_SCRIPT_PATH   - Path to linker script (will be created in later milestone)

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR ARM)

# Prevent CMake from testing the compiler (cross-compilation)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

# Select toolchain: Clang with ARM target or ARM GCC
if(USE_CLANG_ARM OR DEFINED ENV{USE_CLANG_ARM})
    # Clang with ARM target support
    message(STATUS "Using Clang for ARM cross-compilation")

    if(DEFINED ENV{CLANG_PATH})
        set(CMAKE_C_COMPILER "$ENV{CLANG_PATH}/clang")
        set(CMAKE_CXX_COMPILER "$ENV{CLANG_PATH}/clang++")
    else()
        find_program(CLANG_CC clang)
        find_program(CLANG_CXX clang++)

        if(CLANG_CC AND CLANG_CXX)
            set(CMAKE_C_COMPILER ${CLANG_CC})
            set(CMAKE_CXX_COMPILER ${CLANG_CXX})
        else()
            message(FATAL_ERROR "Clang not found. Install Clang or set CLANG_PATH environment variable.")
        endif()
    endif()

    # Clang requires --target flag for cross-compilation
    set(ARM_TARGET_FLAG "--target=arm-none-eabi")
    set(CMAKE_C_COMPILER_TARGET arm-none-eabi)
    set(CMAKE_CXX_COMPILER_TARGET arm-none-eabi)
    set(CMAKE_ASM_COMPILER ${CMAKE_C_COMPILER})

    # Clang utilities
    find_program(ARM_OBJCOPY llvm-objcopy)
    find_program(ARM_OBJDUMP llvm-objdump)
    find_program(ARM_SIZE llvm-size)

else()
    # ARM GNU Toolchain (default)
    message(STATUS "Using ARM GNU Toolchain (arm-none-eabi-gcc)")

    if(DEFINED ENV{ARM_TOOLCHAIN_PATH})
        set(ARM_TOOLCHAIN_PATH $ENV{ARM_TOOLCHAIN_PATH})
        set(CMAKE_C_COMPILER "${ARM_TOOLCHAIN_PATH}/arm-none-eabi-gcc")
        set(CMAKE_CXX_COMPILER "${ARM_TOOLCHAIN_PATH}/arm-none-eabi-g++")
        set(CMAKE_ASM_COMPILER "${ARM_TOOLCHAIN_PATH}/arm-none-eabi-gcc")
    else()
        # Search for toolchain in PATH
        find_program(ARM_CC arm-none-eabi-gcc)
        find_program(ARM_CXX arm-none-eabi-g++)
        find_program(ARM_ASM arm-none-eabi-gcc)

        if(ARM_CC AND ARM_CXX AND ARM_ASM)
            set(CMAKE_C_COMPILER ${ARM_CC})
            set(CMAKE_CXX_COMPILER ${ARM_CXX})
            set(CMAKE_ASM_COMPILER ${ARM_ASM})
        else()
            message(FATAL_ERROR "ARM toolchain not found. Install arm-none-eabi-gcc or set ARM_TOOLCHAIN_PATH environment variable.")
        endif()
    endif()

    # ARM GNU Toolchain utilities
    find_program(ARM_OBJCOPY arm-none-eabi-objcopy)
    find_program(ARM_OBJDUMP arm-none-eabi-objdump)
    find_program(ARM_SIZE arm-none-eabi-size)
    find_program(ARM_GDB arm-none-eabi-gdb)

    set(ARM_TARGET_FLAG "")
endif()

# Cortex-M4 specific flags
# -mcpu=cortex-m4: Target Cortex-M4 processor
# -mthumb: Use Thumb instruction set (required for Cortex-M)
# -mfloat-abi=hard: Use hardware floating point ABI
# -mfpu=fpv4-sp-d16: Use single-precision FPU with 16 double registers
set(CPU_FLAGS "-mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16")

# Common C/C++ flags
set(CMAKE_C_FLAGS_INIT "${ARM_TARGET_FLAG} ${CPU_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "${ARM_TARGET_FLAG} ${CPU_FLAGS}")
set(CMAKE_ASM_FLAGS_INIT "${ARM_TARGET_FLAG} ${CPU_FLAGS}")

# Debug flags
set(CMAKE_C_FLAGS_DEBUG_INIT "-O0 -g3 -gdwarf-2")
set(CMAKE_CXX_FLAGS_DEBUG_INIT "-O0 -g3 -gdwarf-2")

# Release flags
# -Os: Optimize for size (important for embedded systems)
# -flto: Link-time optimization
set(CMAKE_C_FLAGS_RELEASE_INIT "-Os -flto")
set(CMAKE_CXX_FLAGS_RELEASE_INIT "-Os -flto")

# Linker script configuration (will be provided in later milestone)
# User can set LINKER_SCRIPT_PATH to specify a custom linker script
if(DEFINED LINKER_SCRIPT_PATH OR DEFINED ENV{LINKER_SCRIPT_PATH})
    if(DEFINED ENV{LINKER_SCRIPT_PATH})
        set(LINKER_SCRIPT_PATH $ENV{LINKER_SCRIPT_PATH})
    endif()
    set(LINKER_SCRIPT_FLAG "-T${LINKER_SCRIPT_PATH}")
    message(STATUS "Using linker script: ${LINKER_SCRIPT_PATH}")
else()
    set(LINKER_SCRIPT_FLAG "")
    message(STATUS "No linker script specified (LINKER_SCRIPT_PATH not set)")
endif()

# Linker flags
# -Wl,--gc-sections: Remove unused sections
# -Wl,--print-memory-usage: Print memory usage summary
set(CMAKE_EXE_LINKER_FLAGS_INIT "${ARM_TARGET_FLAG} ${CPU_FLAGS} ${LINKER_SCRIPT_FLAG} -Wl,--gc-sections -Wl,--print-memory-usage --specs=nano.specs --specs=nosys.specs")

# Prevent CMake from adding -rdynamic flag (not supported by arm-none-eabi)
set(CMAKE_SHARED_LIBRARY_LINK_C_FLAGS "")
set(CMAKE_SHARED_LIBRARY_LINK_CXX_FLAGS "")

# Search paths for libraries and includes
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)

# STM32-specific definitions (set by preset)
if(DEFINED STM32_DEVICE)
    add_compile_definitions(${STM32_DEVICE})
endif()

# Additional preprocessor definitions for embedded environment
add_compile_definitions(
    USE_FULL_ASSERT          # Enable assert checks
    ARM_MATH_CM4             # ARM CMSIS DSP library for Cortex-M4
    __FPU_PRESENT=1          # FPU is present
    __FPU_USED=1             # FPU is used
)

# CMSIS include paths (if specified)
# Note: Paths are configured even if they don't exist yet to allow
# users to configure build first and populate vendor directories later.
# The compiler will provide clear errors if headers are missing.
if(DEFINED CMSIS_PATH OR DEFINED ENV{CMSIS_PATH})
    if(DEFINED ENV{CMSIS_PATH})
        set(CMSIS_PATH $ENV{CMSIS_PATH})
    endif()
    include_directories(
        ${CMSIS_PATH}/Core/Include
        ${CMSIS_PATH}/DSP/Include
    )
    message(STATUS "CMSIS path configured: ${CMSIS_PATH}")
endif()

# STM32Cube device headers (if specified)
if(DEFINED STM32CUBE_PATH OR DEFINED ENV{STM32CUBE_PATH})
    if(DEFINED ENV{STM32CUBE_PATH})
        set(STM32CUBE_PATH $ENV{STM32CUBE_PATH})
    endif()
    include_directories(
        ${STM32CUBE_PATH}/Drivers/CMSIS/Device/ST/STM32F4xx/Include
    )
    message(STATUS "STM32Cube path configured: ${STM32CUBE_PATH}")
endif()

message(STATUS "ARM Toolchain Configuration:")
message(STATUS "  C Compiler: ${CMAKE_C_COMPILER}")
message(STATUS "  C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "  Target Device: ${STM32_DEVICE}")
message(STATUS "  CPU Flags: ${CPU_FLAGS}")
