//==============================================================================
// Unit Tests for FixedString Template
//==============================================================================
// Comprehensive tests covering:
// - Character validator behavior (HexCharValidator, DigitCharValidator)
// - Construction from string literals (compile-time validation)
// - Construction from C-strings (runtime validation)
// - Construction from std::string_view (runtime validation)
// - Array-like interface (operator[], size, data, begin/end)
// - Comparison operators (==, !=, <, <=, >, >=)
// - Conversion to std::string_view
// - Constexpr behavior and compile-time validation
// - Iterator support for range-based for loops
//==============================================================================

#include "hm11/types/fixed_string.hpp"
#include <gtest/gtest.h>
#include <string_view>
#include <algorithm>

using namespace hm11::types;

//==============================================================================
// Character Validator Tests
//==============================================================================

TEST(HexCharValidatorTest, ValidatesUppercaseHexDigits) {
    // Valid hex characters: 0-9, A-F
    for (char c = '0'; c <= '9'; ++c) {
        EXPECT_TRUE(HexCharValidator::is_valid(c)) << "Character: " << c;
    }
    for (char c = 'A'; c <= 'F'; ++c) {
        EXPECT_TRUE(HexCharValidator::is_valid(c)) << "Character: " << c;
    }
}

TEST(HexCharValidatorTest, RejectsLowercaseHexDigits) {
    // Lowercase hex letters are not valid (uppercase only)
    for (char c = 'a'; c <= 'f'; ++c) {
        EXPECT_FALSE(HexCharValidator::is_valid(c)) << "Character: " << c;
    }
}

TEST(HexCharValidatorTest, RejectsInvalidCharacters) {
    // Invalid characters: G-Z, special characters, etc.
    EXPECT_FALSE(HexCharValidator::is_valid('G'));
    EXPECT_FALSE(HexCharValidator::is_valid('Z'));
    EXPECT_FALSE(HexCharValidator::is_valid('g'));
    EXPECT_FALSE(HexCharValidator::is_valid('z'));
    EXPECT_FALSE(HexCharValidator::is_valid(' '));
    EXPECT_FALSE(HexCharValidator::is_valid('-'));
    EXPECT_FALSE(HexCharValidator::is_valid(':'));
    EXPECT_FALSE(HexCharValidator::is_valid('\0'));
}

TEST(DigitCharValidatorTest, ValidatesDecimalDigits) {
    // Valid digit characters: 0-9
    for (char c = '0'; c <= '9'; ++c) {
        EXPECT_TRUE(DigitCharValidator::is_valid(c)) << "Character: " << c;
    }
}

TEST(DigitCharValidatorTest, RejectsNonDigitCharacters) {
    // Invalid characters: letters, special characters, etc.
    EXPECT_FALSE(DigitCharValidator::is_valid('A'));
    EXPECT_FALSE(DigitCharValidator::is_valid('F'));
    EXPECT_FALSE(DigitCharValidator::is_valid('a'));
    EXPECT_FALSE(DigitCharValidator::is_valid('f'));
    EXPECT_FALSE(DigitCharValidator::is_valid(' '));
    EXPECT_FALSE(DigitCharValidator::is_valid('-'));
    EXPECT_FALSE(DigitCharValidator::is_valid(':'));
    EXPECT_FALSE(DigitCharValidator::is_valid('\0'));
}

TEST(DigitCharValidatorTest, ValidatorIsConstexpr) {
    // Verify that validator can be used in constexpr contexts
    constexpr bool is_zero_valid = DigitCharValidator::is_valid('0');
    constexpr bool is_a_valid = DigitCharValidator::is_valid('A');
    EXPECT_TRUE(is_zero_valid);
    EXPECT_FALSE(is_a_valid);
}

//==============================================================================
// FixedString Construction Tests
//==============================================================================

TEST(FixedStringTest, DefaultConstructor) {
    FixedString<12, HexCharValidator> str;

    // All characters should be initialized to '0' (as per linter modification)
    for (std::size_t i = 0; i < str.size(); ++i) {
        EXPECT_EQ(str[i], '0');
    }
}

