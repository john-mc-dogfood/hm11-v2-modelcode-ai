/// @file fixed_string.hpp
/// @brief Fixed-size character array template with character validation
///
/// This file implements FixedString<N, Validator> template class and character
/// validators (HexCharValidator, DigitCharValidator) for Ada-style fixed-size
/// character arrays with compile-time and runtime validation.
///
/// Ada Reference: hm11.ads lines 78-79, 91-268
/// - Hex_Character: character range '0'..'F'
/// - Digit_Character: character range '0'..'9'
/// - Fixed-size arrays: MAC_Address (12 hex), UUID (4 hex), PIN_Type (6 digits)
///
/// This is part of Design Decision #2 (Strong Type System Translation).

#ifndef HM11_TYPES_FIXED_STRING_HPP
#define HM11_TYPES_FIXED_STRING_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <string_view>

namespace hm11 {

/// @brief Validator for hexadecimal characters (0-9, A-F uppercase)
///
/// Validates characters in the range '0'-'9' and 'A'-'F'.
/// Used for types like MAC_Address, UUID, Handle_Type, etc.
///
/// Ada Reference: Hex_Character is new Character range '0' .. 'F'
struct HexCharValidator {
  /// @brief Validates if a character is a valid hex character
  /// @param c Character to validate
  /// @return true if c is in '0'-'9' or 'A'-'F', false otherwise
  static constexpr bool is_valid(char c) noexcept {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'F');
  }
};

/// @brief Validator for decimal digit characters (0-9)
///
/// Validates characters in the range '0'-'9'.
/// Used for types like PIN_Type, Work_Interval, Connect_Timeout, etc.
///
/// Ada Reference: Digit_Character is new Character range '0' .. '9'
struct DigitCharValidator {
  /// @brief Validates if a character is a valid decimal digit
  /// @param c Character to validate
  /// @return true if c is in '0'-'9', false otherwise
  static constexpr bool is_valid(char c) noexcept {
    return c >= '0' && c <= '9';
  }
};

/// @brief Fixed-size character array with character validation
///
/// Template class providing Ada-style fixed-size character arrays with
/// compile-time and runtime validation. Each character must satisfy the
/// Validator::is_valid() constraint.
///
/// @tparam N Size of the character array (must be > 0)
/// @tparam Validator Validation policy (HexCharValidator or DigitCharValidator)
///
/// Usage examples:
/// @code
///   // MAC address (12 hex characters)
///   using MAC_Address = FixedString<12, HexCharValidator>;
///   constexpr MAC_Address mac("B499C4AABBCC");  // compile-time validated
///
///   // PIN (6 decimal digits)
///   using PIN_Type = FixedString<6, DigitCharValidator>;
///   PIN_Type pin("123456");  // runtime validated
/// @endcode
///
/// Ada Reference: Maps to Ada's fixed-size character arrays:
/// - MAC_Address: array (1..12) of Hex_Character
/// - UUID: array (1..4) of Hex_Character
/// - PIN_Type: array (1..6) of Digit_Character
/// - iBeacon_UUID: array (1..32) of Hex_Character
/// - And 8 other fixed-size string types
///
/// All operations are constexpr and noexcept for zero-overhead abstraction
/// and ISR safety. Validation uses assertions in debug builds; invalid
/// characters trigger assertion failures.
template <std::size_t N, typename Validator>
class FixedString {
  static_assert(N > 0, "FixedString size must be greater than zero");

public:
  /// @brief Type of the underlying array
  using array_type = std::array<char, N>;

  /// @brief Iterator types
  using iterator = typename array_type::iterator;
  using const_iterator = typename array_type::const_iterator;

  /// @brief Default constructor - initializes all characters to '0'
  ///
  /// Note: '0' is valid for both HexCharValidator and DigitCharValidator,
  /// ensuring the default-constructed object is always valid.
  constexpr FixedString() noexcept : data_() { data_.fill('0'); }

  /// @brief Constructor from string literal (compile-time validation)
  ///
  /// Constructs from a string literal with compile-time validation.
  /// Length must match N, and all characters must pass validation.
  ///
  /// @tparam M Size of the string literal (including null terminator)
  /// @param str String literal to initialize from
  ///
  /// @pre M-1 must equal N (string length must match array size)
  /// @pre All characters must satisfy Validator::is_valid()
  ///
  /// Usage:
  /// @code
  ///   constexpr FixedString<12, HexCharValidator> mac("B499C4AABBCC");
  /// @endcode
  template <std::size_t M>
  constexpr FixedString(const char (&str)[M]) noexcept : data_() {
    // Check length matches (M includes null terminator, so M-1 == N)
    static_assert(M - 1 == N, "String literal length must match FixedString size");

    // Copy and validate each character
    for (std::size_t i = 0; i < N; ++i) {
      // Validation must succeed at compile time
      assert(Validator::is_valid(str[i]) &&
             "Invalid character for FixedString validator");
      data_[i] = str[i];
    }
  }

