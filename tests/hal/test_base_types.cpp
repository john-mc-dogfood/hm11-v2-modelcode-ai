/**
 * @file test_base_types.cpp
 * @brief Unit tests for HAL base types
 *
 * These tests verify that the HAL base types defined in base_types.hpp
 * match the expected properties from the Ada HAL package:
 * - Correct sizes (8, 16, 32, 64 bits)
 * - Unsigned integer properties
 * - Standard layout and trivial copyability for hardware use
 * - Array type usage patterns with std::span
 *
 * Test Coverage:
 * - Type sizes via sizeof()
 * - Type traits (unsigned, standard layout, trivially copyable)
 * - Array type construction and usage
 * - Const correctness for array views
 */

#include "hm11/hal/base_types.hpp"

#include <gtest/gtest.h>

#include <type_traits>
#include <vector>

using namespace hm11::hal;

/**
 * @brief Test suite for HAL base types
 */
class HALBaseTypesTest : public ::testing::Test {
protected:
    // Sample data for array tests
    std::array<UInt8, 4> uint8_data{0x12, 0x34, 0x56, 0x78};
    std::array<UInt16, 4> uint16_data{0x1234, 0x5678, 0x9ABC, 0xDEF0};
    std::array<UInt32, 4> uint32_data{0x12345678, 0x9ABCDEF0, 0x11223344,
                                       0x55667788};
};

// =============================================================================
// Basic Type Size Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8Size) {
    EXPECT_EQ(sizeof(UInt8), 1) << "UInt8 must be exactly 8 bits (1 byte)";
}

TEST_F(HALBaseTypesTest, UInt16Size) {
    EXPECT_EQ(sizeof(UInt16), 2) << "UInt16 must be exactly 16 bits (2 bytes)";
}

TEST_F(HALBaseTypesTest, UInt32Size) {
    EXPECT_EQ(sizeof(UInt32), 4) << "UInt32 must be exactly 32 bits (4 bytes)";
}

TEST_F(HALBaseTypesTest, UInt64Size) {
    EXPECT_EQ(sizeof(UInt64), 8) << "UInt64 must be exactly 64 bits (8 bytes)";
}

// =============================================================================
// Type Properties Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8IsUnsigned) {
    EXPECT_TRUE(std::is_unsigned_v<UInt8>)
        << "UInt8 must be an unsigned integer type";
}

TEST_F(HALBaseTypesTest, UInt16IsUnsigned) {
    EXPECT_TRUE(std::is_unsigned_v<UInt16>)
        << "UInt16 must be an unsigned integer type";
}

TEST_F(HALBaseTypesTest, UInt32IsUnsigned) {
    EXPECT_TRUE(std::is_unsigned_v<UInt32>)
        << "UInt32 must be an unsigned integer type";
}

TEST_F(HALBaseTypesTest, UInt64IsUnsigned) {
    EXPECT_TRUE(std::is_unsigned_v<UInt64>)
        << "UInt64 must be an unsigned integer type";
}

TEST_F(HALBaseTypesTest, TypesAreStandardLayout) {
    EXPECT_TRUE(std::is_standard_layout_v<UInt8>)
        << "UInt8 must be standard layout for hardware compatibility";
    EXPECT_TRUE(std::is_standard_layout_v<UInt16>)
        << "UInt16 must be standard layout for hardware compatibility";
    EXPECT_TRUE(std::is_standard_layout_v<UInt32>)
        << "UInt32 must be standard layout for hardware compatibility";
    EXPECT_TRUE(std::is_standard_layout_v<UInt64>)
        << "UInt64 must be standard layout for hardware compatibility";
}

TEST_F(HALBaseTypesTest, TypesAreTriviallyCopyable) {
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt8>)
        << "UInt8 must be trivially copyable for DMA operations";
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt16>)
        << "UInt16 must be trivially copyable for DMA operations";
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt32>)
        << "UInt32 must be trivially copyable for DMA operations";
    EXPECT_TRUE(std::is_trivially_copyable_v<UInt64>)
        << "UInt64 must be trivially copyable for DMA operations";
}

// =============================================================================
// Value Range Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8Range) {
    UInt8 min = 0;
    UInt8 max = 255;
    EXPECT_EQ(min, 0);
    EXPECT_EQ(max, 255);

    // Test wraparound behavior (unsigned modular arithmetic)
    UInt8 wraparound = max + 1;
    EXPECT_EQ(wraparound, 0);
}

TEST_F(HALBaseTypesTest, UInt16Range) {
    UInt16 min = 0;
    UInt16 max = 65535;
    EXPECT_EQ(min, 0);
    EXPECT_EQ(max, 65535);

    // Test wraparound behavior
    UInt16 wraparound = max + 1;
    EXPECT_EQ(wraparound, 0);
}

TEST_F(HALBaseTypesTest, UInt32Range) {
    UInt32 min = 0;
    UInt32 max = 0xFFFFFFFF;
    EXPECT_EQ(min, 0U);
    EXPECT_EQ(max, 0xFFFFFFFFU);
}

TEST_F(HALBaseTypesTest, UInt64Range) {
    UInt64 min = 0;
    UInt64 max = 0xFFFFFFFFFFFFFFFFULL;
    EXPECT_EQ(min, 0ULL);
    EXPECT_EQ(max, 0xFFFFFFFFFFFFFFFFULL);
}

// =============================================================================
// Array Type Construction Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArrayConstruction) {
    // Construct from std::array
    UInt8_Array array_view{uint8_data};

    EXPECT_EQ(array_view.size(), 4);
    EXPECT_EQ(array_view[0], 0x12);
    EXPECT_EQ(array_view[1], 0x34);
    EXPECT_EQ(array_view[2], 0x56);
    EXPECT_EQ(array_view[3], 0x78);
}