TEST(FixedStringTest, ConstructFromStringLiteral) {
    // Valid 12-character hex MAC address
    constexpr FixedString<12, HexCharValidator> mac{"B49A4C123456"};

    EXPECT_EQ(mac.size(), 12);
    EXPECT_EQ(mac[0], 'B');
    EXPECT_EQ(mac[1], '4');
    EXPECT_EQ(mac[11], '6');
}

TEST(FixedStringTest, ConstructFromStringLiteralDigits) {
    // Valid 6-character digit PIN
    constexpr FixedString<6, DigitCharValidator> pin{"123456"};

    EXPECT_EQ(pin.size(), 6);
    EXPECT_EQ(pin[0], '1');
    EXPECT_EQ(pin[5], '6');
}

TEST(FixedStringTest, ConstructFromCString) {
    // Valid 4-character hex UUID
    const char* uuid_str = "FFE0";
    FixedString<4, HexCharValidator> uuid{uuid_str};

    EXPECT_EQ(uuid.size(), 4);
    EXPECT_EQ(uuid[0], 'F');
    EXPECT_EQ(uuid[1], 'F');
    EXPECT_EQ(uuid[2], 'E');
    EXPECT_EQ(uuid[3], '0');
}

TEST(FixedStringTest, ConstructFromStringView) {
    // Valid 32-character hex iBeacon UUID
    std::string_view sv = "74278BDA00014000800000805F9B34FB";
    FixedString<32, HexCharValidator> beacon_uuid{sv};

    EXPECT_EQ(beacon_uuid.size(), 32);
    EXPECT_EQ(beacon_uuid[0], '7');
    EXPECT_EQ(beacon_uuid[31], 'B');
}

TEST(FixedStringTest, ConstructFromStringViewDigits) {
    // Valid 2-character digit work interval
    std::string_view sv = "05";
    FixedString<2, DigitCharValidator> interval{sv};

    EXPECT_EQ(interval.size(), 2);
    EXPECT_EQ(interval[0], '0');
    EXPECT_EQ(interval[1], '5');
}

//==============================================================================
// Array-like Interface Tests
//==============================================================================

TEST(FixedStringTest, OperatorIndexAccess) {
    constexpr FixedString<4, HexCharValidator> uuid{"FFE0"};

    EXPECT_EQ(uuid[0], 'F');
    EXPECT_EQ(uuid[1], 'F');
    EXPECT_EQ(uuid[2], 'E');
    EXPECT_EQ(uuid[3], '0');
}

TEST(FixedStringTest, Size) {
    FixedString<12, HexCharValidator> mac12;
    FixedString<4, HexCharValidator> uuid4;
    FixedString<6, DigitCharValidator> pin6;
    FixedString<32, HexCharValidator> beacon32;

    EXPECT_EQ(mac12.size(), 12);
    EXPECT_EQ(uuid4.size(), 4);
    EXPECT_EQ(pin6.size(), 6);
    EXPECT_EQ(beacon32.size(), 32);
}

TEST(FixedStringTest, DataPointer) {
    FixedString<4, HexCharValidator> uuid{"FFE0"};

    const char* data_ptr = uuid.data();
    EXPECT_EQ(data_ptr[0], 'F');
    EXPECT_EQ(data_ptr[1], 'F');
    EXPECT_EQ(data_ptr[2], 'E');
    EXPECT_EQ(data_ptr[3], '0');
}

TEST(FixedStringTest, BeginEndIterators) {
    FixedString<4, HexCharValidator> uuid{"FFE0"};

    auto it = uuid.begin();
    EXPECT_EQ(*it, 'F');
    ++it;
    EXPECT_EQ(*it, 'F');
    ++it;
    EXPECT_EQ(*it, 'E');
    ++it;
    EXPECT_EQ(*it, '0');
    ++it;
    EXPECT_EQ(it, uuid.end());
}

TEST(FixedStringTest, RangeBasedForLoop) {
    FixedString<4, HexCharValidator> uuid{"FFE0"};

    std::string collected;
    for (char c : uuid) {
        collected += c;
    }

    EXPECT_EQ(collected, "FFE0");
}

