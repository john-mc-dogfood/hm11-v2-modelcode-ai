/// @file base_types.hpp
/// @brief Hardware Abstraction Layer Base Types
///
/// This header provides fundamental unsigned integer types and array types
/// for hardware abstraction, migrated from Ada HAL package (hal.ads).
///
/// @section ada_mapping Ada Type Mapping
/// - Ada UInt8  (Interfaces.Unsigned_8)  -> C++ uint8_t
/// - Ada UInt16 (Interfaces.Unsigned_16) -> C++ uint16_t
/// - Ada UInt32 (Interfaces.Unsigned_32) -> C++ uint32_t
/// - Ada UInt64 (Interfaces.Unsigned_64) -> C++ uint64_t
/// - Ada UInt8_Array (unconstrained array) -> C++ std::span<UInt8>
///
/// @section namespace_org Namespace Organization (Decision #24)
/// - Ada package HAL -> C++ namespace hm11::hal
/// - Directory structure mirrors namespace: include/hm11/hal/base_types.hpp

#ifndef HM11_HAL_BASE_TYPES_HPP
#define HM11_HAL_BASE_TYPES_HPP

#include <array>
#include <cstdint>
#include <span>

/// @namespace hm11::hal
/// @brief Hardware Abstraction Layer namespace
///
/// Contains fundamental types for hardware abstraction, matching Ada's HAL package.
namespace hm11::hal {

/// @brief 8-bit unsigned integer type
/// @details Maps to Ada's HAL.UInt8 (Interfaces.Unsigned_8)
using UInt8 = std::uint8_t;

/// @brief 16-bit unsigned integer type
/// @details Maps to Ada's HAL.UInt16 (Interfaces.Unsigned_16)
using UInt16 = std::uint16_t;

/// @brief 32-bit unsigned integer type
/// @details Maps to Ada's HAL.UInt32 (Interfaces.Unsigned_32)
using UInt32 = std::uint32_t;

/// @brief 64-bit unsigned integer type
/// @details Maps to Ada's HAL.UInt64 (Interfaces.Unsigned_64)
using UInt64 = std::uint64_t;

/// @brief Dynamic view of 8-bit unsigned integers
/// @details Maps to Ada's HAL.UInt8_Array (unconstrained array).
/// Uses C++20 std::span for dynamic-size, non-owning views with zero overhead.
/// For read-write access to mutable data.
using UInt8Array = std::span<UInt8>;

/// @brief Read-only view of 8-bit unsigned integers
/// @details Const version of UInt8Array for read-only access.
using UInt8ConstArray = std::span<const UInt8>;

/// @brief Dynamic view of 16-bit unsigned integers
/// @details Maps to Ada's HAL.UInt16_Array (unconstrained array).
/// For read-write access to mutable data.
using UInt16Array = std::span<UInt16>;

/// @brief Read-only view of 16-bit unsigned integers
/// @details Const version of UInt16Array for read-only access.
using UInt16ConstArray = std::span<const UInt16>;

/// @brief Dynamic view of 32-bit unsigned integers
/// @details Maps to Ada's HAL.UInt32_Array (unconstrained array).
/// For read-write access to mutable data.
using UInt32Array = std::span<UInt32>;

/// @brief Read-only view of 32-bit unsigned integers
/// @details Const version of UInt32Array for read-only access.
using UInt32ConstArray = std::span<const UInt32>;

/// @note The Ada HAL package defines many additional bit-width types
/// (UInt2, UInt3, ..., UInt63) primarily for register field manipulation.
/// These are not migrated in this initial implementation as they are not
/// required by the HM11 driver. If needed in future, they can be added
/// using std::bitset or custom bit-field structures.

}  // namespace hm11::hal

#endif // HM11_HAL_BASE_TYPES_HPP
