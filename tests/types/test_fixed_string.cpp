/// @file test_fixed_string.cpp
/// @brief Unit tests for FixedString template and character validators
///
/// Tests covering construction, validation, operators, constexpr behavior,
/// and iterator support for FixedString<N, Validator> template.

#include "hm11/types/fixed_string.hpp"
#include <gtest/gtest.h>
#include <algorithm>
#include <sstream>
#include <string>

using namespace hm11;

// Test fixtures for different string types
using MAC_Address = FixedString<12, HexCharValidator>;
using UUID = FixedString<4, HexCharValidator>;
using PIN_Type = FixedString<6, DigitCharValidator>;
using iBeacon_UUID = FixedString<32, HexCharValidator>;

//==============================================================================
// Character Validator Tests
//==============================================================================

TEST(HexCharValidatorTest, ValidatesValidHexDigits) {
  // Test all valid hex digits
  for (char c = '0'; c <= '9'; ++c) {
    EXPECT_TRUE(HexCharValidator::is_valid(c)) << "Digit " << c << " should be valid";
  }
}

TEST(HexCharValidatorTest, ValidatesValidHexUppercase) {
  // Test all valid uppercase hex letters
  for (char c = 'A'; c <= 'F'; ++c) {
    EXPECT_TRUE(HexCharValidator::is_valid(c)) << "Letter " << c << " should be valid";
  }
}

TEST(HexCharValidatorTest, RejectsLowercaseHex) {
  // Lowercase hex letters should be rejected (Ada uses uppercase)
  for (char c = 'a'; c <= 'f'; ++c) {
    EXPECT_FALSE(HexCharValidator::is_valid(c))
        << "Lowercase letter " << c << " should be invalid";
  }
}

TEST(HexCharValidatorTest, RejectsInvalidCharacters) {
  // Test various invalid characters
  EXPECT_FALSE(HexCharValidator::is_valid('/'));  // Before '0'
  EXPECT_FALSE(HexCharValidator::is_valid(':'));  // After '9'
  EXPECT_FALSE(HexCharValidator::is_valid('@'));  // Before 'A'
  EXPECT_FALSE(HexCharValidator::is_valid('G'));  // After 'F'
  EXPECT_FALSE(HexCharValidator::is_valid(' '));
  EXPECT_FALSE(HexCharValidator::is_valid('-'));
  EXPECT_FALSE(HexCharValidator::is_valid('x'));
}

TEST(HexCharValidatorTest, IsConstexpr) {
  // Verify that is_valid can be used in constexpr context
  constexpr bool is_valid_a = HexCharValidator::is_valid('A');
  constexpr bool is_valid_0 = HexCharValidator::is_valid('0');
  constexpr bool is_valid_g = HexCharValidator::is_valid('g');

  EXPECT_TRUE(is_valid_a);
  EXPECT_TRUE(is_valid_0);
  EXPECT_FALSE(is_valid_g);
}

TEST(DigitCharValidatorTest, ValidatesValidDigits) {
  // Test all valid decimal digits
  for (char c = '0'; c <= '9'; ++c) {
    EXPECT_TRUE(DigitCharValidator::is_valid(c))
        << "Digit " << c << " should be valid";
  }
}

TEST(DigitCharValidatorTest, RejectsNonDigits) {
  // Test various invalid characters
  EXPECT_FALSE(DigitCharValidator::is_valid('/'));  // Before '0'
  EXPECT_FALSE(DigitCharValidator::is_valid(':'));  // After '9'
  EXPECT_FALSE(DigitCharValidator::is_valid('A'));
  EXPECT_FALSE(DigitCharValidator::is_valid('a'));
  EXPECT_FALSE(DigitCharValidator::is_valid(' '));
  EXPECT_FALSE(DigitCharValidator::is_valid('-'));
  EXPECT_FALSE(DigitCharValidator::is_valid('.'));
}

TEST(DigitCharValidatorTest, IsConstexpr) {
  // Verify that is_valid can be used in constexpr context
  constexpr bool is_valid_5 = DigitCharValidator::is_valid('5');
  constexpr bool is_valid_a = DigitCharValidator::is_valid('a');

  EXPECT_TRUE(is_valid_5);
  EXPECT_FALSE(is_valid_a);
}

//==============================================================================
// FixedString Construction Tests
//==============================================================================

TEST(FixedStringTest, DefaultConstructor) {
  // Default constructor should initialize all characters to '0'
  PIN_Type pin;

  EXPECT_EQ(pin.size(), 6);
  for (std::size_t i = 0; i < pin.size(); ++i) {
    EXPECT_EQ(pin[i], '0') << "Character at index " << i << " should be '0'";
  }
}

