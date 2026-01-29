/**
 * @file test_ranged_integer.cpp
 * @brief Comprehensive unit tests for RangedInteger template.
 *
 * Tests cover:
 * - Construction (default, explicit value, constexpr)
 * - Comparison operators
 * - Arithmetic operators with result validation
 * - Type safety (different tags don't convert)
 * - constexpr behavior
 * - noexcept guarantees
 */

#include "hm11/types/ranged_integer.hpp"
#include <gtest/gtest.h>
#include <type_traits>

using namespace hm11;

// Define test tag types
struct PercentTag {};
struct HumidityTag {};
struct TemperatureTag {};
struct LatencyTag {};

// Define test type aliases
using Percent = RangedInteger<int, 0, 100, PercentTag>;
using Humidity = RangedInteger<int, 0, 100, HumidityTag>;
using Temperature = RangedInteger<int, 0, 120, TemperatureTag>;
using Latency = RangedInteger<int, 0, 4, LatencyTag>;

// =============================================================================
// Construction Tests
// =============================================================================

TEST(RangedInteger, DefaultConstructorInitializesToMin) {
  Percent percent;
  EXPECT_EQ(percent.value(), 0);

  Latency latency;
  EXPECT_EQ(latency.value(), 0);
}

TEST(RangedInteger, ExplicitConstructorAcceptsValidValue) {
  Percent percent{50};
  EXPECT_EQ(percent.value(), 50);

  Temperature temp{25};
  EXPECT_EQ(temp.value(), 25);
}

TEST(RangedInteger, ConstructorAcceptsMinValue) {
  Percent percent{0};
  EXPECT_EQ(percent.value(), 0);
}

TEST(RangedInteger, ConstructorAcceptsMaxValue) {
  Percent percent{100};
  EXPECT_EQ(percent.value(), 100);

  Temperature temp{120};
  EXPECT_EQ(temp.value(), 120);
}

TEST(RangedInteger, ConstexprConstruction) {
  constexpr Percent PERCENT{75};
  static_assert(PERCENT.value() == 75, "Value should be 75");
  EXPECT_EQ(PERCENT.value(), 75);
}

TEST(RangedInteger, MinMaxStaticMethods) {
  EXPECT_EQ(Percent::min(), 0);
  EXPECT_EQ(Percent::max(), 100);

  EXPECT_EQ(Temperature::min(), 0);
  EXPECT_EQ(Temperature::max(), 120);

  EXPECT_EQ(Latency::min(), 0);
  EXPECT_EQ(Latency::max(), 4);
}

TEST(RangedInteger, ConstexprMinMax) {
  constexpr int PERCENT_MIN = Percent::min();
  constexpr int PERCENT_MAX = Percent::max();

  static_assert(PERCENT_MIN == 0, "Min should be 0");
  static_assert(PERCENT_MAX == 100, "Max should be 100");

  EXPECT_EQ(PERCENT_MIN, 0);
  EXPECT_EQ(PERCENT_MAX, 100);
}

// =============================================================================
// Comparison Operator Tests
// =============================================================================

TEST(RangedInteger, EqualityOperator) {
  Percent p1{50};
  Percent p2{50};
  Percent p3{75};

  EXPECT_TRUE(p1 == p2);
  EXPECT_FALSE(p1 == p3);
}

TEST(RangedInteger, InequalityOperator) {
  Percent p1{50};
  Percent p2{75};

  EXPECT_TRUE(p1 != p2);
  EXPECT_FALSE(p1 != p1);
}

TEST(RangedInteger, LessThanOperator) {
  Percent p1{25};
  Percent p2{75};

  EXPECT_TRUE(p1 < p2);
  EXPECT_FALSE(p2 < p1);
  EXPECT_FALSE(p1 < p1);
}

TEST(RangedInteger, LessThanOrEqualOperator) {
  Percent p1{25};
  Percent p2{75};
  Percent p3{25};

  EXPECT_TRUE(p1 <= p2);
  EXPECT_TRUE(p1 <= p3);
  EXPECT_FALSE(p2 <= p1);
}

