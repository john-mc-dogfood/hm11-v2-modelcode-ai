//==============================================================================
// HAL Base Types
//==============================================================================
// This file provides the foundational type definitions for the HM11 driver
// hardware abstraction layer, migrated from Ada's HAL package (hal.ads).
//
// Ada-to-C++ Type Mapping:
// - Ada UInt8/16/32/64  → C++ uint8_t/16_t/32_t/64_t (via using declarations)
// - Ada UInt8_Array     → C++ std::span<UInt8> (for dynamic views)
// - Ada UInt16_Array    → C++ std::span<UInt16> (for dynamic views)
// - Ada UInt32_Array    → C++ std::span<UInt32> (for dynamic views)
//
// Namespace Organization (Decision #24):
// This file establishes the hierarchical namespace structure where
// include/hm11/hal/base_types.hpp maps to namespace hm11::hal, mirroring
// Ada's HAL package hierarchy.
//
// Note: The Ada HAL package includes extensive bit-width types (UInt2-UInt63)
// primarily for register manipulation. These are not included in this initial
// C++ implementation as they are not required by the HM11 driver core logic.
// If needed for hardware register access, they can be added later.
//==============================================================================

#pragma once

#include <cstdint>
#include <span>
#include <array>

namespace hm11::hal {

//------------------------------------------------------------------------------
// Basic unsigned integer types
//------------------------------------------------------------------------------

/// 8-bit unsigned integer type (maps to Ada's UInt8)
using UInt8 = std::uint8_t;

/// 16-bit unsigned integer type (maps to Ada's UInt16)
using UInt16 = std::uint16_t;

/// 32-bit unsigned integer type (maps to Ada's UInt32)
using UInt32 = std::uint32_t;

/// 64-bit unsigned integer type (maps to Ada's UInt64)
using UInt64 = std::uint64_t;

//------------------------------------------------------------------------------
// Array types
//------------------------------------------------------------------------------
// Ada's array types are unconstrained (dynamic size), so we use std::span
// for zero-overhead dynamic views of contiguous sequences. std::span provides
// bounds checking in debug builds and zero overhead in release builds.
//------------------------------------------------------------------------------

/// Dynamic view of 8-bit unsigned integers (maps to Ada's UInt8_Array)
/// This is a non-owning view; the underlying storage must outlive the span
using UInt8_Array = std::span<UInt8>;

/// Dynamic view of 16-bit unsigned integers (maps to Ada's UInt16_Array)
/// This is a non-owning view; the underlying storage must outlive the span
using UInt16_Array = std::span<UInt16>;

/// Dynamic view of 32-bit unsigned integers (maps to Ada's UInt32_Array)
/// This is a non-owning view; the underlying storage must outlive the span
using UInt32_Array = std::span<UInt32>;

/// Const view of 8-bit unsigned integers (read-only access)
using UInt8_Array_Const = std::span<const UInt8>;

/// Const view of 16-bit unsigned integers (read-only access)
using UInt16_Array_Const = std::span<const UInt16>;

/// Const view of 32-bit unsigned integers (read-only access)
using UInt32_Array_Const = std::span<const UInt32>;

} // namespace hm11::hal
