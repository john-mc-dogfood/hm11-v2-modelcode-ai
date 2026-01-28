// HAL Base Types Unit Tests
// Tests for hardware abstraction layer foundation types
//
// This file verifies that the HAL base types (UInt8, UInt16, UInt32, UInt64)
// and array types (UInt8Array, etc.) have correct sizes, properties, and
// behavior matching Ada's HAL package semantics.

#include <hm11/hal/base_types.hpp>

#include <gtest/gtest.h>

#include <array>
#include <limits>
#include <type_traits>
#include <vector>

namespace {

using hm11::hal::UInt8;
using hm11::hal::UInt16;
using hm11::hal::UInt32;
using hm11::hal::UInt64;
using hm11::hal::UInt8Array;
using hm11::hal::UInt8ConstArray;
using hm11::hal::UInt16Array;
using hm11::hal::UInt16ConstArray;
using hm11::hal::UInt32Array;
using hm11::hal::UInt32ConstArray;

// ============================================================================
// Integer Type Size Tests
// ============================================================================

TEST(HalBaseTypes, UInt8Size) {
    EXPECT_EQ(sizeof(UInt8), 1);
    EXPECT_TRUE((std::is_same_v<UInt8, std::uint8_t>));
}

TEST(HalBaseTypes, UInt16Size) {
    EXPECT_EQ(sizeof(UInt16), 2);
    EXPECT_TRUE((std::is_same_v<UInt16, std::uint16_t>));
}

TEST(HalBaseTypes, UInt32Size) {
    EXPECT_EQ(sizeof(UInt32), 4);
    EXPECT_TRUE((std::is_same_v<UInt32, std::uint32_t>));
}

TEST(HalBaseTypes, UInt64Size) {
    EXPECT_EQ(sizeof(UInt64), 8);
    EXPECT_TRUE((std::is_same_v<UInt64, std::uint64_t>));
}

// ============================================================================
// Integer Type Properties Tests
// ============================================================================

TEST(HalBaseTypes, UInt8Properties) {
    EXPECT_TRUE(std::is_unsigned_v<UInt8>);
    EXPECT_TRUE(std::is_integral_v<UInt8>);
    EXPECT_TRUE(std::is_standard_layout_v<UInt8>);
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt8>);
    EXPECT_EQ(std::numeric_limits<UInt8>::min(), 0);
    EXPECT_EQ(std::numeric_limits<UInt8>::max(), 255);
}

TEST(HalBaseTypes, UInt16Properties) {
    EXPECT_TRUE(std::is_unsigned_v<UInt16>);
    EXPECT_TRUE(std::is_integral_v<UInt16>);
    EXPECT_TRUE(std::is_standard_layout_v<UInt16>);
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt16>);
    EXPECT_EQ(std::numeric_limits<UInt16>::min(), 0);
    EXPECT_EQ(std::numeric_limits<UInt16>::max(), 65535);
}

TEST(HalBaseTypes, UInt32Properties) {
    EXPECT_TRUE(std::is_unsigned_v<UInt32>);
    EXPECT_TRUE(std::is_integral_v<UInt32>);
    EXPECT_TRUE(std::is_standard_layout_v<UInt32>);
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt32>);
    EXPECT_EQ(std::numeric_limits<UInt32>::min(), 0);
    EXPECT_EQ(std::numeric_limits<UInt32>::max(), 4294967295U);
}

TEST(HalBaseTypes, UInt64Properties) {
    EXPECT_TRUE(std::is_unsigned_v<UInt64>);
    EXPECT_TRUE(std::is_integral_v<UInt64>);
    EXPECT_TRUE(std::is_standard_layout_v<UInt64>);
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt64>);
    EXPECT_EQ(std::numeric_limits<UInt64>::min(), 0);
    EXPECT_EQ(std::numeric_limits<UInt64>::max(), 18446744073709551615ULL);
}

// ============================================================================
// Array Type Tests
// ============================================================================

TEST(HalBaseTypes, UInt8ArrayBasic) {
    // Create a buffer and wrap it in a span
    std::array<UInt8, 4> buffer = {0x01, 0x02, 0x03, 0x04};
    UInt8Array arr(buffer);

    EXPECT_EQ(arr.size(), 4);
    EXPECT_FALSE(arr.empty());
    EXPECT_EQ(arr[0], 0x01);
    EXPECT_EQ(arr[1], 0x02);
    EXPECT_EQ(arr[2], 0x03);
    EXPECT_EQ(arr[3], 0x04);
}

TEST(HalBaseTypes, UInt8ArrayModification) {
    // Test write access through span
    std::array<UInt8, 3> buffer = {0x00, 0x00, 0x00};
    UInt8Array arr(buffer);

    arr[0] = 0xAA;
    arr[1] = 0xBB;
    arr[2] = 0xCC;

    EXPECT_EQ(buffer[0], 0xAA);
    EXPECT_EQ(buffer[1], 0xBB);
    EXPECT_EQ(buffer[2], 0xCC);
}