TEST(RangedInteger, GreaterThanOperator) {
  Percent p1{25};
  Percent p2{75};

  EXPECT_TRUE(p2 > p1);
  EXPECT_FALSE(p1 > p2);
  EXPECT_FALSE(p1 > p1);
}

TEST(RangedInteger, GreaterThanOrEqualOperator) {
  Percent p1{25};
  Percent p2{75};
  Percent p3{25};

  EXPECT_TRUE(p2 >= p1);
  EXPECT_TRUE(p1 >= p3);
  EXPECT_FALSE(p1 >= p2);
}

TEST(RangedInteger, ConstexprComparisons) {
  constexpr Percent P1{25};
  constexpr Percent P2{75};

  static_assert(P1 < P2, "P1 should be less than P2");
  static_assert(P1 != P2, "P1 should not equal P2");
  static_assert(P1 <= P2, "P1 should be less than or equal to P2");

  EXPECT_TRUE(P1 < P2);
}

// =============================================================================
// Arithmetic Operator Tests
// =============================================================================

TEST(RangedInteger, AdditionOperator) {
  Percent p1{25};
  Percent p2{25};
  Percent result = p1 + p2;

  EXPECT_EQ(result.value(), 50);
}

TEST(RangedInteger, SubtractionOperator) {
  Percent p1{75};
  Percent p2{25};
  Percent result = p1 - p2;

  EXPECT_EQ(result.value(), 50);
}

TEST(RangedInteger, MultiplicationOperator) {
  Latency l1{2};
  Latency l2{2};
  Latency result = l1 * l2;

  EXPECT_EQ(result.value(), 4);
}

TEST(RangedInteger, DivisionOperator) {
  Percent p1{100};
  Percent p2{2};
  Percent result = p1 / p2;

  EXPECT_EQ(result.value(), 50);
}

TEST(RangedInteger, ConstexprArithmetic) {
  constexpr Percent P1{25};
  constexpr Percent P2{25};
  constexpr Percent RESULT = P1 + P2;

  static_assert(RESULT.value() == 50, "Result should be 50");
  EXPECT_EQ(RESULT.value(), 50);
}

TEST(RangedInteger, ChainedArithmetic) {
  Percent p1{10};
  Percent p2{20};
  Percent p3{30};
  Percent result = p1 + p2 + p3;

  EXPECT_EQ(result.value(), 60);
}

TEST(RangedInteger, MixedArithmetic) {
  Percent p1{50};
  Percent p2{10};
  Percent result = (p1 + p2) - Percent{20};

  EXPECT_EQ(result.value(), 40);
}

// =============================================================================
// Type Safety Tests
// =============================================================================

TEST(RangedInteger, DifferentTagsAreDifferentTypes) {
  // These should not compile if uncommented:
  // Percent p{50};
  // Humidity h = p;  // Error: different types

  // Verify at compile time
  constexpr bool SAME_TYPE =
      std::is_same_v<Percent, Humidity>;
  EXPECT_FALSE(SAME_TYPE);
}

TEST(RangedInteger, ExplicitConversionRequired) {
  Percent percent{50};
  Humidity humidity{50};

  // Can compare values explicitly
  EXPECT_EQ(percent.value(), humidity.value());

  // But the types themselves are different
  EXPECT_FALSE((std::is_same_v<decltype(percent), decltype(humidity)>));
}

TEST(RangedInteger, SameRangeDifferentTagsAreDistinct) {
  // Percent and Humidity both have range [0, 100]
  // but they should not be interchangeable
  static_assert(!std::is_convertible_v<Percent, Humidity>,
                "Percent should not convert to Humidity");
  static_assert(!std::is_convertible_v<Humidity, Percent>,
                "Humidity should not convert to Percent");

  EXPECT_TRUE(true); // Test passes if static_asserts pass
}