TEST(FixedStringTest, ConversionToStringView) {
    FixedString<4, HexCharValidator> uuid{"FFE0"};

    std::string_view sv = uuid.view();
    EXPECT_EQ(sv.size(), 4);
    EXPECT_EQ(sv, "FFE0");
}

TEST(FixedStringTest, ImplicitConversionToStringView) {
    FixedString<4, HexCharValidator> uuid{"FFE0"};

    // Test explicit conversion to std::string_view via view() method
    auto check_view = [](std::string_view sv) {
        return sv == "FFE0";
    };

    EXPECT_TRUE(check_view(uuid.view()));
}

//==============================================================================
// Comparison Operator Tests
//==============================================================================

TEST(FixedStringTest, EqualityOperator) {
    FixedString<4, HexCharValidator> uuid1{"FFE0"};
    FixedString<4, HexCharValidator> uuid2{"FFE0"};
    FixedString<4, HexCharValidator> uuid3{"FFE1"};

    EXPECT_TRUE(uuid1 == uuid2);
    EXPECT_FALSE(uuid1 == uuid3);
}

TEST(FixedStringTest, InequalityOperator) {
    FixedString<4, HexCharValidator> uuid1{"FFE0"};
    FixedString<4, HexCharValidator> uuid2{"FFE0"};
    FixedString<4, HexCharValidator> uuid3{"FFE1"};

    EXPECT_FALSE(uuid1 != uuid2);
    EXPECT_TRUE(uuid1 != uuid3);
}

TEST(FixedStringTest, LessThanOperator) {
    FixedString<4, HexCharValidator> uuid1{"FFE0"};
    FixedString<4, HexCharValidator> uuid2{"FFE1"};
    FixedString<4, HexCharValidator> uuid3{"FFE0"};

    EXPECT_TRUE(uuid1 < uuid2);
    EXPECT_FALSE(uuid2 < uuid1);
    EXPECT_FALSE(uuid1 < uuid3);  // Equal strings
}

TEST(FixedStringTest, LessThanOrEqualOperator) {
    FixedString<4, HexCharValidator> uuid1{"FFE0"};
    FixedString<4, HexCharValidator> uuid2{"FFE1"};
    FixedString<4, HexCharValidator> uuid3{"FFE0"};

    EXPECT_TRUE(uuid1 <= uuid2);
    EXPECT_FALSE(uuid2 <= uuid1);
    EXPECT_TRUE(uuid1 <= uuid3);  // Equal strings
}

TEST(FixedStringTest, GreaterThanOperator) {
    FixedString<4, HexCharValidator> uuid1{"FFE1"};
    FixedString<4, HexCharValidator> uuid2{"FFE0"};
    FixedString<4, HexCharValidator> uuid3{"FFE1"};

    EXPECT_TRUE(uuid1 > uuid2);
    EXPECT_FALSE(uuid2 > uuid1);
    EXPECT_FALSE(uuid1 > uuid3);  // Equal strings
}

TEST(FixedStringTest, GreaterThanOrEqualOperator) {
    FixedString<4, HexCharValidator> uuid1{"FFE1"};
    FixedString<4, HexCharValidator> uuid2{"FFE0"};
    FixedString<4, HexCharValidator> uuid3{"FFE1"};

    EXPECT_TRUE(uuid1 >= uuid2);
    EXPECT_FALSE(uuid2 >= uuid1);
    EXPECT_TRUE(uuid1 >= uuid3);  // Equal strings
}

TEST(FixedStringTest, LexicographicComparison) {
    // Test lexicographic ordering
    FixedString<4, HexCharValidator> uuid1{"0000"};
    FixedString<4, HexCharValidator> uuid2{"0001"};
    FixedString<4, HexCharValidator> uuid3{"000F"};
    FixedString<4, HexCharValidator> uuid4{"0010"};
    FixedString<4, HexCharValidator> uuid5{"FFFF"};

    EXPECT_TRUE(uuid1 < uuid2);
    EXPECT_TRUE(uuid2 < uuid3);
    EXPECT_TRUE(uuid3 < uuid4);
    EXPECT_TRUE(uuid4 < uuid5);

    EXPECT_TRUE(uuid5 > uuid4);
    EXPECT_TRUE(uuid4 > uuid3);
    EXPECT_TRUE(uuid3 > uuid2);
    EXPECT_TRUE(uuid2 > uuid1);
}

