//==============================================================================
// Fixed-Size String Template with Character Validation
//==============================================================================
// This file provides the FixedString<N, Validator> template class for Ada-style
// fixed-size character arrays with compile-time character validation, migrated
// from Ada's HM11 package (hm11.ads).
//
// Ada-to-C++ Type Mapping:
// - Ada type MAC_Address is array (1 .. 12) of Hex_Character
//   → C++ using MAC_Address = FixedString<12, HexCharValidator>;
// - Ada type UUID is array (1 .. 4) of Hex_Character
//   → C++ using UUID = FixedString<4, HexCharValidator>;
// - Ada type PIN_Type is array (1 .. 6) of Digit_Character
//   → C++ using PIN_Type = FixedString<6, DigitCharValidator>;
// - Ada type iBeacon_UUID is array (1 .. 32) of Hex_Character
//   → C++ using iBeacon_UUID = FixedString<32, HexCharValidator>;
// - Ada type Version_Type is array (1 .. 4) of Hex_Character (Major/Minor)
//   → C++ using Version_Type = FixedString<4, HexCharValidator>;
// - Ada type Handle_Type is array (1 .. 4) of Hex_Character
//   → C++ using Handle_Type = FixedString<4, HexCharValidator>;
// - Ada type Measured_Power is array (1 .. 2) of Hex_Character
//   → C++ using Measured_Power = FixedString<2, HexCharValidator>;
// - Ada type PIO_Numbers is array (1 .. 3) of Hex_Character
//   → C++ using PIO_Numbers = FixedString<3, HexCharValidator>;
// - Ada type Work_Interval is array (1 .. 2) of Digit_Character
//   → C++ using Work_Interval = FixedString<2, DigitCharValidator>;
// - Ada type Connect_Timeout is array (1 .. 6) of Digit_Character
//   → C++ using Connect_Timeout = FixedString<6, DigitCharValidator>;
// - Ada type Advertising_FLAG is array (1 .. 2) of Hex_Character
//   → C++ using Advertising_FLAG = FixedString<2, HexCharValidator>;
// - Ada type Advertising_Temperature_Type is array (1 .. 2) of Hex_Character
//   → C++ using Advertising_Temperature_Type = FixedString<2, HexCharValidator>;
// - Ada type Humi_Information is array (1 .. 2) of Hex_Character
//   → C++ using Humi_Information = FixedString<2, HexCharValidator>;
// - Ada type Advertisement_Data is array (1 .. 12) of Hex_Character
//   → C++ using Advertisement_Data = FixedString<12, HexCharValidator>;
// - Ada type Characteristic_Type is array (1 .. 4) of Hex_Character
//   → C++ using Characteristic_Type = FixedString<4, HexCharValidator>;
//
// Design Decision #2 (Strong Type System Translation):
// This template class handles Ada's 12 fixed-size string types with character
// validation. Combined with RangedInteger<T, Min, Max, Tag>, these two
// templates reduce ~2,100 lines of repetitive class definitions to ~230 lines.
//
// Character validators (HexCharValidator, DigitCharValidator) provide constexpr
// validation of character constraints, matching Ada's Hex_Character ('0'..'F')
// and Digit_Character ('0'..'9') subtypes.
//
// All operations are constexpr and noexcept for zero-overhead abstraction and
// ISR safety. Validation uses assertions in debug builds and optional runtime
// checks with -DENABLE_RUNTIME_RANGE_CHECKS.
//
// Namespace Organization (Decision #24):
// include/hm11/types/fixed_string.hpp → namespace hm11::types
//==============================================================================

#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <string_view>

