//==============================================================================
// Ranged Integer Template with Compile-Time Bounds Validation
//==============================================================================
// This file provides the RangedInteger<T, Min, Max, Tag> template class for
// Ada-style range-constrained integer types, migrated from Ada's HM11 package
// (hm11.ads).
//
// Ada-to-C++ Type Mapping:
// - Ada type Persent is range 0 .. 100;
//   → C++ using Percent = RangedInteger<int, 0, 100, PercentTag>;
// - Ada type Layer_Connection_Latency is range 0 .. 4;
//   → C++ using Layer_Connection_Latency = RangedInteger<int, 0, 4, LatencyTag>;
// - Ada type MAC_White_List_Index is range 1 .. 3;
//   → C++ using MAC_White_List_Index = RangedInteger<int, 1, 3, WhiteListIndexTag>;
// - Ada subtype PIO_Number is Positive range 1 .. 3;
//   → C++ using PIO_Number = RangedInteger<int, 1, 3, PIONumberTag>;
// - Ada subtype Discovery_Time is Positive range 1 .. 9;
//   → C++ using Discovery_Time = RangedInteger<int, 1, 9, DiscoveryTimeTag>;
// - Ada type PIO_Collection_Rate is range 0 .. 99;
//   → C++ using PIO_Collection_Rate = RangedInteger<int, 0, 99, CollectionRateTag>;
// - Ada subtype Temperature_Type is Natural range 0 .. 120;
//   → C++ using Temperature_Type = RangedInteger<int, 0, 120, TemperatureTag>;
// - Ada subtype Humidity_Type is Natural range 0 .. 100;
//   → C++ using Humidity_Type = RangedInteger<int, 0, 100, HumidityTag>;
// - Ada type Discovered_Index is range 0 .. 5;
//   → C++ using Discovered_Index = RangedInteger<int, 0, 5, DiscoveredIndexTag>;
//
// Design Decision #2 (Strong Type System Translation):
// This template class handles Ada's 11 range-constrained integer types with
// compile-time and runtime bounds validation. Combined with FixedString<N, Validator>,
// these two templates reduce ~2,100 lines of repetitive class definitions to ~230 lines.
//
// The Tag template parameter provides compile-time type safety, preventing
// accidental mixing of semantically different types with the same range
// (e.g., Percent and Humidity_Type are both 0..100 but are distinct types).
//
// All operations are constexpr and noexcept for zero-overhead abstraction and
// ISR safety. Validation uses assertions in debug builds and optional runtime
// saturation with -DENABLE_RUNTIME_RANGE_CHECKS.
//
// Namespace Organization (Decision #24):
// include/hm11/types/ranged_integer.hpp → namespace hm11::types
//==============================================================================

#pragma once

#include <cassert>
#include <compare>
#include <concepts>
#include <cstddef>
#include <type_traits>

