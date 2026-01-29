// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2015-2016, AdaCore (original Ada implementation)
// Copyright (C) 2025, Migration to C++ (this implementation)
//
// HAL Base Types - Foundation types for hardware abstraction
//
// This header provides the C++ equivalent of the Ada HAL package (hal.ads),
// defining basic unsigned integer types and array types used throughout the
// hardware abstraction layer.
//
// Ada Source: hal.ads (166 lines)
// Migration: This file focuses on the core types (UInt8, UInt16, UInt32, UInt64)
//            and array types. The extensive set of bit-width types (UInt2-UInt63)
//            are primarily for register manipulation and not needed in the initial
//            C++ implementation. They can be added later if required.
//
// Namespace Organization (Decision #24):
// - Ada package HAL → C++ namespace hm11::hal
// - Directory structure mirrors namespace: include/hm11/hal/base_types.hpp
// - Uses C++17 nested namespace syntax

#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace hm11::hal {

// =============================================================================
// Unsigned Integer Types
// =============================================================================
// These types provide direct mappings to Ada's UInt8, UInt16, UInt32, UInt64
// from the HAL package. In Ada, these are derived from Interfaces.Unsigned_*
// types. In C++, we use the standard <cstdint> types.

/// @brief 8-bit unsigned integer type
/// @details Maps to Ada: type UInt8 is new Interfaces.Unsigned_8;
using UInt8 = std::uint8_t;

/// @brief 16-bit unsigned integer type
/// @details Maps to Ada: type UInt16 is new Interfaces.Unsigned_16;
using UInt16 = std::uint16_t;

/// @brief 32-bit unsigned integer type
/// @details Maps to Ada: type UInt32 is new Interfaces.Unsigned_32;
using UInt32 = std::uint32_t;

/// @brief 64-bit unsigned integer type
/// @details Maps to Ada: type UInt64 is new Interfaces.Unsigned_64;
using UInt64 = std::uint64_t;

// =============================================================================
// Array Types
// =============================================================================
// Ada's array types are unconstrained (dynamic size determined at runtime).
// In C++, we provide type aliases for std::span which gives us a non-owning
// view of a contiguous sequence of elements with dynamic size.
//
// Ada: type UInt8_Array is array (Natural range <>) of UInt8;
// C++: std::span<UInt8> - non-owning view, can be constructed from arrays,
//                        vectors, or raw pointers + size
//
// For cases where fixed-size arrays are needed, users can use std::array<T, N>
// directly. For owned dynamic arrays, std::vector<T> should be used.

/// @brief Dynamic view of UInt8 elements (non-owning)
/// @details Maps to Ada: type UInt8_Array is array (Natural range <>) of UInt8;
///          This is a non-owning view that can reference any contiguous
///          sequence of UInt8 elements (arrays, vectors, raw buffers).
///          For owned storage, use std::vector<UInt8> or std::array<UInt8, N>.
using UInt8_Array = std::span<UInt8>;

/// @brief Dynamic view of UInt16 elements (non-owning)
/// @details Maps to Ada: type UInt16_Array is array (Natural range <>) of UInt16;
using UInt16_Array = std::span<UInt16>;

/// @brief Dynamic view of UInt32 elements (non-owning)
/// @details Maps to Ada: type UInt32_Array is array (Natural range <>) of UInt32;
using UInt32_Array = std::span<UInt32>;

// Const versions for read-only views
using UInt8_Array_Const = std::span<const UInt8>;
using UInt16_Array_Const = std::span<const UInt16>;
using UInt32_Array_Const = std::span<const UInt32>;

// =============================================================================
// Type Traits Validation
// =============================================================================
// These static assertions ensure our types have the expected properties
// that match Ada's type system guarantees.

static_assert(sizeof(UInt8) == 1, "UInt8 must be 1 byte");
static_assert(sizeof(UInt16) == 2, "UInt16 must be 2 bytes");
static_assert(sizeof(UInt32) == 4, "UInt32 must be 4 bytes");
static_assert(sizeof(UInt64) == 8, "UInt64 must be 8 bytes");

static_assert(std::is_unsigned_v<UInt8>, "UInt8 must be unsigned");
static_assert(std::is_unsigned_v<UInt16>, "UInt16 must be unsigned");
static_assert(std::is_unsigned_v<UInt32>, "UInt32 must be unsigned");
static_assert(std::is_unsigned_v<UInt64>, "UInt64 must be unsigned");

// Ensure types are standard layout (can be used in hardware register access)
static_assert(std::is_standard_layout_v<UInt8>, "UInt8 must be standard layout");
static_assert(std::is_standard_layout_v<UInt16>, "UInt16 must be standard layout");
static_assert(std::is_standard_layout_v<UInt32>, "UInt32 must be standard layout");
static_assert(std::is_standard_layout_v<UInt64>, "UInt64 must be standard layout");

// Ensure types are trivially copyable (safe for memcpy, DMA operations)
static_assert(std::is_trivially_copyable_v<UInt8>,
              "UInt8 must be trivially copyable");
static_assert(std::is_trivially_copyable_v<UInt16>,
              "UInt16 must be trivially copyable");
static_assert(std::is_trivially_copyable_v<UInt32>,
              "UInt32 must be trivially copyable");
static_assert(std::is_trivially_copyable_v<UInt64>,
              "UInt64 must be trivially copyable");

}  // namespace hm11::hal