TEST_F(HALBaseTypesTest, UInt16ArrayConstruction) {
    UInt16_Array array_view{uint16_data};

    EXPECT_EQ(array_view.size(), 4);
    EXPECT_EQ(array_view[0], 0x1234);
    EXPECT_EQ(array_view[1], 0x5678);
    EXPECT_EQ(array_view[2], 0x9ABC);
    EXPECT_EQ(array_view[3], 0xDEF0);
}

TEST_F(HALBaseTypesTest, UInt32ArrayConstruction) {
    UInt32_Array array_view{uint32_data};

    EXPECT_EQ(array_view.size(), 4);
    EXPECT_EQ(array_view[0], 0x12345678U);
    EXPECT_EQ(array_view[1], 0x9ABCDEF0U);
    EXPECT_EQ(array_view[2], 0x11223344U);
    EXPECT_EQ(array_view[3], 0x55667788U);
}

// =============================================================================
// Array Mutability Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArrayMutation) {
    std::array<UInt8, 4> data{1, 2, 3, 4};
    UInt8_Array array_view{data};

    // Verify we can mutate through the view
    array_view[0] = 10;
    array_view[1] = 20;

    EXPECT_EQ(data[0], 10);
    EXPECT_EQ(data[1], 20);
}

TEST_F(HALBaseTypesTest, UInt8ArrayConstView) {
    const std::array<UInt8, 4> const_data{1, 2, 3, 4};
    UInt8_Array_Const const_view{const_data};

    // Verify we can read but not mutate
    EXPECT_EQ(const_view[0], 1);
    EXPECT_EQ(const_view[1], 2);

    // Uncommenting the following should cause a compile error:
    // const_view[0] = 10; // Error: assignment of read-only location
}

// =============================================================================
// Array Subview Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArraySubview) {
    std::array<UInt8, 8> data{0, 1, 2, 3, 4, 5, 6, 7};
    UInt8_Array full_view{data};

    // Create subview (middle 4 elements)
    auto subview = full_view.subspan(2, 4);

    EXPECT_EQ(subview.size(), 4);
    EXPECT_EQ(subview[0], 2);
    EXPECT_EQ(subview[1], 3);
    EXPECT_EQ(subview[2], 4);
    EXPECT_EQ(subview[3], 5);
}

// =============================================================================
// Array Iteration Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArrayIteration) {
    UInt8_Array array_view{uint8_data};

    // Test range-based for loop
    size_t index = 0;
    for (UInt8 value : array_view) {
        EXPECT_EQ(value, uint8_data[index]);
        ++index;
    }
    EXPECT_EQ(index, 4);
}

TEST_F(HALBaseTypesTest, UInt16ArrayIteration) {
    UInt16_Array array_view{uint16_data};

    // Test iterator-based loop
    auto it = array_view.begin();
    EXPECT_EQ(*it, 0x1234);
    ++it;
    EXPECT_EQ(*it, 0x5678);
    ++it;
    EXPECT_EQ(*it, 0x9ABC);
    ++it;
    EXPECT_EQ(*it, 0xDEF0);
    ++it;
    EXPECT_EQ(it, array_view.end());
}

// =============================================================================
// Array Empty State Tests
// =============================================================================

TEST_F(HALBaseTypesTest, EmptyArrayView) {
    std::array<UInt8, 0> empty_data{};
    UInt8_Array empty_view{empty_data};

    EXPECT_TRUE(empty_view.empty());
    EXPECT_EQ(empty_view.size(), 0);
}

// =============================================================================
// Array Construction from C Arrays
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArrayFromCArray) {
    UInt8 c_array[] = {0xAA, 0xBB, 0xCC, 0xDD};
    UInt8_Array array_view{c_array, 4};

    EXPECT_EQ(array_view.size(), 4);
    EXPECT_EQ(array_view[0], 0xAA);
    EXPECT_EQ(array_view[1], 0xBB);
    EXPECT_EQ(array_view[2], 0xCC);
    EXPECT_EQ(array_view[3], 0xDD);
}

// =============================================================================
// Type Compatibility Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8CompatibilityWithStdUint8) {
    // Verify that UInt8 is compatible with std::uint8_t
    EXPECT_TRUE((std::is_same_v<UInt8, std::uint8_t>));
}

TEST_F(HALBaseTypesTest, UInt16CompatibilityWithStdUint16) {
    EXPECT_TRUE((std::is_same_v<UInt16, std::uint16_t>));
}

TEST_F(HALBaseTypesTest, UInt32CompatibilityWithStdUint32) {
    EXPECT_TRUE((std::is_same_v<UInt32, std::uint32_t>));
}

TEST_F(HALBaseTypesTest, UInt64CompatibilityWithStdUint64) {
    EXPECT_TRUE((std::is_same_v<UInt64, std::uint64_t>));
}

// =============================================================================
// Array Data Pointer Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArrayDataPointer) {
    std::array<UInt8, 4> data{1, 2, 3, 4};
    UInt8_Array array_view{data};

    // Verify data() returns pointer to first element
    EXPECT_EQ(array_view.data(), data.data());
    EXPECT_EQ(*array_view.data(), 1);
}

// =============================================================================
// Vector Compatibility Tests
// =============================================================================

TEST_F(HALBaseTypesTest, UInt8ArrayFromVector) {
    std::vector<UInt8> vec{0x10, 0x20, 0x30, 0x40, 0x50};
    UInt8_Array array_view{vec};

    EXPECT_EQ(array_view.size(), 5);
    EXPECT_EQ(array_view[0], 0x10);
    EXPECT_EQ(array_view[4], 0x50);

    // Modify through span
    array_view[2] = 0xFF;
    EXPECT_EQ(vec[2], 0xFF);
}