namespace hm11::types {

//==============================================================================
// Character Validator Policy Classes
//==============================================================================

/// Character validator for hexadecimal digits (uppercase): '0'-'9', 'A'-'F'
/// Matches Ada's Hex_Character type: type Hex_Character is new Character range '0' .. 'F'
struct HexCharValidator {
    /// Validates if character is a valid uppercase hexadecimal digit
    /// @param c Character to validate
    /// @return true if c is in '0'-'9' or 'A'-'F', false otherwise
    static constexpr bool is_valid(char c) noexcept {
        return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F');
    }
};

/// Character validator for decimal digits: '0'-'9'
/// Matches Ada's Digit_Character type: type Digit_Character is new Character range '0' .. '9'
struct DigitCharValidator {
    /// Validates if character is a valid decimal digit
    /// @param c Character to validate
    /// @return true if c is in '0'-'9', false otherwise
    static constexpr bool is_valid(char c) noexcept {
        return (c >= '0' && c <= '9');
    }
};

//==============================================================================
// FixedString Template Class
//==============================================================================

/// Fixed-size string with compile-time character validation
///
/// This template provides Ada-style fixed-size character arrays with validator
/// policy for enforcing character constraints at compile-time (when initialized
/// from string literals) and runtime (when initialized from const char*).
///
/// @tparam N Size of the string (number of characters)
/// @tparam Validator Validator policy class with static constexpr is_valid(char) method
///
/// Usage Example:
/// @code
///   // Create type aliases matching Ada types
///   using MAC_Address = FixedString<12, HexCharValidator>;
///   using PIN_Type = FixedString<6, DigitCharValidator>;
///
///   // Compile-time validated string literal (must be constexpr)
///   constexpr MAC_Address mac{"B4994C123456"};
///
///   // Runtime validated construction
///   const char* input = get_mac_from_hardware();
///   MAC_Address mac2{input}; // Validates at runtime, asserts on invalid char
///
///   // Access
///   char first_char = mac[0];           // Bounds-checked access
///   std::string_view view = mac.view(); // Zero-copy view
///   const char* cstr = mac.data();      // Direct pointer access
///
///   // Comparison
///   if (mac == mac2) { /* ... */ }
/// @endcode
///
/// Design Notes:
/// - Uses class (not struct) for encapsulation with private data members
/// - All operations are constexpr and noexcept for zero overhead and ISR safety
/// - Validation uses assertions (debug builds) or optional runtime checks
/// - String is immutable after construction (no modification methods)
/// - Stores data as std::array<char, N> for standard layout and compatibility
template<std::size_t N, typename Validator>
class FixedString {
public:
    //--------------------------------------------------------------------------
    // Type Aliases
    //--------------------------------------------------------------------------
    using value_type = char;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = char&;
    using const_reference = const char&;
    using pointer = char*;
    using const_pointer = const char*;
    using iterator = typename std::array<char, N>::iterator;
    using const_iterator = typename std::array<char, N>::const_iterator;

    //--------------------------------------------------------------------------
    // Constructors
    //--------------------------------------------------------------------------

    /// Default constructor - initializes all characters to '0'
    /// This matches Ada's default initialization for fixed-size arrays
    constexpr FixedString() noexcept : data_{} {
        for (size_type i = 0; i < N; ++i) {
            data_[i] = '0';
        }
    }

    /// Construct from string literal with compile-time validation
    /// @tparam M Size of string literal (includes null terminator)
    /// @param str String literal to initialize from
    /// @note Length must match N exactly (excluding null terminator)
    /// @note All characters must pass Validator::is_valid() check
    template<size_type M>
    constexpr explicit FixedString(const char (&str)[M]) noexcept : data_{} {
        // String literal includes null terminator, so M = N + 1
        static_assert(M == N + 1, "String literal length must match FixedString size");

        // Validate and copy characters
        for (size_type i = 0; i < N; ++i) {
            assert(Validator::is_valid(str[i]) && "Invalid character in string literal");
#ifdef ENABLE_RUNTIME_RANGE_CHECKS
            if (!Validator::is_valid(str[i])) {
                // Runtime check enabled: replace invalid char with '0'
                data_[i] = '0';
            } else {
                data_[i] = str[i];
            }
#else
            data_[i] = str[i];
#endif
        }
    }