namespace hm11::types {

//==============================================================================
// RangedInteger Template Class
//==============================================================================

/// Range-constrained integer type with compile-time bounds validation
///
/// This template provides Ada-style range-constrained integer types with
/// validation at construction and assignment. The Tag parameter ensures
/// type safety by making semantically different types incompatible even
/// if they have the same underlying type and range.
///
/// @tparam T Underlying integer type (int, long, etc.)
/// @tparam Min Minimum valid value (inclusive)
/// @tparam Max Maximum valid value (inclusive)
/// @tparam Tag Unique tag type for type safety (empty struct recommended)
///
/// Usage Example:
/// @code
///   // Define unique tag types
///   struct PercentTag {};
///   struct LatencyTag {};
///
///   // Create type aliases matching Ada types
///   using Percent = RangedInteger<int, 0, 100, PercentTag>;
///   using Layer_Connection_Latency = RangedInteger<int, 0, 4, LatencyTag>;
///
///   // Compile-time validated construction (constexpr)
///   constexpr Percent p{50};          // OK
///   // constexpr Percent p2{150};     // Compile error or assert
///
///   // Runtime validated construction
///   int user_input = get_user_input();
///   Percent p3{user_input};            // Asserts on out-of-range in debug
///
///   // Access
///   int val = p.value();               // Get underlying value
///   int val2 = static_cast<int>(p);    // Explicit conversion
///
///   // Arithmetic (with validation)
///   Percent p4 = p + Percent{10};      // OK if result in range
///   Percent p5 = p - Percent{5};       // OK if result in range
///
///   // Comparison
///   if (p < p3) { /* ... */ }
///   if (p == Percent{50}) { /* ... */ }
///
///   // Type safety: these won't compile (different Tag types)
///   // if (p == Latency{50}) { /* ... */ }  // Compile error
/// @endcode
///
/// Design Notes:
/// - Uses class (not struct) for encapsulation with private data members
/// - All operations are constexpr and noexcept for zero overhead and ISR safety
/// - Validation uses assertions (debug builds) or optional runtime saturation
/// - Tag parameter prevents accidental type mixing (e.g., Percent vs Humidity)
/// - Arithmetic operations validate results and assert/saturate on overflow
/// - No implicit conversions to/from underlying type (explicit casts required)
template<std::integral T, T Min, T Max, typename Tag>
class RangedInteger {
    static_assert(Min <= Max, "Min must be less than or equal to Max");

public:
    //--------------------------------------------------------------------------
    // Type Aliases
    //--------------------------------------------------------------------------
    using value_type = T;
    using tag_type = Tag;

    //--------------------------------------------------------------------------
    // Constants
    //--------------------------------------------------------------------------
    static constexpr T min_value = Min;
    static constexpr T max_value = Max;

    //--------------------------------------------------------------------------
    // Constructors
    //--------------------------------------------------------------------------

    /// Default constructor - initializes to minimum value
    /// This matches Ada's default initialization for range types
    constexpr RangedInteger() noexcept : value_(Min) {}

    /// Construct from value with validation
    /// @param value Value to initialize with (must be in [Min, Max])
    /// @note Asserts on out-of-range in debug builds
    /// @note Saturates to valid range if ENABLE_RUNTIME_RANGE_CHECKS is defined
    constexpr explicit RangedInteger(T value) noexcept : value_(clamp(value)) {
        assert(value >= Min && value <= Max && "Value out of range");
    }

    //--------------------------------------------------------------------------
    // Value Access
    //--------------------------------------------------------------------------

    /// Get underlying value
    /// @return The stored value (guaranteed to be in [Min, Max])
    constexpr T value() const noexcept {
        return value_;
    }

    /// Explicit conversion to underlying type
    constexpr explicit operator T() const noexcept {
        return value_;
    }

    //--------------------------------------------------------------------------
    // Arithmetic Operators
    //--------------------------------------------------------------------------

    /// Addition with validation
    /// @param rhs Right-hand side operand
    /// @return New RangedInteger with sum (clamped to valid range)
    constexpr RangedInteger operator+(const RangedInteger& rhs) const noexcept {
        const T result = value_ + rhs.value_;
        assert(result >= Min && result <= Max && "Addition overflow");
        return RangedInteger{result};
    }

    /// Subtraction with validation
    /// @param rhs Right-hand side operand
    /// @return New RangedInteger with difference (clamped to valid range)
    constexpr RangedInteger operator-(const RangedInteger& rhs) const noexcept {
        const T result = value_ - rhs.value_;
        assert(result >= Min && result <= Max && "Subtraction underflow");
        return RangedInteger{result};
    }

    /// Multiplication with validation
    /// @param rhs Right-hand side operand
    /// @return New RangedInteger with product (clamped to valid range)
    constexpr RangedInteger operator*(const RangedInteger& rhs) const noexcept {
        const T result = value_ * rhs.value_;
        assert(result >= Min && result <= Max && "Multiplication overflow");
        return RangedInteger{result};
    }

