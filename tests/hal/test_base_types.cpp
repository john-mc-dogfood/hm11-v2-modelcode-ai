// SPDX-License-Identifier: BSD-3-Clause
// Copyright (C) 2025, Migration to C++
//
// Unit tests for HAL Base Types
//
// This file provides comprehensive unit tests for the base types defined in
// hm11/hal/base_types.hpp, verifying that they have the correct sizes,
// properties, and behavior expected from the Ada HAL package.

#include "hm11/hal/base_types.hpp"

#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <type_traits>
#include <vector>

namespace hm11::hal {
namespace {

// =============================================================================
// Integer Type Size Tests
// =============================================================================
// Verify that each integer type has the expected size in bytes

TEST(BaseTypesTest, UInt8Size) {
  EXPECT_EQ(sizeof(UInt8), 1u);
  EXPECT_EQ(sizeof(UInt8) * 8, 8u);  // 8 bits
}

TEST(BaseTypesTest, UInt16Size) {
  EXPECT_EQ(sizeof(UInt16), 2u);
  EXPECT_EQ(sizeof(UInt16) * 8, 16u);  // 16 bits
}

TEST(BaseTypesTest, UInt32Size) {
  EXPECT_EQ(sizeof(UInt32), 4u);
  EXPECT_EQ(sizeof(UInt32) * 8, 32u);  // 32 bits
}

TEST(BaseTypesTest, UInt64Size) {
  EXPECT_EQ(sizeof(UInt64), 8u);
  EXPECT_EQ(sizeof(UInt64) * 8, 64u);  // 64 bits
}

// =============================================================================
// Integer Type Traits Tests
// =============================================================================
// Verify that each type has the expected properties (unsigned, standard layout,
// trivially copyable, etc.)

TEST(BaseTypesTest, UInt8Traits) {
  EXPECT_TRUE(std::is_unsigned_v<UInt8>);
  EXPECT_TRUE(std::is_integral_v<UInt8>);
  EXPECT_TRUE(std::is_standard_layout_v<UInt8>);
  EXPECT_TRUE(std::is_trivially_copyable_v<UInt8>);
  EXPECT_TRUE(std::is_trivially_constructible_v<UInt8>);
  EXPECT_TRUE(std::is_trivially_destructible_v<UInt8>);
}

TEST(BaseTypesTest, UInt16Traits) {
  EXPECT_TRUE(std::is_unsigned_v<UInt16>);
  EXPECT_TRUE(std::is_integral_v<UInt16>);
  EXPECT_TRUE(std::is_standard_layout_v<UInt16>);
  EXPECT_TRUE(std::is_trivially_copyable_v<UInt16>);
  EXPECT_TRUE(std::is_trivially_constructible_v<UInt16>);
  EXPECT_TRUE(std::is_trivially_destructible_v<UInt16>);
}

TEST(BaseTypesTest, UInt32Traits) {
  EXPECT_TRUE(std::is_unsigned_v<UInt32>);
  EXPECT_TRUE(std::is_integral_v<UInt32>);
  EXPECT_TRUE(std::is_standard_layout_v<UInt32>);
  EXPECT_TRUE(std::is_trivially_copyable_v<UInt32>);
  EXPECT_TRUE(std::is_trivially_constructible_v<UInt32>);
  EXPECT_TRUE(std::is_trivially_destructible_v<UInt32>);
}

TEST(BaseTypesTest, UInt64Traits) {
  EXPECT_TRUE(std::is_unsigned_v<UInt64>);
  EXPECT_TRUE(std::is_integral_v<UInt64>);
  EXPECT_TRUE(std::is_standard_layout_v<UInt64>);
  EXPECT_TRUE(std::is_trivially_copyable_v<UInt64>);
  EXPECT_TRUE(std::is_trivially_constructible_v<UInt64>);
  EXPECT_TRUE(std::is_trivially_destructible_v<UInt64>);
}

// =============================================================================
// Integer Type Range Tests
// =============================================================================
// Verify min/max values for each type match expected ranges

TEST(BaseTypesTest, UInt8Range) {
  EXPECT_EQ(std::numeric_limits<UInt8>::min(), 0u);
  EXPECT_EQ(std::numeric_limits<UInt8>::max(), 255u);
}

TEST(BaseTypesTest, UInt16Range) {
  EXPECT_EQ(std::numeric_limits<UInt16>::min(), 0u);
  EXPECT_EQ(std::numeric_limits<UInt16>::max(), 65535u);
}

TEST(BaseTypesTest, UInt32Range) {
  EXPECT_EQ(std::numeric_limits<UInt32>::min(), 0u);
  EXPECT_EQ(std::numeric_limits<UInt32>::max(), 4294967295u);
}

TEST(BaseTypesTest, UInt64Range) {
  EXPECT_EQ(std::numeric_limits<UInt64>::min(), 0u);
  EXPECT_EQ(std::numeric_limits<UInt64>::max(), 18446744073709551615ull);
}

// =============================================================================
// Integer Type Arithmetic Tests
// =============================================================================
// Basic smoke tests to ensure arithmetic operations work as expected

TEST(BaseTypesTest, UInt8Arithmetic) {
  UInt8 a = 10;
  UInt8 b = 20;
  EXPECT_EQ(a + b, 30u);
  EXPECT_EQ(b - a, 10u);
  EXPECT_EQ(a * b, 200u);
  EXPECT_EQ(b / a, 2u);
  EXPECT_EQ(b % a, 0u);
}

TEST(BaseTypesTest, UInt16Arithmetic) {
  UInt16 a = 1000;
  UInt16 b = 2000;
  EXPECT_EQ(a + b, 3000u);
  EXPECT_EQ(b - a, 1000u);
  EXPECT_EQ(a * static_cast<UInt16>(2), 2000u);
}

TEST(BaseTypesTest, UInt32Arithmetic) {
  UInt32 a = 100000;
  UInt32 b = 200000;
  EXPECT_EQ(a + b, 300000u);
  EXPECT_EQ(b - a, 100000u);
}

TEST(BaseTypesTest, UInt64Arithmetic) {
  UInt64 a = 1000000000;
  UInt64 b = 2000000000;
  EXPECT_EQ(a + b, 3000000000ull);
  EXPECT_EQ(b - a, 1000000000ull);
}

// =============================================================================
// Array Type Tests - Construction and Basic Usage
// =============================================================================
// Test that array types (std::span) work correctly with various data sources

TEST(BaseTypesTest, UInt8ArrayFromCArray) {
  UInt8 data[] = {1, 2, 3, 4, 5};
  UInt8_Array arr(data);

  EXPECT_EQ(arr.size(), 5u);
  EXPECT_EQ(arr[0], 1u);
  EXPECT_EQ(arr[4], 5u);
  EXPECT_FALSE(arr.empty());
}

TEST(BaseTypesTest, UInt8ArrayFromStdArray) {
  std::array<UInt8, 5> data = {10, 20, 30, 40, 50};
  UInt8_Array arr(data);

  EXPECT_EQ(arr.size(), 5u);
  EXPECT_EQ(arr[0], 10u);
  EXPECT_EQ(arr[4], 50u);
}

TEST(BaseTypesTest, UInt8ArrayFromVector) {
  std::vector<UInt8> data = {100, 101, 102, 103};
  UInt8_Array arr(data);

  EXPECT_EQ(arr.size(), 4u);
  EXPECT_EQ(arr[0], 100u);
  EXPECT_EQ(arr[3], 103u);
}

TEST(BaseTypesTest, UInt8ArrayEmpty) {
  UInt8_Array arr;
  EXPECT_TRUE(arr.empty());
  EXPECT_EQ(arr.size(), 0u);
}

TEST(BaseTypesTest, UInt16ArrayBasic) {
  std::array<UInt16, 3> data = {1000, 2000, 3000};
  UInt16_Array arr(data);

  EXPECT_EQ(arr.size(), 3u);
  EXPECT_EQ(arr[0], 1000u);
  EXPECT_EQ(arr[2], 3000u);
}

TEST(BaseTypesTest, UInt32ArrayBasic) {
  std::array<UInt32, 2> data = {100000, 200000};
  UInt32_Array arr(data);

  EXPECT_EQ(arr.size(), 2u);
  EXPECT_EQ(arr[0], 100000u);
  EXPECT_EQ(arr[1], 200000u);
}

// =============================================================================
// Array Type Tests - Iteration
// =============================================================================
// Test that arrays support range-based for loops and iterators

TEST(BaseTypesTest, UInt8ArrayIteration) {
  std::array<UInt8, 4> data = {1, 2, 3, 4};
  UInt8_Array arr(data);

  UInt8 sum = 0;
  for (UInt8 val : arr) {
    sum = static_cast<UInt8>(sum + val);
  }
  EXPECT_EQ(sum, 10u);
}

TEST(BaseTypesTest, UInt8ArrayIteratorAccess) {
  std::array<UInt8, 3> data = {10, 20, 30};
  UInt8_Array arr(data);

  auto it = arr.begin();
  EXPECT_EQ(*it, 10u);
  ++it;
  EXPECT_EQ(*it, 20u);
  ++it;
  EXPECT_EQ(*it, 30u);
  ++it;
  EXPECT_EQ(it, arr.end());
}

// =============================================================================
// Array Type Tests - Modification
// =============================================================================
// Test that non-const arrays allow element modification

TEST(BaseTypesTest, UInt8ArrayModification) {
  std::array<UInt8, 3> data = {1, 2, 3};
  UInt8_Array arr(data);

  arr[0] = 100;
  arr[1] = 200;

  EXPECT_EQ(data[0], 100u);
  EXPECT_EQ(data[1], 200u);
  EXPECT_EQ(arr[0], 100u);
  EXPECT_EQ(arr[1], 200u);
}

// =============================================================================
// Array Type Tests - Const Views
// =============================================================================
// Test that const array types work correctly

TEST(BaseTypesTest, UInt8ArrayConst) {
  std::array<UInt8, 3> data = {1, 2, 3};
  UInt8_Array_Const arr(data);

  EXPECT_EQ(arr.size(), 3u);
  EXPECT_EQ(arr[0], 1u);
  EXPECT_EQ(arr[2], 3u);
  // arr[0] = 10;  // Should not compile (const view)
}

TEST(BaseTypesTest, UInt16ArrayConst) {
  std::array<UInt16, 2> data = {100, 200};
  UInt16_Array_Const arr(data);

  EXPECT_EQ(arr.size(), 2u);
  EXPECT_EQ(arr[0], 100u);
  EXPECT_EQ(arr[1], 200u);
}

TEST(BaseTypesTest, UInt32ArrayConst) {
  std::array<UInt32, 2> data = {1000, 2000};
  UInt32_Array_Const arr(data);

  EXPECT_EQ(arr.size(), 2u);
  EXPECT_EQ(arr[0], 1000u);
  EXPECT_EQ(arr[1], 2000u);
}

// =============================================================================
// Array Type Tests - Subspans
// =============================================================================
// Test creating subviews of arrays (like Ada slices)

TEST(BaseTypesTest, UInt8ArraySubspan) {
  std::array<UInt8, 5> data = {1, 2, 3, 4, 5};
  UInt8_Array arr(data);

  // Get middle 3 elements [2, 3, 4]
  auto sub = arr.subspan(1, 3);
  EXPECT_EQ(sub.size(), 3u);
  EXPECT_EQ(sub[0], 2u);
  EXPECT_EQ(sub[1], 3u);
  EXPECT_EQ(sub[2], 4u);
}

TEST(BaseTypesTest, UInt8ArraySubspanToEnd) {
  std::array<UInt8, 5> data = {10, 20, 30, 40, 50};
  UInt8_Array arr(data);

  // Get from index 2 to end [30, 40, 50]
  auto sub = arr.subspan(2);
  EXPECT_EQ(sub.size(), 3u);
  EXPECT_EQ(sub[0], 30u);
  EXPECT_EQ(sub[2], 50u);
}

// =============================================================================
// Array Type Tests - Front and Back Access
// =============================================================================

TEST(BaseTypesTest, UInt8ArrayFrontBack) {
  std::array<UInt8, 3> data = {10, 20, 30};
  UInt8_Array arr(data);

  EXPECT_EQ(arr.front(), 10u);
  EXPECT_EQ(arr.back(), 30u);
}

// =============================================================================
// Interoperability Tests
// =============================================================================
// Test that our types can be used in contexts expecting standard types

TEST(BaseTypesTest, TypeAliasInterop) {
  // Verify our types are actual aliases, not new types
  EXPECT_TRUE((std::is_same_v<UInt8, std::uint8_t>));
  EXPECT_TRUE((std::is_same_v<UInt16, std::uint16_t>));
  EXPECT_TRUE((std::is_same_v<UInt32, std::uint32_t>));
  EXPECT_TRUE((std::is_same_v<UInt64, std::uint64_t>));
}

TEST(BaseTypesTest, ArrayTypeInterop) {
  // Verify array types are std::span
  EXPECT_TRUE((std::is_same_v<UInt8_Array, std::span<UInt8>>));
  EXPECT_TRUE((std::is_same_v<UInt16_Array, std::span<UInt16>>));
  EXPECT_TRUE((std::is_same_v<UInt32_Array, std::span<UInt32>>));
  EXPECT_TRUE((std::is_same_v<UInt8_Array_Const, std::span<const UInt8>>));
}

}  // namespace
}  // namespace hm11::hal