//==============================================================================
// Constexpr Behavior Tests
//==============================================================================

TEST(FixedStringTest, ConstexprConstruction) {
    // Verify that FixedString can be constructed at compile time
    constexpr FixedString<4, HexCharValidator> uuid{"FFE0"};
    constexpr FixedString<6, DigitCharValidator> pin{"123456"};
    constexpr FixedString<12, HexCharValidator> mac{"B49A4C123456"};

    // Use in constexpr context
    constexpr std::size_t uuid_size = uuid.size();
    constexpr char first_char = uuid[0];

    EXPECT_EQ(uuid_size, 4);
    EXPECT_EQ(first_char, 'F');
}

TEST(FixedStringTest, ConstexprComparison) {
    // Verify that comparisons can be done at compile time
    constexpr FixedString<4, HexCharValidator> uuid1{"FFE0"};
    constexpr FixedString<4, HexCharValidator> uuid2{"FFE0"};
    constexpr FixedString<4, HexCharValidator> uuid3{"FFE1"};

    constexpr bool equal = uuid1 == uuid2;
    constexpr bool not_equal = uuid1 == uuid3;
    constexpr bool less = uuid1 < uuid3;

    EXPECT_TRUE(equal);
    EXPECT_FALSE(not_equal);
    EXPECT_TRUE(less);
}

TEST(FixedStringTest, StaticAssertCompileTimeValidation) {
    // These should compile successfully (compile-time validation passes)
    constexpr FixedString<4, HexCharValidator> valid_hex{"FFFF"};
    constexpr FixedString<6, DigitCharValidator> valid_digits{"123456"};

    // Uncomment the following to verify compile-time errors:
    // constexpr FixedString<4, HexCharValidator> invalid_hex{"GGGG"};  // Should fail: G is not hex
    // constexpr FixedString<6, DigitCharValidator> invalid_digit{"12A456"};  // Should fail: A is not digit

    EXPECT_EQ(valid_hex.size(), 4);
    EXPECT_EQ(valid_digits.size(), 6);
}

//==============================================================================
// Real-World Usage Tests (Ada Type Equivalents)
//==============================================================================

TEST(FixedStringTest, MACAddressType) {
    // Ada: type MAC_Address is array (1 .. 12) of Hex_Character
    using MAC_Address = FixedString<12, HexCharValidator>;

    constexpr MAC_Address mac{"B49A4C123456"};
    EXPECT_EQ(mac.size(), 12);
    EXPECT_EQ(mac.view(), "B49A4C123456");
}

TEST(FixedStringTest, UUIDType) {
    // Ada: type UUID is array (1 .. 4) of Hex_Character
    using UUID = FixedString<4, HexCharValidator>;

    constexpr UUID uuid{"FFE0"};
    EXPECT_EQ(uuid.size(), 4);
    EXPECT_EQ(uuid.view(), "FFE0");
}

TEST(FixedStringTest, PINType) {
    // Ada: type PIN_Type is array (1 .. 6) of Digit_Character
    using PIN_Type = FixedString<6, DigitCharValidator>;

    constexpr PIN_Type pin{"123456"};
    EXPECT_EQ(pin.size(), 6);
    EXPECT_EQ(pin.view(), "123456");
}

TEST(FixedStringTest, iBeaconUUIDType) {
    // Ada: type iBeacon_UUID is array (1 .. 32) of Hex_Character
    using iBeacon_UUID = FixedString<32, HexCharValidator>;

    constexpr iBeacon_UUID beacon{"74278BDA00014000800000805F9B34FB"};
    EXPECT_EQ(beacon.size(), 32);
    EXPECT_EQ(beacon.view(), "74278BDA00014000800000805F9B34FB");
}

TEST(FixedStringTest, VersionType) {
    // Ada: type Version_Type is array (1 .. 4) of Hex_Character
    using Version_Type = FixedString<4, HexCharValidator>;

    constexpr Version_Type version{"0001"};
    EXPECT_EQ(version.size(), 4);
    EXPECT_EQ(version.view(), "0001");
}