// =============================================================================
// constexpr Behavior Tests
// =============================================================================

TEST(RangedInteger, ConstexprDefaultConstruction) {
  constexpr Percent P;
  static_assert(P.value() == 0, "Default value should be 0");
  EXPECT_EQ(P.value(), 0);
}

TEST(RangedInteger, ConstexprValueConstruction) {
  constexpr Percent P{75};
  static_assert(P.value() == 75, "Value should be 75");
  EXPECT_EQ(P.value(), 75);
}

TEST(RangedInteger, ConstexprMinMaxAccessors) {
  constexpr int MIN = Percent::min();
  constexpr int MAX = Percent::max();

  static_assert(MIN == 0, "Min should be 0");
  static_assert(MAX == 100, "Max should be 100");

  EXPECT_EQ(MIN, 0);
  EXPECT_EQ(MAX, 100);
}

TEST(RangedInteger, ConstexprArithmeticOperations) {
  constexpr Percent P1{30};
  constexpr Percent P2{20};

  constexpr Percent SUM = P1 + P2;
  constexpr Percent DIFF = P1 - P2;

  static_assert(SUM.value() == 50, "Sum should be 50");
  static_assert(DIFF.value() == 10, "Diff should be 10");

  EXPECT_EQ(SUM.value(), 50);
  EXPECT_EQ(DIFF.value(), 10);
}

TEST(RangedInteger, ConstexprComparison) {
  constexpr Percent P1{30};
  constexpr Percent P2{70};

  static_assert(P1 < P2, "P1 should be less than P2");
  static_assert(P1 != P2, "P1 should not equal P2");
  static_assert(P2 > P1, "P2 should be greater than P1");

  EXPECT_TRUE(P1 < P2);
}

// =============================================================================
// noexcept Tests
// =============================================================================

TEST(RangedInteger, DefaultConstructorIsNoexcept) {
  constexpr bool IS_NOTHROW = std::is_nothrow_default_constructible_v<Percent>;
  EXPECT_TRUE(IS_NOTHROW);
}

TEST(RangedInteger, ExplicitConstructorIsNoexcept) {
  constexpr bool IS_NOEXCEPT = std::is_nothrow_constructible_v<Percent, int>;
  EXPECT_TRUE(IS_NOEXCEPT);
}

TEST(RangedInteger, ComparisonOperatorsAreNoexcept) {
  Percent p1{50};
  Percent p2{75};

  EXPECT_TRUE(noexcept(p1 == p2));
  EXPECT_TRUE(noexcept(p1 != p2));
  EXPECT_TRUE(noexcept(p1 < p2));
  EXPECT_TRUE(noexcept(p1 <= p2));
  EXPECT_TRUE(noexcept(p1 > p2));
  EXPECT_TRUE(noexcept(p1 >= p2));
}

TEST(RangedInteger, ArithmeticOperatorsAreNoexcept) {
  Percent p1{50};
  Percent p2{25};

  EXPECT_TRUE(noexcept(p1 + p2));
  EXPECT_TRUE(noexcept(p1 - p2));
  EXPECT_TRUE(noexcept(p1 * p2));
  EXPECT_TRUE(noexcept(p1 / p2));
}

TEST(RangedInteger, ValueAccessIsNoexcept) {
  Percent p{50};
  EXPECT_TRUE(noexcept(p.value()));
  EXPECT_TRUE(noexcept(Percent::min()));
  EXPECT_TRUE(noexcept(Percent::max()));
}

// =============================================================================
// Ada Type Mapping Tests (Practical Examples)
// =============================================================================

TEST(RangedInteger, PercentType) {
  // Ada: subtype Percent is range 0 .. 100;
  using PercentType = RangedInteger<int, 0, 100, PercentTag>;

  constexpr PercentType FIFTY_PERCENT{50};
  EXPECT_EQ(FIFTY_PERCENT.value(), 50);
  EXPECT_EQ(PercentType::min(), 0);
  EXPECT_EQ(PercentType::max(), 100);
}

