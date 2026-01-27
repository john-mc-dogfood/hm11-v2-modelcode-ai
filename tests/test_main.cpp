/**
 * @file test_main.cpp
 * @brief Basic test to verify build system is working correctly
 *
 * This minimal test file ensures that:
 * - Google Test framework is properly linked
 * - CMake configuration is correct
 * - CTest integration is functional
 */

#include <gtest/gtest.h>

/**
 * @brief Trivial test to verify test infrastructure
 *
 * This test always passes and serves as a sanity check
 * that the build system and testing framework are working.
 */
TEST(BuildSystemTest, BasicTest) {
    EXPECT_TRUE(true);
    EXPECT_EQ(1 + 1, 2);
}

/**
 * @brief Test that demonstrates assertion behavior
 */
TEST(BuildSystemTest, AssertionTest) {
    constexpr int expected = 42;
    constexpr int actual = 42;
    ASSERT_EQ(expected, actual);
}
