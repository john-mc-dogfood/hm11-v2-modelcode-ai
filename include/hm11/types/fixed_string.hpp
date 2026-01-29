#ifndef HM11_TYPES_FIXED_STRING_HPP
#define HM11_TYPES_FIXED_STRING_HPP

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstring>
#include <string_view>

namespace hm11 {

/**
 * @brief Character validator for hexadecimal characters.
 *
 * Validates that a character is a valid uppercase hexadecimal digit ('0'-'9',
 * 'A'-'F'). This matches Ada's Hex_Character type constraint.
 *
 * Used by FixedString to enforce character constraints at compile time and
 * runtime.
 */
struct HexCharValidator {
  /**
   * @brief Validates if a character is a valid hex digit.
   *
   * @param chr Character to validate
   * @return true if chr is in '0'..'9' or 'A'..'F'
   * @return false otherwise
   */
  static constexpr auto is_valid(char chr) noexcept -> bool {
    return (chr >= '0' && chr <= '9') || (chr >= 'A' && chr <= 'F');
  }
};

/**
 * @brief Character validator for decimal digit characters.
 *
 * Validates that a character is a valid decimal digit ('0'-'9').
 * This matches Ada's Digit_Character type constraint.
 *
 * Used by FixedString to enforce character constraints at compile time and
 * runtime.
 */
struct DigitCharValidator {
  /**
   * @brief Validates if a character is a valid decimal digit.
   *
   * @param chr Character to validate
   * @return true if chr is in '0'..'9'
   * @return false otherwise
   */
  static constexpr auto is_valid(char chr) noexcept -> bool {
    return chr >= '0' && chr <= '9';
  }
};

/**
 * @brief Fixed-size string with character-level validation.
 *
 * @tparam N String length (number of characters)
 * @tparam Validator Character validation policy (must have static constexpr
 * is_valid(char) method)
 *
 * This template provides Ada-style fixed-size character arrays with
 * character-level validation. It replaces numerous Ada fixed-size string types
 * (MAC_Address, UUID, PIN_Type, etc.) with a single template.
 *
 * Validation is performed at construction time:
 * - Compile-time validation for string literals (constexpr constructor)
 * - Runtime validation for dynamic strings (const char* constructor)
 *
 * All operations are constexpr and noexcept for zero-overhead abstraction and
 * ISR safety.
 *
 * Example usage:
 * @code
 * // Define type aliases for specific Ada types
 * using MAC_Address = FixedString<12, HexCharValidator>;  // 12 hex chars
 * using PIN_Type = FixedString<6, DigitCharValidator>;    // 6 decimal digits
 *
 * // Compile-time validation of string literals
 * constexpr MAC_Address mac{"B4994C112233"};
 *
 * // Runtime validation
 * MAC_Address runtime_mac("AABBCCDDEEFF");
 * @endcode
 *
 * Ada source reference:
 * - Hex_Character: hm11.ads:78 (Character range '0' .. 'F')
 * - Digit_Character: hm11.ads:79 (Character range '0' .. '9')
 * - MAC_Address: hm11.ads:101 (array (1 .. 12) of Hex_Character)
 * - UUID: hm11.ads:104 (array (1 .. 4) of Hex_Character)
 * - PIN_Type: hm11.ads:241 (array (1 .. 6) of Digit_Character)
 * - iBeacon_UUID: hm11.ads:217 (array (1 .. 32) of Hex_Character)
 * - Handle_Type: hm11.ads:189 (array (1 .. 4) of Hex_Character)
 * - And 7 more fixed-size string types
 */
template <std::size_t N, typename Validator> class FixedString {
public:
  /**
   * @brief Default constructor - creates a string filled with zeros.
   *
   * This is useful for default initialization and ensures the string always
   * contains valid characters (assuming '0' is valid for the validator).
   */
  constexpr FixedString() noexcept : data_{} {
    // Fill with '0' characters
    for (std::size_t i = 0; i < N; ++i) {
      data_[i] = '0';
    }
  }

  /**
   * @brief Construct from string literal with compile-time validation.
   *
   * @tparam M Length of the string literal (including null terminator)
   * @param str String literal to copy
   *
   * This constructor enables compile-time validation of string literals.
   * It will fail at compile time if:
   * - The length doesn't match N
   * - Any character fails validation
   *
   * Example:
   * @code
   * constexpr FixedString<6, DigitCharValidator> pin{"123456"};
   * @endcode
   */
  template <std::size_t M>
  // NOLINTNEXTLINE(modernize-avoid-c-arrays,cppcoreguidelines-avoid-c-arrays)
  constexpr FixedString(const char (&str)[M]) noexcept : data_{} {
    // M includes null terminator, so string length is M-1
    static_assert(M - 1 == N, "String literal length must match N");

    for (std::size_t i = 0; i < N; ++i) {
      // Validate each character
      if (!Validator::is_valid(str[i])) {
        // In constexpr context, this will fail at compile time
        // In runtime context, this triggers assertion
        assert(false && "Invalid character in FixedString");
      }
      data_[i] = str[i];
    }
  }

  /**
   * @brief Construct from const char* with runtime validation.
   *
   * @param str Null-terminated string to copy
   *
   * This constructor validates the string at runtime. If validation fails,
   * it triggers an assertion in debug builds and may produce invalid results
   * in release builds (depending on -DENABLE_RUNTIME_RANGE_CHECKS).
   *
   * Example:
   * @code
   * std::string mac_str = get_mac_address();
   * FixedString<12, HexCharValidator> mac(mac_str.c_str());
   * @endcode
   */
  constexpr explicit FixedString(const char *str) noexcept : data_{} {
    assert(str != nullptr && "String pointer must not be null");

    const std::size_t INPUT_LENGTH = string_length(str);
    assert(INPUT_LENGTH == N && "String length must match N");

    for (std::size_t i = 0; i < N; ++i) {
      assert(Validator::is_valid(str[i]) && "Invalid character in string");
      data_[i] = str[i];
    }
  }

  /**
   * @brief Construct from std::array with validation.
   *
   * @param arr Array of characters to copy
   *
   * This constructor validates the array at construction time.
   */
  constexpr explicit FixedString(const std::array<char, N> &arr) noexcept
      : data_{} {
    for (std::size_t i = 0; i < N; ++i) {
      assert(Validator::is_valid(arr[i]) && "Invalid character in array");
      data_[i] = arr[i];
    }
  }

  /**
   * @brief Access character at index with bounds checking.
   *
   * @param index Index of character to access (0-based)
   * @return const reference to character at index
   *
   * Triggers assertion if index >= N in debug builds.
   */
  constexpr auto operator[](std::size_t index) const noexcept -> const char & {
    assert(index < N && "Index out of bounds");
    return data_[index];
  }

  /**
   * @brief Get number of characters in the string.
   *
   * @return N (the template parameter)
   */
  [[nodiscard]] constexpr auto size() const noexcept -> std::size_t {
    return N;
  }

  /**
   * @brief Get pointer to underlying character array.
   *
   * @return Pointer to first character
   *
   * Note: The returned pointer points to exactly N characters.
   * There is no null terminator.
   */
  [[nodiscard]] constexpr auto data() const noexcept -> const char * {
    return data_.data();
  }

  /**
   * @brief Get iterator to beginning.
   *
   * @return Iterator to first character
   */
  constexpr auto begin() const noexcept { return data_.begin(); }

  /**
   * @brief Get iterator to end.
   *
   * @return Iterator to one past the last character
   */
  constexpr auto end() const noexcept { return data_.end(); }

  /**
   * @brief Convert to std::string_view for zero-copy string operations.
   *
   * @return std::string_view pointing to the internal character array
   *
   * This enables efficient string operations without copying:
   * @code
   * FixedString<12, HexCharValidator> mac{"B4994C112233"};
   * std::string_view view = mac.to_string_view();
   * if (view.starts_with("B4")) { ... }
   * @endcode
   */
  [[nodiscard]] constexpr auto to_string_view() const noexcept
      -> std::string_view {
    return std::string_view(data_.data(), N);
  }

  /**
   * @brief Equality comparison.
   *
   * @param other FixedString to compare with
   * @return true if all characters are equal
   * @return false otherwise
   */
  constexpr auto operator==(const FixedString &other) const noexcept -> bool {
    return data_ == other.data_;
  }

  /**
   * @brief Inequality comparison.
   *
   * @param other FixedString to compare with
   * @return true if any character differs
   * @return false otherwise
   */
  constexpr auto operator!=(const FixedString &other) const noexcept -> bool {
    return data_ != other.data_;
  }

  /**
   * @brief Less-than comparison (lexicographic).
   *
   * @param other FixedString to compare with
   * @return true if this string is lexicographically less than other
   * @return false otherwise
   */
  constexpr auto operator<(const FixedString &other) const noexcept -> bool {
    return data_ < other.data_;
  }

  /**
   * @brief Less-than-or-equal comparison (lexicographic).
   *
   * @param other FixedString to compare with
   * @return true if this string is lexicographically less than or equal to
   * other
   * @return false otherwise
   */
  constexpr auto operator<=(const FixedString &other) const noexcept -> bool {
    return data_ <= other.data_;
  }

  /**
   * @brief Greater-than comparison (lexicographic).
   *
   * @param other FixedString to compare with
   * @return true if this string is lexicographically greater than other
   * @return false otherwise
   */
  constexpr auto operator>(const FixedString &other) const noexcept -> bool {
    return data_ > other.data_;
  }

  /**
   * @brief Greater-than-or-equal comparison (lexicographic).
   *
   * @param other FixedString to compare with
   * @return true if this string is lexicographically greater than or equal to
   * other
   * @return false otherwise
   */
  constexpr auto operator>=(const FixedString &other) const noexcept -> bool {
    return data_ >= other.data_;
  }

private:
  /**
   * @brief Internal storage for characters.
   *
   * Uses std::array for type safety and STL compatibility.
   */
  std::array<char, N> data_;

  /**
   * @brief Compute string length at compile time or runtime.
   *
   * @param str Null-terminated string
   * @return Length of string (excluding null terminator)
   *
   * This is a constexpr implementation of strlen for use in constexpr
   * contexts.
   */
  static constexpr auto string_length(const char *str) noexcept
      -> std::size_t {
    std::size_t len = 0;
    while (str[len] != '\0') {
      ++len;
    }
    return len;
  }
};

} // namespace hm11

#endif // HM11_TYPES_FIXED_STRING_HPP