TEST(FixedStringTest, LiteralConstructorHexValid) {
  // Construct from valid hex string literal
  constexpr MAC_Address mac("B499C4AABBCC");

  EXPECT_EQ(mac.size(), 12);
  EXPECT_EQ(mac[0], 'B');
  EXPECT_EQ(mac[1], '4');
  EXPECT_EQ(mac[11], 'C');
}

TEST(FixedStringTest, LiteralConstructorDigitValid) {
  // Construct from valid digit string literal
  constexpr PIN_Type pin("123456");

  EXPECT_EQ(pin.size(), 6);
  EXPECT_EQ(pin[0], '1');
  EXPECT_EQ(pin[5], '6');
}

TEST(FixedStringTest, LiteralConstructorLongString) {
  // Construct from 32-character hex string (iBeacon UUID)
  constexpr iBeacon_UUID uuid("01234567890ABCDEF0123456789ABCDE");

  EXPECT_EQ(uuid.size(), 32);
  EXPECT_EQ(uuid[0], '0');
  EXPECT_EQ(uuid[15], 'E');  // Fixed: Position 15 is 'E' not 'F'
  EXPECT_EQ(uuid[31], 'E');
}

TEST(FixedStringTest, RuntimeConstructorValid) {
  // Construct from runtime const char* with valid characters
  const char* mac_str = "AABBCCDDEEFF";
  MAC_Address mac(mac_str);

  EXPECT_EQ(mac.size(), 12);
  EXPECT_EQ(mac[0], 'A');
  EXPECT_EQ(mac[11], 'F');
}

TEST(FixedStringTest, RuntimeConstructorAllDigits) {
  // Construct PIN from all '0' digits
  const char* pin_str = "000000";
  PIN_Type pin(pin_str);

  EXPECT_EQ(pin.size(), 6);
  for (std::size_t i = 0; i < pin.size(); ++i) {
    EXPECT_EQ(pin[i], '0');
  }
}

//==============================================================================
// FixedString Constexpr Tests
//==============================================================================

TEST(FixedStringTest, ConstexprConstruction) {
  // Verify that construction is constexpr
  constexpr UUID uuid("ABCD");
  constexpr std::size_t size = uuid.size();

  EXPECT_EQ(size, 4);

  // Can use in constexpr context
  constexpr char first_char = uuid[0];
  EXPECT_EQ(first_char, 'A');
}

TEST(FixedStringTest, ConstexprComparison) {
  // Verify that comparisons are constexpr
  constexpr UUID uuid1("ABCD");
  constexpr UUID uuid2("ABCD");
  constexpr UUID uuid3("1234");

  constexpr bool equal = (uuid1 == uuid2);
  constexpr bool not_equal = (uuid1 != uuid3);
  constexpr bool less_than = (uuid3 < uuid1);

  EXPECT_TRUE(equal);
  EXPECT_TRUE(not_equal);
  EXPECT_TRUE(less_than);
}

//==============================================================================
// FixedString Array Access Tests
//==============================================================================

TEST(FixedStringTest, IndexedAccess) {
  MAC_Address mac("B499C4AABBCC");

  // Test reading via []
  EXPECT_EQ(mac[0], 'B');
  EXPECT_EQ(mac[1], '4');
  EXPECT_EQ(mac[11], 'C');

  // Test writing via []
  mac[0] = 'F';
  EXPECT_EQ(mac[0], 'F');
}

TEST(FixedStringTest, DataPointerAccess) {
  MAC_Address mac("AABBCCDDEEFF");

  // Test non-const data()
  char* data = mac.data();
  EXPECT_EQ(data[0], 'A');
  data[0] = 'B';
  EXPECT_EQ(mac[0], 'B');

  // Test const data()
  const MAC_Address& const_mac = mac;
  const char* const_data = const_mac.data();
  EXPECT_EQ(const_data[0], 'B');
}

TEST(FixedStringTest, SizeMethod) {
  MAC_Address mac("AABBCCDDEEFF");
  PIN_Type pin("123456");
  iBeacon_UUID uuid("01234567890ABCDEF0123456789ABCDE");

  EXPECT_EQ(mac.size(), 12);
  EXPECT_EQ(pin.size(), 6);
  EXPECT_EQ(uuid.size(), 32);
}

//==============================================================================
// FixedString Iterator Tests
//==============================================================================

TEST(FixedStringTest, RangeBasedForLoop) {
  MAC_Address mac("AABBCCDDEEFF");

  // Test range-based for loop (requires begin/end)
  std::string result;
  for (char c : mac) {
    result += c;
  }

  EXPECT_EQ(result, "AABBCCDDEEFF");
}