  /// @brief Constructor from const char* (runtime validation)
  ///
  /// Constructs from a null-terminated C string with runtime validation.
  /// Length must match N, and all characters must pass validation.
  ///
  /// @param str Null-terminated C string to initialize from
  ///
  /// @pre str must not be nullptr
  /// @pre strlen(str) must equal N
  /// @pre All characters must satisfy Validator::is_valid()
  ///
  /// Assertions will fire in debug builds if preconditions are violated.
  constexpr explicit FixedString(const char* str) noexcept : data_() {
    assert(str != nullptr && "String pointer must not be null");

    // Copy and validate characters
    for (std::size_t i = 0; i < N; ++i) {
      assert(str[i] != '\0' && "String length must match FixedString size");
      assert(Validator::is_valid(str[i]) &&
             "Invalid character for FixedString validator");
      data_[i] = str[i];
    }

    // Ensure string is exactly N characters (not longer)
    assert(str[N] == '\0' && "String must be exactly N characters long");
  }

  /// @brief Indexed access with bounds checking
  ///
  /// @param index Index of character to access (0-based)
  /// @return Reference to character at index
  ///
  /// @pre index must be < N
  constexpr char& operator[](std::size_t index) noexcept {
    assert(index < N && "Index out of bounds");
    return data_[index];
  }

  /// @brief Indexed access with bounds checking (const)
  ///
  /// @param index Index of character to access (0-based)
  /// @return Const reference to character at index
  ///
  /// @pre index must be < N
  constexpr const char& operator[](std::size_t index) const noexcept {
    assert(index < N && "Index out of bounds");
    return data_[index];
  }

  /// @brief Returns the size of the string
  /// @return N (the fixed size)
  constexpr std::size_t size() const noexcept { return N; }

  /// @brief Returns pointer to the underlying array
  /// @return Pointer to the first character
  constexpr char* data() noexcept { return data_.data(); }

  /// @brief Returns pointer to the underlying array (const)
  /// @return Const pointer to the first character
  constexpr const char* data() const noexcept { return data_.data(); }

  /// @brief Returns iterator to the beginning
  constexpr iterator begin() noexcept { return data_.begin(); }

  /// @brief Returns iterator to the beginning (const)
  constexpr const_iterator begin() const noexcept { return data_.begin(); }

  /// @brief Returns const iterator to the beginning
  constexpr const_iterator cbegin() const noexcept { return data_.cbegin(); }

  /// @brief Returns iterator to the end
  constexpr iterator end() noexcept { return data_.end(); }

  /// @brief Returns iterator to the end (const)
  constexpr const_iterator end() const noexcept { return data_.end(); }

  /// @brief Returns const iterator to the end
  constexpr const_iterator cend() const noexcept { return data_.cend(); }

  /// @brief Converts to std::string_view for zero-copy string operations
  /// @return std::string_view over the character array
  constexpr operator std::string_view() const noexcept {
    return std::string_view(data_.data(), N);
  }

  /// @brief Equality comparison
  /// @param other FixedString to compare with
  /// @return true if all characters match, false otherwise
  constexpr bool operator==(const FixedString& other) const noexcept {
    return data_ == other.data_;
  }

  /// @brief Inequality comparison
  /// @param other FixedString to compare with
  /// @return true if any character differs, false otherwise
  constexpr bool operator!=(const FixedString& other) const noexcept {
    return data_ != other.data_;
  }

  /// @brief Less-than comparison (lexicographic)
  /// @param other FixedString to compare with
  /// @return true if this < other lexicographically
  constexpr bool operator<(const FixedString& other) const noexcept {
    return data_ < other.data_;
  }

  /// @brief Less-or-equal comparison (lexicographic)
  /// @param other FixedString to compare with
  /// @return true if this <= other lexicographically
  constexpr bool operator<=(const FixedString& other) const noexcept {
    return data_ <= other.data_;
  }

  /// @brief Greater-than comparison (lexicographic)
  /// @param other FixedString to compare with
  /// @return true if this > other lexicographically
  constexpr bool operator>(const FixedString& other) const noexcept {
    return data_ > other.data_;
  }

  /// @brief Greater-or-equal comparison (lexicographic)
  /// @param other FixedString to compare with
  /// @return true if this >= other lexicographically
  constexpr bool operator>=(const FixedString& other) const noexcept {
    return data_ >= other.data_;
  }

private:
  array_type data_; ///< Underlying character array
};

} // namespace hm11

#endif // HM11_TYPES_FIXED_STRING_HPP