TEST(HalBaseTypes, UInt8ConstArray) {
    // Test read-only access
    const std::array<UInt8, 3> buffer = {0x10, 0x20, 0x30};
    UInt8ConstArray arr(buffer);

    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 0x10);
    EXPECT_EQ(arr[1], 0x20);
    EXPECT_EQ(arr[2], 0x30);
}

TEST(HalBaseTypes, UInt16ArrayBasic) {
    std::array<UInt16, 3> buffer = {0x1234, 0x5678, 0x9ABC};
    UInt16Array arr(buffer);

    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 0x1234);
    EXPECT_EQ(arr[1], 0x5678);
    EXPECT_EQ(arr[2], 0x9ABC);
}

TEST(HalBaseTypes, UInt32ArrayBasic) {
    std::array<UInt32, 2> buffer = {0x12345678, 0xABCDEF00};
    UInt32Array arr(buffer);

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 0x12345678);
    EXPECT_EQ(arr[1], 0xABCDEF00);
}

TEST(HalBaseTypes, UInt16ConstArray) {
    // Test read-only access for UInt16
    const std::array<UInt16, 3> buffer = {0x1111, 0x2222, 0x3333};
    UInt16ConstArray arr(buffer);

    EXPECT_EQ(arr.size(), 3);
    EXPECT_EQ(arr[0], 0x1111);
    EXPECT_EQ(arr[1], 0x2222);
    EXPECT_EQ(arr[2], 0x3333);
}

TEST(HalBaseTypes, UInt32ConstArray) {
    // Test read-only access for UInt32
    const std::array<UInt32, 2> buffer = {0xAAAAAAAA, 0xBBBBBBBB};
    UInt32ConstArray arr(buffer);

    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 0xAAAAAAAA);
    EXPECT_EQ(arr[1], 0xBBBBBBBB);
}

// ============================================================================
// Array Type Iteration Tests
// ============================================================================

TEST(HalBaseTypes, UInt8ArrayIteration) {
    std::array<UInt8, 5> buffer = {1, 2, 3, 4, 5};
    UInt8Array arr(buffer);

    // Test range-based for loop
    int sum = 0;
    for (UInt8 val : arr) {
        sum += static_cast<int>(val);
    }
    EXPECT_EQ(sum, 15);

    // Test iterator
    auto it = arr.begin();
    EXPECT_EQ(*it, 1);
    ++it;
    EXPECT_EQ(*it, 2);
    it += 2;
    EXPECT_EQ(*it, 4);
}

// ============================================================================
// Array Type Slicing Tests
// ============================================================================

TEST(HalBaseTypes, UInt8ArraySubspan) {
    std::array<UInt8, 6> buffer = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55};
    UInt8Array arr(buffer);

    // Create a subspan (equivalent to Ada slice)
    auto sub = arr.subspan(2, 3);

    EXPECT_EQ(sub.size(), 3);
    EXPECT_EQ(sub[0], 0x22);
    EXPECT_EQ(sub[1], 0x33);
    EXPECT_EQ(sub[2], 0x44);
}

// ============================================================================
// Array Type from Vector Tests
// ============================================================================

TEST(HalBaseTypes, UInt8ArrayFromVector) {
    // Test that std::span can wrap std::vector (dynamic allocation)
    std::vector<UInt8> vec = {0xAA, 0xBB, 0xCC, 0xDD};
    UInt8Array arr(vec);

    EXPECT_EQ(arr.size(), 4);
    EXPECT_EQ(arr[0], 0xAA);
    EXPECT_EQ(arr[3], 0xDD);
}

// ============================================================================
// Empty Array Tests
// ============================================================================

TEST(HalBaseTypes, UInt8ArrayEmpty) {
    UInt8Array arr;

    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0);
}

// ============================================================================
// Array Type Compatibility Tests
// ============================================================================

TEST(HalBaseTypes, UInt8ArrayFromRawPointer) {
    // Test construction from raw pointer and size (common in C interfaces)
    UInt8 buffer[4] = {0x01, 0x02, 0x03, 0x04};
    UInt8Array arr(buffer, 4);

    EXPECT_EQ(arr.size(), 4);
    EXPECT_EQ(arr[0], 0x01);
    EXPECT_EQ(arr[3], 0x04);
}

// ============================================================================
// Type Trait Tests
// ============================================================================

TEST(HalBaseTypes, ArrayTypeProperties) {
    // Verify std::span properties
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt8Array>);
    EXPECT_TRUE(std::is_standard_layout_v<UInt8Array>);
}

}  // namespace