    /// Construct from const char* with runtime validation
    /// @param str Pointer to null-terminated string
    /// @note Length must match N exactly (excluding null terminator)
    /// @note All characters must pass Validator::is_valid() check
    /// @note Asserts on length mismatch or invalid characters in debug builds
    constexpr explicit FixedString(const char* str) noexcept : data_{} {
        assert(str != nullptr && "String pointer must not be null");

        // Count length
        size_type len = 0;
        while (str[len] != '\0') {
            ++len;
        }
        assert(len == N && "String length must match FixedString size");

        // Validate and copy characters
        for (size_type i = 0; i < N; ++i) {
            assert(Validator::is_valid(str[i]) && "Invalid character in string");
#ifdef ENABLE_RUNTIME_RANGE_CHECKS
            if (!Validator::is_valid(str[i])) {
                // Runtime check enabled: replace invalid char with '0'
                data_[i] = '0';
            } else {
                data_[i] = str[i];
            }
#else
            data_[i] = str[i];
#endif
        }
    }

    /// Construct from std::string_view with runtime validation
    /// @param str String view to initialize from
    /// @note Length must match N exactly
    /// @note All characters must pass Validator::is_valid() check
    constexpr explicit FixedString(std::string_view str) noexcept : data_{} {
        assert(str.size() == N && "String view length must match FixedString size");

        // Validate and copy characters
        for (size_type i = 0; i < N; ++i) {
            assert(Validator::is_valid(str[i]) && "Invalid character in string");
#ifdef ENABLE_RUNTIME_RANGE_CHECKS
            if (!Validator::is_valid(str[i])) {
                // Runtime check enabled: replace invalid char with '0'
                data_[i] = '0';
            } else {
                data_[i] = str[i];
            }
#else
            data_[i] = str[i];
#endif
        }
    }

    //--------------------------------------------------------------------------
    // Element Access
    //--------------------------------------------------------------------------

    /// Bounds-checked element access
    /// @param index Index of character to access
    /// @return Reference to character at index
    constexpr const_reference operator[](size_type index) const noexcept {
        assert(index < N && "Index out of bounds");
        return data_[index];
    }

    /// Get pointer to underlying array
    /// @return Pointer to first character
    constexpr const_pointer data() const noexcept {
        return data_.data();
    }

    /// Get string view of contents (zero-copy)
    /// @return std::string_view over the character array
    constexpr std::string_view view() const noexcept {
        return std::string_view(data_.data(), N);
    }

    //--------------------------------------------------------------------------
    // Capacity
    //--------------------------------------------------------------------------

    /// Get size of string
    /// @return Number of characters (always N)
    static constexpr size_type size() noexcept {
        return N;
    }

    /// Check if string is empty
    /// @return true if N == 0, false otherwise
    static constexpr bool empty() noexcept {
        return N == 0;
    }

    //--------------------------------------------------------------------------
    // Iterators
    //--------------------------------------------------------------------------

    /// Get iterator to beginning
    constexpr const_iterator begin() const noexcept {
        return data_.begin();
    }

    /// Get iterator to end
    constexpr const_iterator end() const noexcept {
        return data_.end();
    }

    /// Get const iterator to beginning
    constexpr const_iterator cbegin() const noexcept {
        return data_.cbegin();
    }

    /// Get const iterator to end
    constexpr const_iterator cend() const noexcept {
        return data_.cend();
    }

    //--------------------------------------------------------------------------
    // Comparison Operators
    //--------------------------------------------------------------------------

    /// Equality comparison
    constexpr bool operator==(const FixedString& other) const noexcept {
        return std::equal(data_.begin(), data_.end(), other.data_.begin());
    }

    /// Inequality comparison
    constexpr bool operator!=(const FixedString& other) const noexcept {
        return !(*this == other);
    }

    /// Less-than comparison (lexicographic)
    constexpr bool operator<(const FixedString& other) const noexcept {
        return std::lexicographical_compare(
            data_.begin(), data_.end(),
            other.data_.begin(), other.data_.end()
        );
    }

    /// Less-than-or-equal comparison (lexicographic)
    constexpr bool operator<=(const FixedString& other) const noexcept {
        return !(other < *this);
    }

    /// Greater-than comparison (lexicographic)
    constexpr bool operator>(const FixedString& other) const noexcept {
        return other < *this;
    }

    /// Greater-than-or-equal comparison (lexicographic)
    constexpr bool operator>=(const FixedString& other) const noexcept {
        return !(*this < other);
    }

private:
    std::array<char, N> data_; ///< Internal character storage
};

} // namespace hm11::types
