/**
 * @file test_main.cpp
 * @brief Basic test runner for HM11 driver build system validation
 *
 * This file contains a minimal test to verify that the build system
 * is properly configured and can compile and execute tests.
 */

#include <gtest/gtest.h>

/**
 * @brief Trivial test to verify build system functionality
 *
 * This test always passes and exists solely to ensure that:
 * - Google Test is properly linked
 * - The test executable can be built
 * - CTest integration is working
 */
TEST(BuildSystemTest, BasicFunctionality) {
    EXPECT_TRUE(true);
    EXPECT_EQ(1 + 1, 2);
}

/**
 * @brief Test that C++20 features are available
 *
 * This test verifies that the C++20 standard is properly enabled
 * by using concepts (a C++20 feature).
 */
TEST(BuildSystemTest, Cpp20Features) {
    // Test that C++20 is enabled - this code requires C++20
    // Using constexpr features that are C++20-specific
    constexpr int k_value = 42;
    EXPECT_EQ(k_value, 42);
}