    /// Division with validation
    /// @param rhs Right-hand side operand (must not be zero)
    /// @return New RangedInteger with quotient (clamped to valid range)
    constexpr RangedInteger operator/(const RangedInteger& rhs) const noexcept {
        assert(rhs.value_ != 0 && "Division by zero");
        const T result = value_ / rhs.value_;
        assert(result >= Min && result <= Max && "Division overflow");
        return RangedInteger{result};
    }

    /// Modulo with validation
    /// @param rhs Right-hand side operand (must not be zero)
    /// @return New RangedInteger with remainder (clamped to valid range)
    constexpr RangedInteger operator%(const RangedInteger& rhs) const noexcept {
        assert(rhs.value_ != 0 && "Modulo by zero");
        const T result = value_ % rhs.value_;
        assert(result >= Min && result <= Max && "Modulo overflow");
        return RangedInteger{result};
    }

    /// Unary negation with validation
    /// @return New RangedInteger with negated value (clamped to valid range)
    constexpr RangedInteger operator-() const noexcept {
        const T result = -value_;
        assert(result >= Min && result <= Max && "Negation overflow");
        return RangedInteger{result};
    }

    //--------------------------------------------------------------------------
    // Compound Assignment Operators
    //--------------------------------------------------------------------------

    /// Addition assignment with validation
    constexpr RangedInteger& operator+=(const RangedInteger& rhs) noexcept {
        *this = *this + rhs;
        return *this;
    }

    /// Subtraction assignment with validation
    constexpr RangedInteger& operator-=(const RangedInteger& rhs) noexcept {
        *this = *this - rhs;
        return *this;
    }

    /// Multiplication assignment with validation
    constexpr RangedInteger& operator*=(const RangedInteger& rhs) noexcept {
        *this = *this * rhs;
        return *this;
    }

    /// Division assignment with validation
    constexpr RangedInteger& operator/=(const RangedInteger& rhs) noexcept {
        *this = *this / rhs;
        return *this;
    }

    /// Modulo assignment with validation
    constexpr RangedInteger& operator%=(const RangedInteger& rhs) noexcept {
        *this = *this % rhs;
        return *this;
    }

    //--------------------------------------------------------------------------
    // Increment/Decrement Operators
    //--------------------------------------------------------------------------

    /// Pre-increment with validation
    constexpr RangedInteger& operator++() noexcept {
        assert(value_ < Max && "Increment overflow");
        value_ = clamp(value_ + 1);
        return *this;
    }

    /// Post-increment with validation
    constexpr RangedInteger operator++(int) noexcept {
        RangedInteger tmp = *this;
        ++(*this);
        return tmp;
    }

    /// Pre-decrement with validation
    constexpr RangedInteger& operator--() noexcept {
        assert(value_ > Min && "Decrement underflow");
        value_ = clamp(value_ - 1);
        return *this;
    }

    /// Post-decrement with validation
    constexpr RangedInteger operator--(int) noexcept {
        RangedInteger tmp = *this;
        --(*this);
        return tmp;
    }

    //--------------------------------------------------------------------------
    // Comparison Operators (C++20 three-way comparison)
    //--------------------------------------------------------------------------

    /// Three-way comparison operator
    constexpr auto operator<=>(const RangedInteger& rhs) const noexcept = default;

    /// Equality comparison
    constexpr bool operator==(const RangedInteger& rhs) const noexcept = default;

private:
    /// Clamp value to valid range
    /// Used for runtime saturation when ENABLE_RUNTIME_RANGE_CHECKS is defined
    static constexpr T clamp(T value) noexcept {
#ifdef ENABLE_RUNTIME_RANGE_CHECKS
        if (value < Min) {
            return Min;
        }
        if (value > Max) {
            return Max;
        }
#endif
        return value;
    }

    T value_; ///< Internal value storage (guaranteed to be in [Min, Max])
};

} // namespace hm11::types