TEST(FixedStringTest, IteratorModification) {
  PIN_Type pin("123456");

  // Modify via iterator
  for (auto it = pin.begin(); it != pin.end(); ++it) {
    *it = '9';
  }

  // Verify all changed to '9'
  for (char c : pin) {
    EXPECT_EQ(c, '9');
  }
}

TEST(FixedStringTest, ConstIterator) {
  constexpr UUID uuid("ABCD");

  // Use const iterators
  std::string result;
  for (auto it = uuid.cbegin(); it != uuid.cend(); ++it) {
    result += *it;
  }

  EXPECT_EQ(result, "ABCD");
}

TEST(FixedStringTest, STLAlgorithm) {
  PIN_Type pin("246813");

  // Use STL algorithm (requires iterators)
  std::sort(pin.begin(), pin.end());

  // Result should be "123468"
  EXPECT_EQ(pin[0], '1');
  EXPECT_EQ(pin[1], '2');
  EXPECT_EQ(pin[2], '3');
  EXPECT_EQ(pin[3], '4');
  EXPECT_EQ(pin[4], '6');
  EXPECT_EQ(pin[5], '8');
}

//==============================================================================
// FixedString Comparison Operator Tests
//==============================================================================

TEST(FixedStringTest, EqualityOperator) {
  UUID uuid1("ABCD");
  UUID uuid2("ABCD");
  UUID uuid3("1234");

  EXPECT_TRUE(uuid1 == uuid2);
  EXPECT_FALSE(uuid1 == uuid3);
}

TEST(FixedStringTest, InequalityOperator) {
  UUID uuid1("ABCD");
  UUID uuid2("ABCD");
  UUID uuid3("1234");

  EXPECT_FALSE(uuid1 != uuid2);
  EXPECT_TRUE(uuid1 != uuid3);
}

TEST(FixedStringTest, LessThanOperator) {
  // Lexicographic comparison: '1' < 'A' (ASCII value)
  UUID uuid1("1234");
  UUID uuid2("ABCD");
  UUID uuid3("1234");

  EXPECT_TRUE(uuid1 < uuid2);
  EXPECT_FALSE(uuid2 < uuid1);
  EXPECT_FALSE(uuid1 < uuid3); // Equal values
}

TEST(FixedStringTest, LessOrEqualOperator) {
  UUID uuid1("1234");
  UUID uuid2("ABCD");
  UUID uuid3("1234");

  EXPECT_TRUE(uuid1 <= uuid2);
  EXPECT_FALSE(uuid2 <= uuid1);
  EXPECT_TRUE(uuid1 <= uuid3); // Equal values
}

TEST(FixedStringTest, GreaterThanOperator) {
  UUID uuid1("1234");
  UUID uuid2("ABCD");
  UUID uuid3("1234");

  EXPECT_FALSE(uuid1 > uuid2);
  EXPECT_TRUE(uuid2 > uuid1);
  EXPECT_FALSE(uuid1 > uuid3); // Equal values
}

TEST(FixedStringTest, GreaterOrEqualOperator) {
  UUID uuid1("1234");
  UUID uuid2("ABCD");
  UUID uuid3("1234");

  EXPECT_FALSE(uuid1 >= uuid2);
  EXPECT_TRUE(uuid2 >= uuid1);
  EXPECT_TRUE(uuid1 >= uuid3); // Equal values
}

TEST(FixedStringTest, LexicographicOrdering) {
  // Test lexicographic comparison with different prefixes
  PIN_Type pin1("123456");
  PIN_Type pin2("123457");
  PIN_Type pin3("123356");

  EXPECT_TRUE(pin1 < pin2);  // Last char differs: '6' < '7'
  EXPECT_TRUE(pin3 < pin1);  // Fourth char differs: '3' < '4'
}

//==============================================================================
// FixedString Conversion Tests
//==============================================================================

TEST(FixedStringTest, ConversionToStringView) {
  MAC_Address mac("AABBCCDDEEFF");

  // Implicit conversion to string_view
  std::string_view view = mac;

  EXPECT_EQ(view.size(), 12);
  EXPECT_EQ(view, "AABBCCDDEEFF");
}

TEST(FixedStringTest, StringViewUsageInFunction) {
  // Test using FixedString where string_view is expected
  auto check_prefix = [](std::string_view sv) {
    return sv.substr(0, 2) == "AA";
  };

  MAC_Address mac("AABBCCDDEEFF");
  EXPECT_TRUE(check_prefix(mac));

  MAC_Address mac2("B499C4AABBCC");
  EXPECT_FALSE(check_prefix(mac2));
}

//==============================================================================
// Type Alias Tests (matching Ada types)
//==============================================================================