TEST(RangedInteger, LayerConnectionLatencyType) {
  // Ada: type Layer_Connection_Latency is range 0 .. 4;
  struct LayerConnectionLatencyTag {};
  using LayerConnectionLatency =
      RangedInteger<int, 0, 4, LayerConnectionLatencyTag>;

  constexpr LayerConnectionLatency LATENCY{2};
  EXPECT_EQ(LATENCY.value(), 2);
  EXPECT_EQ(LayerConnectionLatency::min(), 0);
  EXPECT_EQ(LayerConnectionLatency::max(), 4);
}

TEST(RangedInteger, DiscoveryTimeType) {
  // Ada: subtype Discovery_Time is Positive range 1 .. 9;
  struct DiscoveryTimeTag {};
  using DiscoveryTime = RangedInteger<int, 1, 9, DiscoveryTimeTag>;

  constexpr DiscoveryTime TIME{5};
  EXPECT_EQ(TIME.value(), 5);
  EXPECT_EQ(DiscoveryTime::min(), 1);
  EXPECT_EQ(DiscoveryTime::max(), 9);
}

TEST(RangedInteger, TemperatureType) {
  // Ada: subtype Temperature_Type is Natural range 0 .. 120;
  struct TemperatureTypeTag {};
  using TemperatureType = RangedInteger<int, 0, 120, TemperatureTypeTag>;

  constexpr TemperatureType TEMP{25};
  EXPECT_EQ(TEMP.value(), 25);
  EXPECT_EQ(TemperatureType::min(), 0);
  EXPECT_EQ(TemperatureType::max(), 120);
}

TEST(RangedInteger, HumidityType) {
  // Ada: subtype Humidity_Type is Natural range 0 .. 100;
  struct HumidityTypeTag {};
  using HumidityType = RangedInteger<int, 0, 100, HumidityTypeTag>;

  constexpr HumidityType HUM{60};
  EXPECT_EQ(HUM.value(), 60);
  EXPECT_EQ(HumidityType::min(), 0);
  EXPECT_EQ(HumidityType::max(), 100);
}

TEST(RangedInteger, PIONumberType) {
  // Ada: subtype PIO_Number is Positive range 1 .. 3;
  struct PIONumberTag {};
  using PIONumber = RangedInteger<int, 1, 3, PIONumberTag>;

  constexpr PIONumber PIO{2};
  EXPECT_EQ(PIO.value(), 2);
  EXPECT_EQ(PIONumber::min(), 1);
  EXPECT_EQ(PIONumber::max(), 3);
}

TEST(RangedInteger, MACWhiteListIndexType) {
  // Ada: type MAC_White_List_Index is range 1 .. 3;
  struct MACWhiteListIndexTag {};
  using MACWhiteListIndex = RangedInteger<int, 1, 3, MACWhiteListIndexTag>;

  constexpr MACWhiteListIndex INDEX{1};
  EXPECT_EQ(INDEX.value(), 1);
  EXPECT_EQ(MACWhiteListIndex::min(), 1);
  EXPECT_EQ(MACWhiteListIndex::max(), 3);
}

// =============================================================================
// Type Traits Tests
// =============================================================================

TEST(RangedInteger, IsTriviallyCopyable) {
  EXPECT_TRUE(std::is_trivially_copyable_v<Percent>);
  EXPECT_TRUE(std::is_trivially_copyable_v<Temperature>);
}

TEST(RangedInteger, IsStandardLayout) {
  EXPECT_TRUE(std::is_standard_layout_v<Percent>);
  EXPECT_TRUE(std::is_standard_layout_v<Temperature>);
}

TEST(RangedInteger, SizeIsMinimal) {
  // RangedInteger should be same size as underlying type
  EXPECT_EQ(sizeof(Percent), sizeof(int));
  EXPECT_EQ(sizeof(Temperature), sizeof(int));
}