TEST(FixedStringTest, HandleType) {
    // Ada: type Handle_Type is array (1 .. 4) of Hex_Character
    using Handle_Type = FixedString<4, HexCharValidator>;

    constexpr Handle_Type handle{"0012"};
    EXPECT_EQ(handle.size(), 4);
    EXPECT_EQ(handle.view(), "0012");
}

TEST(FixedStringTest, MeasuredPowerType) {
    // Ada: type Measured_Power is array (1 .. 2) of Hex_Character
    using Measured_Power = FixedString<2, HexCharValidator>;

    constexpr Measured_Power power{"C8"};
    EXPECT_EQ(power.size(), 2);
    EXPECT_EQ(power.view(), "C8");
}

TEST(FixedStringTest, PIONumbersType) {
    // Ada: type PIO_Numbers is array (1 .. 3) of Hex_Character
    using PIO_Numbers = FixedString<3, HexCharValidator>;

    constexpr PIO_Numbers pio{"3FF"};
    EXPECT_EQ(pio.size(), 3);
    EXPECT_EQ(pio.view(), "3FF");
}

TEST(FixedStringTest, WorkIntervalType) {
    // Ada: type Work_Interval is array (1 .. 2) of Digit_Character
    using Work_Interval = FixedString<2, DigitCharValidator>;

    constexpr Work_Interval interval{"05"};
    EXPECT_EQ(interval.size(), 2);
    EXPECT_EQ(interval.view(), "05");
}

TEST(FixedStringTest, ConnectTimeoutType) {
    // Ada: type Connect_Timeout is array (1 .. 6) of Digit_Character
    using Connect_Timeout = FixedString<6, DigitCharValidator>;

    constexpr Connect_Timeout timeout{"001000"};
    EXPECT_EQ(timeout.size(), 6);
    EXPECT_EQ(timeout.view(), "001000");
}

TEST(FixedStringTest, AdvertisingFLAGType) {
    // Ada: type Advertising_FLAG is array (1 .. 2) of Hex_Character
    using Advertising_FLAG = FixedString<2, HexCharValidator>;

    constexpr Advertising_FLAG flag{"06"};
    EXPECT_EQ(flag.size(), 2);
    EXPECT_EQ(flag.view(), "06");
}

TEST(FixedStringTest, AdvertisementDataType) {
    // Ada: type Advertisement_Data is array (1 .. 12) of Hex_Character
    using Advertisement_Data = FixedString<12, HexCharValidator>;

    constexpr Advertisement_Data data{"020106030302"};
    EXPECT_EQ(data.size(), 12);
    EXPECT_EQ(data.view(), "020106030302");
}

TEST(FixedStringTest, CharacteristicType) {
    // Ada: type Characteristic_Type is array (1 .. 4) of Hex_Character
    using Characteristic_Type = FixedString<4, HexCharValidator>;

    constexpr Characteristic_Type characteristic{"FFE1"};
    EXPECT_EQ(characteristic.size(), 4);
    EXPECT_EQ(characteristic.view(), "FFE1");
}

//==============================================================================
// STL Algorithm Compatibility Tests
//==============================================================================

TEST(FixedStringTest, StdFindAlgorithm) {
    FixedString<12, HexCharValidator> mac{"B49A4C123456"};

    auto it = std::find(mac.begin(), mac.end(), '4');
    EXPECT_NE(it, mac.end());
    EXPECT_EQ(*it, '4');
    EXPECT_EQ(it - mac.begin(), 1);  // Second character
}

TEST(FixedStringTest, StdCountAlgorithm) {
    FixedString<12, HexCharValidator> mac{"B49A4C123456"};

    auto count = std::count(mac.begin(), mac.end(), '4');
    EXPECT_EQ(count, 3);  // '4' appears three times (positions 1, 4, 9)
}

TEST(FixedStringTest, StdAllOfAlgorithm) {
    FixedString<4, DigitCharValidator> digits{"1234"};

    bool all_digits = std::all_of(digits.begin(), digits.end(),
                                   [](char c) { return c >= '0' && c <= '9'; });
    EXPECT_TRUE(all_digits);
}
