#ifndef HM11_TYPES_RANGED_INTEGER_HPP
#define HM11_TYPES_RANGED_INTEGER_HPP

#include <cassert>
#include <limits>
#include <type_traits>

namespace hm11 {

/**
 * @brief Type-safe range-constrained integer with compile-time type
 * distinction.
 *
 * @tparam T Underlying integer type (e.g., int, unsigned int)
 * @tparam Min Minimum allowed value (inclusive)
 * @tparam Max Maximum allowed value (inclusive)
 * @tparam Tag Unique tag type for compile-time type safety
 *
 * This template provides Ada-style range-constrained integer types with
 * compile-time type safety and runtime validation. It replaces numerous Ada
 * range-constrained types (Percent, Layer_Connection_Latency, etc.) with a
 * single template.
 *
 * The Tag parameter ensures different types don't implicitly convert even if
 * they have the same range. For example, Percent (0-100) and Humidity (0-100)
 * are distinct types that cannot be accidentally mixed.
 *
 * Validation is performed at construction time:
 * - Compile-time validation for constant expressions (constexpr constructor)
 * - Runtime validation with assertions in debug builds
 * - Optional saturation with -DENABLE_RUNTIME_RANGE_CHECKS
 *
 * All operations are constexpr and noexcept for zero-overhead abstraction and
 * ISR safety.
 *
 * Example usage:
 * @code
 * // Define type aliases for specific Ada types
 * struct PercentTag {};
 * using Percent = RangedInteger<int, 0, 100, PercentTag>;
 *
 * struct HumidityTag {};
 * using Humidity = RangedInteger<int, 0, 100, HumidityTag>;
 *
 * // Compile-time validation of constants
 * constexpr Percent brightness{75};
 *
 * // Runtime validation
 * Percent runtime_value{get_user_input()};
 *
 * // Type safety - these don't implicitly convert
 * Percent p{50};
 * Humidity h{50};
 * // p = h;  // Compile error! Different types due to different tags
 * @endcode
 *
 * Ada source reference:
 * - Percent: hm11.ads:111 (range 0 .. 100)
 * - Layer_Connection_Latency: hm11.ads:120 (range 0 .. 4)
 * - Discovery_Time: hm11.ads:249 (range 1 .. 9)
 * - Temperature_Type: hm11.ads:256 (range 0 .. 120)
 * - Humidity_Type: hm11.ads:257 (range 0 .. 100)
 * - PIO_Number: hm11.ads:232 (range 1 .. 3)
 * - MAC_White_List_Index: hm11.ads:109 (range 1 .. 3)
 * - And 4 more range-constrained integer types
 */
template <typename T, T Min, T Max, typename Tag> class RangedInteger {
  static_assert(std::is_integral_v<T>, "T must be an integral type");
  static_assert(Min <= Max, "Min must be less than or equal to Max");

public:
  /**
   * @brief Default constructor - creates instance with minimum value.
   *
   * This ensures the value is always initialized to a valid value.
   */
  constexpr RangedInteger() noexcept : value_(Min) {}

  /**
   * @brief Construct from value with validation.
   *
   * @param value Value to store
   *
   * Validates that the value is within [Min, Max] range.
   * - In constexpr context: compile-time validation
   * - In debug builds: runtime assertion
   * - With -DENABLE_RUNTIME_RANGE_CHECKS: saturates to range
   */
  constexpr explicit RangedInteger(T value) noexcept : value_(value) {
#ifdef ENABLE_RUNTIME_RANGE_CHECKS
    // Saturation for safety-critical builds
    if (value < Min) {
      value_ = Min;
    } else if (value > Max) {
      value_ = Max;
    }
#else
    // Assertion for debug builds
    assert(value >= Min && value <= Max && "Value out of range");
#endif
  }

  /**
   * @brief Get the underlying value.
   *
   * @return The stored value
   *
   * Use this for explicit conversion to underlying type.
   */
  [[nodiscard]] constexpr auto value() const noexcept -> T { return value_; }

  /**
   * @brief Get minimum allowed value.
   *
   * @return Min (the template parameter)
   */
  [[nodiscard]] static constexpr auto min() noexcept -> T { return Min; }

  /**
   * @brief Get maximum allowed value.
   *
   * @return Max (the template parameter)
   */
  [[nodiscard]] static constexpr auto max() noexcept -> T { return Max; }

  // Comparison operators

  /**
   * @brief Equality comparison.
   *
   * @param other RangedInteger to compare with
   * @return true if values are equal
   * @return false otherwise
   */
  constexpr auto operator==(const RangedInteger &other) const noexcept
      -> bool {
    return value_ == other.value_;
  }

  /**
   * @brief Inequality comparison.
   *
   * @param other RangedInteger to compare with
   * @return true if values are not equal
   * @return false otherwise
   */
  constexpr auto operator!=(const RangedInteger &other) const noexcept
      -> bool {
    return value_ != other.value_;
  }

  /**
   * @brief Less-than comparison.
   *
   * @param other RangedInteger to compare with
   * @return true if this value is less than other
   * @return false otherwise
   */
  constexpr auto operator<(const RangedInteger &other) const noexcept -> bool {
    return value_ < other.value_;
  }

  /**
   * @brief Less-than-or-equal comparison.
   *
   * @param other RangedInteger to compare with
   * @return true if this value is less than or equal to other
   * @return false otherwise
   */
  constexpr auto operator<=(const RangedInteger &other) const noexcept
      -> bool {
    return value_ <= other.value_;
  }

  /**
   * @brief Greater-than comparison.
   *
   * @param other RangedInteger to compare with
   * @return true if this value is greater than other
   * @return false otherwise
   */
  constexpr auto operator>(const RangedInteger &other) const noexcept -> bool {
    return value_ > other.value_;
  }

  /**
   * @brief Greater-than-or-equal comparison.
   *
   * @param other RangedInteger to compare with
   * @return true if this value is greater than or equal to other
   * @return false otherwise
   */
  constexpr auto operator>=(const RangedInteger &other) const noexcept
      -> bool {
    return value_ >= other.value_;
  }

  // Arithmetic operators with result validation

  /**
   * @brief Addition operator.
   *
   * @param other RangedInteger to add
   * @return New RangedInteger with validated sum
   *
   * The result is validated to be within [Min, Max] range.
   */
  constexpr auto operator+(const RangedInteger &other) const noexcept
      -> RangedInteger {
    return RangedInteger(value_ + other.value_);
  }

  /**
   * @brief Subtraction operator.
   *
   * @param other RangedInteger to subtract
   * @return New RangedInteger with validated difference
   *
   * The result is validated to be within [Min, Max] range.
   */
  constexpr auto operator-(const RangedInteger &other) const noexcept
      -> RangedInteger {
    return RangedInteger(value_ - other.value_);
  }

  /**
   * @brief Multiplication operator.
   *
   * @param other RangedInteger to multiply with
   * @return New RangedInteger with validated product
   *
   * The result is validated to be within [Min, Max] range.
   */
  constexpr auto operator*(const RangedInteger &other) const noexcept
      -> RangedInteger {
    return RangedInteger(value_ * other.value_);
  }

  /**
   * @brief Division operator.
   *
   * @param other RangedInteger to divide by
   * @return New RangedInteger with validated quotient
   *
   * The result is validated to be within [Min, Max] range.
   * Division by zero will trigger assertion in debug builds.
   */
  constexpr auto operator/(const RangedInteger &other) const noexcept
      -> RangedInteger {
    assert(other.value_ != 0 && "Division by zero");
    return RangedInteger(value_ / other.value_);
  }

private:
  /**
   * @brief Internal storage for the value.
   *
   * Always contains a value within [Min, Max] range.
   */
  T value_;
};

} // namespace hm11

#endif // HM11_TYPES_RANGED_INTEGER_HPP