TEST(FixedStringTest, MACAddressType) {
  // Test MAC_Address (12 hex characters)
  // Ada: type MAC_Address is array (1 .. 12) of Hex_Character;
  constexpr MAC_Address mac("B499C4123456");

  EXPECT_EQ(mac.size(), 12);
  std::string_view view = mac;
  EXPECT_EQ(view, "B499C4123456");
}

TEST(FixedStringTest, UUIDType) {
  // Test UUID (4 hex characters)
  // Ada: type UUID is array (1 .. 4) of Hex_Character;
  constexpr UUID uuid("FFE1");

  EXPECT_EQ(uuid.size(), 4);
  std::string_view view = uuid;
  EXPECT_EQ(view, "FFE1");
}

TEST(FixedStringTest, PINType) {
  // Test PIN_Type (6 decimal digits)
  // Ada: type PIN_Type is array (1 .. 6) of Digit_Character;
  constexpr PIN_Type pin("123456");

  EXPECT_EQ(pin.size(), 6);
  std::string_view view = pin;
  EXPECT_EQ(view, "123456");
}

TEST(FixedStringTest, iBeaconUUIDType) {
  // Test iBeacon_UUID (32 hex characters)
  // Ada: type iBeacon_UUID is array (1 .. 32) of Hex_Character;
  constexpr iBeacon_UUID uuid("FDA50693A4E24FB1AFCFC6EB07647825");

  EXPECT_EQ(uuid.size(), 32);
  std::string_view view = uuid;
  EXPECT_EQ(view, "FDA50693A4E24FB1AFCFC6EB07647825");
}

//==============================================================================
// Edge Case Tests
//==============================================================================

TEST(FixedStringTest, AllZerosHex) {
  // Test MAC address with all zeros
  MAC_Address mac("000000000000");

  for (std::size_t i = 0; i < mac.size(); ++i) {
    EXPECT_EQ(mac[i], '0');
  }
}

TEST(FixedStringTest, AllFsHex) {
  // Test MAC address with all Fs
  MAC_Address mac("FFFFFFFFFFFF");

  for (std::size_t i = 0; i < mac.size(); ++i) {
    EXPECT_EQ(mac[i], 'F');
  }
}

TEST(FixedStringTest, MixedHexDigits) {
  // Test mixing numeric and alphabetic hex characters
  UUID uuid("A1B2");

  EXPECT_EQ(uuid[0], 'A');
  EXPECT_EQ(uuid[1], '1');
  EXPECT_EQ(uuid[2], 'B');
  EXPECT_EQ(uuid[3], '2');
}

//==============================================================================
// Static Assert Tests (verify compile-time errors)
//==============================================================================

// These tests verify that invalid operations cause compile errors.
// They are commented out but documented for manual verification.

// TEST(FixedStringTest, CompileTimeValidation_WrongLength) {
//   // Should fail to compile: string length (4) doesn't match size (12)
//   // constexpr MAC_Address mac("ABCD");
// }

// TEST(FixedStringTest, CompileTimeValidation_InvalidHexChar) {
//   // Should fail to compile: lowercase 'a' is invalid hex character
//   // constexpr MAC_Address mac("aabbccddeeff");
// }

// TEST(FixedStringTest, CompileTimeValidation_InvalidDigitChar) {
//   // Should fail to compile: 'A' is not a decimal digit
//   // constexpr PIN_Type pin("1234A6");
// }

//==============================================================================
// Copy and Assignment Tests
//==============================================================================

TEST(FixedStringTest, CopyConstruction) {
  MAC_Address mac1("AABBCCDDEEFF");
  MAC_Address mac2(mac1);

  EXPECT_EQ(mac1, mac2);
  // Verify deep copy by modifying mac2
  mac2[0] = 'F';
  EXPECT_NE(mac1[0], mac2[0]);
}

TEST(FixedStringTest, CopyAssignment) {
  MAC_Address mac1("AABBCCDDEEFF");
  MAC_Address mac2("000000000000");

  mac2 = mac1;
  EXPECT_EQ(mac1, mac2);

  // Verify deep copy
  mac2[0] = 'F';
  EXPECT_NE(mac1[0], mac2[0]);
}

//==============================================================================
// Noexcept Tests
//==============================================================================

TEST(FixedStringTest, NoexceptGuarantees) {
  // Verify that key operations are noexcept (required for ISR safety)
  EXPECT_TRUE(noexcept(MAC_Address()));
  EXPECT_TRUE(noexcept(std::declval<MAC_Address>().size()));
  EXPECT_TRUE(noexcept(std::declval<MAC_Address>().data()));
  EXPECT_TRUE(noexcept(std::declval<MAC_Address>()[0]));
  EXPECT_TRUE(noexcept(std::declval<MAC_Address>() ==
                       std::declval<MAC_Address>()));
}
