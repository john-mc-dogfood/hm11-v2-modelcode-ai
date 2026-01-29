/**
 * @file test_fixed_string.cpp
 * @brief Comprehensive unit tests for FixedString template and character
 * validators.
 *
 * Tests cover:
 * - Character validators (HexCharValidator, DigitCharValidator)
 * - Construction from string literals (compile-time validation)
 * - Construction from runtime strings
 * - Construction from arrays
 * - Array-like interface (operator[], size, data, iterators)
 * - Comparison operators
 * - constexpr behavior
 * - String view conversion
 */

#include "hm11/types/fixed_string.hpp"
#include <gtest/gtest.h>
#include <string>

using namespace hm11;

// =============================================================================
// Character Validator Tests
// =============================================================================

TEST(HexCharValidator, ValidatesHexDigits) {
  // Valid hex digits
  EXPECT_TRUE(HexCharValidator::is_valid('0'));
  EXPECT_TRUE(HexCharValidator::is_valid('1'));
  EXPECT_TRUE(HexCharValidator::is_valid('5'));
  EXPECT_TRUE(HexCharValidator::is_valid('9'));
  EXPECT_TRUE(HexCharValidator::is_valid('A'));
  EXPECT_TRUE(HexCharValidator::is_valid('B'));
  EXPECT_TRUE(HexCharValidator::is_valid('F'));
}

TEST(HexCharValidator, RejectsInvalidCharacters) {
  // Lowercase hex letters not valid (Ada uses uppercase only)
  EXPECT_FALSE(HexCharValidator::is_valid('a'));
  EXPECT_FALSE(HexCharValidator::is_valid('f'));

  // Non-hex characters
  EXPECT_FALSE(HexCharValidator::is_valid('G'));
  EXPECT_FALSE(HexCharValidator::is_valid('Z'));
  EXPECT_FALSE(HexCharValidator::is_valid(' '));
  EXPECT_FALSE(HexCharValidator::is_valid('-'));
  EXPECT_FALSE(HexCharValidator::is_valid(':'));
}

TEST(HexCharValidator, IsConstexpr) {
  // Verify that is_valid is constexpr
  constexpr bool VALID_ZERO = HexCharValidator::is_valid('0');
  constexpr bool VALID_A = HexCharValidator::is_valid('A');
  constexpr bool INVALID_G = HexCharValidator::is_valid('G');

  EXPECT_TRUE(VALID_ZERO);
  EXPECT_TRUE(VALID_A);
  EXPECT_FALSE(INVALID_G);
}

TEST(DigitCharValidator, ValidatesDecimalDigits) {
  // Valid decimal digits
  EXPECT_TRUE(DigitCharValidator::is_valid('0'));
  EXPECT_TRUE(DigitCharValidator::is_valid('1'));
  EXPECT_TRUE(DigitCharValidator::is_valid('5'));
  EXPECT_TRUE(DigitCharValidator::is_valid('9'));
}

TEST(DigitCharValidator, RejectsInvalidCharacters) {
  // Hex letters not valid for decimal digits
  EXPECT_FALSE(DigitCharValidator::is_valid('A'));
  EXPECT_FALSE(DigitCharValidator::is_valid('F'));

  // Other characters
  EXPECT_FALSE(DigitCharValidator::is_valid('a'));
  EXPECT_FALSE(DigitCharValidator::is_valid(' '));
  EXPECT_FALSE(DigitCharValidator::is_valid('-'));
}

TEST(DigitCharValidator, IsConstexpr) {
  // Verify that is_valid is constexpr
  constexpr bool VALID_ZERO = DigitCharValidator::is_valid('0');
  constexpr bool VALID_NINE = DigitCharValidator::is_valid('9');
  constexpr bool INVALID_A = DigitCharValidator::is_valid('A');

  EXPECT_TRUE(VALID_ZERO);
  EXPECT_TRUE(VALID_NINE);
  EXPECT_FALSE(INVALID_A);
}

// =============================================================================
// FixedString Construction Tests
// =============================================================================

TEST(FixedString, DefaultConstructorCreatesZeroFilledString) {
  FixedString<6, DigitCharValidator> str;

  EXPECT_EQ(str.size(), 6);
  for (std::size_t i = 0; i < str.size(); ++i) {
    EXPECT_EQ(str[i], '0');
  }
}

TEST(FixedString, ConstructFromStringLiteral) {
  // MAC Address (12 hex chars)
  constexpr FixedString<12, HexCharValidator> mac{"B4994C112233"};
  EXPECT_EQ(mac.size(), 12);
  EXPECT_EQ(mac[0], 'B');
  EXPECT_EQ(mac[11], '3');
}

TEST(FixedString, ConstructFromStringLiteralCompileTime) {
  // Verify compile-time construction
  constexpr FixedString<6, DigitCharValidator> pin{"123456"};
  static_assert(pin.size() == 6, "Size should be 6");
  EXPECT_EQ(pin[0], '1');
  EXPECT_EQ(pin[5], '6');
}

TEST(FixedString, ConstructFromRuntimeString) {
  std::string mac_str = "AABBCCDDEEFF";
  FixedString<12, HexCharValidator> mac(mac_str.c_str());

  EXPECT_EQ(mac.size(), 12);
  EXPECT_EQ(mac[0], 'A');
  EXPECT_EQ(mac[11], 'F');
}

TEST(FixedString, ConstructFromArray) {
  std::array<char, 4> uuid_arr = {'1', '2', '3', '4'};
  FixedString<4, HexCharValidator> uuid(uuid_arr);

  EXPECT_EQ(uuid.size(), 4);
  EXPECT_EQ(uuid[0], '1');
  EXPECT_EQ(uuid[3], '4');
}

// =============================================================================
// FixedString Array-Like Interface Tests
// =============================================================================

TEST(FixedString, OperatorBracketAccessesCharacters) {
  constexpr FixedString<4, HexCharValidator> uuid{"ABCD"};

  EXPECT_EQ(uuid[0], 'A');
  EXPECT_EQ(uuid[1], 'B');
  EXPECT_EQ(uuid[2], 'C');
  EXPECT_EQ(uuid[3], 'D');
}

TEST(FixedString, SizeReturnsCorrectLength) {
  FixedString<12, HexCharValidator> mac{"B4994C112233"};
  EXPECT_EQ(mac.size(), 12);

  FixedString<6, DigitCharValidator> pin{"123456"};
  EXPECT_EQ(pin.size(), 6);
}

TEST(FixedString, DataReturnsPointerToInternalArray) {
  constexpr FixedString<4, HexCharValidator> uuid{"ABCD"};
  const char *ptr = uuid.data();

  EXPECT_NE(ptr, nullptr);
  EXPECT_EQ(ptr[0], 'A');
  EXPECT_EQ(ptr[3], 'D');
}

TEST(FixedString, BeginEndSupportRangeBasedFor) {
  constexpr FixedString<4, HexCharValidator> uuid{"ABCD"};

  std::string collected;
  for (char chr : uuid) {
    collected += chr;
  }

  EXPECT_EQ(collected, "ABCD");
}

TEST(FixedString, IteratorsWorkWithSTLAlgorithms) {
  constexpr FixedString<4, DigitCharValidator> digits{"1234"};

  // Use std::find
  auto iter = std::find(digits.begin(), digits.end(), '3');
  EXPECT_NE(iter, digits.end());
  EXPECT_EQ(*iter, '3');

  // Use std::count
  FixedString<6, DigitCharValidator> pin{"111222"};
  auto count_ones = std::count(pin.begin(), pin.end(), '1');
  EXPECT_EQ(count_ones, 3);
}

TEST(FixedString, ToStringViewReturnsCorrectView) {
  constexpr FixedString<12, HexCharValidator> mac{"B4994C112233"};
  std::string_view view = mac.to_string_view();

  EXPECT_EQ(view.size(), 12);
  EXPECT_EQ(view, "B4994C112233");
  EXPECT_TRUE(view.starts_with("B499"));
  EXPECT_TRUE(view.ends_with("2233"));
}

// =============================================================================
// FixedString Comparison Operator Tests
// =============================================================================

TEST(FixedString, EqualityOperator) {
  constexpr FixedString<4, HexCharValidator> uuid1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid2{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid3{"EF01"};

  EXPECT_TRUE(uuid1 == uuid2);
  EXPECT_FALSE(uuid1 == uuid3);
}

TEST(FixedString, InequalityOperator) {
  constexpr FixedString<4, HexCharValidator> uuid1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid2{"EF01"};

  EXPECT_TRUE(uuid1 != uuid2);
  EXPECT_FALSE(uuid1 != uuid1);
}

TEST(FixedString, LessThanOperator) {
  constexpr FixedString<4, HexCharValidator> uuid1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid2{"EF01"};

  EXPECT_TRUE(uuid1 < uuid2);
  EXPECT_FALSE(uuid2 < uuid1);
  EXPECT_FALSE(uuid1 < uuid1);
}

TEST(FixedString, LessThanOrEqualOperator) {
  constexpr FixedString<4, HexCharValidator> uuid1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid2{"EF01"};
  constexpr FixedString<4, HexCharValidator> uuid3{"ABCD"};

  EXPECT_TRUE(uuid1 <= uuid2);
  EXPECT_TRUE(uuid1 <= uuid3);
  EXPECT_FALSE(uuid2 <= uuid1);
}

TEST(FixedString, GreaterThanOperator) {
  constexpr FixedString<4, HexCharValidator> uuid1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid2{"EF01"};

  EXPECT_TRUE(uuid2 > uuid1);
  EXPECT_FALSE(uuid1 > uuid2);
  EXPECT_FALSE(uuid1 > uuid1);
}

TEST(FixedString, GreaterThanOrEqualOperator) {
  constexpr FixedString<4, HexCharValidator> uuid1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> uuid2{"EF01"};
  constexpr FixedString<4, HexCharValidator> uuid3{"ABCD"};

  EXPECT_TRUE(uuid2 >= uuid1);
  EXPECT_TRUE(uuid1 >= uuid3);
  EXPECT_FALSE(uuid1 >= uuid2);
}

TEST(FixedString, ComparisonsAreLexicographic) {
  constexpr FixedString<4, DigitCharValidator> num1{"1234"};
  constexpr FixedString<4, DigitCharValidator> num2{"1235"};
  constexpr FixedString<4, DigitCharValidator> num3{"2000"};

  EXPECT_TRUE(num1 < num2);
  EXPECT_TRUE(num2 < num3);
  EXPECT_TRUE(num1 < num3);
}

// =============================================================================
// Constexpr Behavior Tests
// =============================================================================

TEST(FixedString, ConstexprConstruction) {
  // Verify that FixedString can be constructed at compile time
  constexpr FixedString<6, DigitCharValidator> PIN{"123456"};
  static_assert(PIN.size() == 6, "Size should be 6");
  EXPECT_EQ(PIN[0], '1');
}

TEST(FixedString, ConstexprComparisons) {
  constexpr FixedString<4, HexCharValidator> UUID1{"ABCD"};
  constexpr FixedString<4, HexCharValidator> UUID2{"ABCD"};
  constexpr FixedString<4, HexCharValidator> UUID3{"EF01"};

  static_assert(UUID1 == UUID2, "Should be equal");
  static_assert(UUID1 != UUID3, "Should not be equal");
  static_assert(UUID1 < UUID3, "Should be less than");

  EXPECT_TRUE(UUID1 == UUID2);
}

TEST(FixedString, ConstexprDataAccess) {
  constexpr FixedString<4, HexCharValidator> UUID{"ABCD"};
  constexpr char FIRST = UUID[0];
  constexpr std::size_t SIZE = UUID.size();

  static_assert(FIRST == 'A', "First character should be A");
  static_assert(SIZE == 4, "Size should be 4");

  EXPECT_EQ(FIRST, 'A');
  EXPECT_EQ(SIZE, 4);
}

// =============================================================================
// Ada Type Mapping Tests (Practical Examples)
// =============================================================================

TEST(FixedString, MACAddressType) {
  // Ada: type MAC_Address is array (1 .. 12) of Hex_Character;
  using MAC_Address = FixedString<12, HexCharValidator>;

  constexpr MAC_Address MAC{"B4994C112233"};
  EXPECT_EQ(MAC.size(), 12);
  EXPECT_EQ(MAC.to_string_view(), "B4994C112233");
}

TEST(FixedString, UUIDType) {
  // Ada: type UUID is array (1 .. 4) of Hex_Character;
  using UUID = FixedString<4, HexCharValidator>;

  constexpr UUID SERVICE_UUID{"180A"};
  EXPECT_EQ(SERVICE_UUID.size(), 4);
  EXPECT_EQ(SERVICE_UUID.to_string_view(), "180A");
}

TEST(FixedString, PINType) {
  // Ada: type PIN_Type is array (1 .. 6) of Digit_Character;
  using PIN_Type = FixedString<6, DigitCharValidator>;

  constexpr PIN_Type PIN{"123456"};
  EXPECT_EQ(PIN.size(), 6);
  EXPECT_EQ(PIN.to_string_view(), "123456");
}

TEST(FixedString, iBeaconUUIDType) {
  // Ada: type iBeacon_UUID is array (1 .. 32) of Hex_Character;
  using iBeacon_UUID = FixedString<32, HexCharValidator>;

  constexpr iBeacon_UUID BEACON_UUID{"E2C56DB5DFFB48D2B060D0F5A71096E0"};
  EXPECT_EQ(BEACON_UUID.size(), 32);
}

TEST(FixedString, HandleType) {
  // Ada: type Handle_Type is array (1 .. 4) of Hex_Character;
  using Handle_Type = FixedString<4, HexCharValidator>;

  constexpr Handle_Type HANDLE{"001C"};
  EXPECT_EQ(HANDLE.size(), 4);
  EXPECT_EQ(HANDLE.to_string_view(), "001C");
}

TEST(FixedString, MeasuredPowerType) {
  // Ada: type Measured_Power is array (1 .. 2) of Hex_Character;
  using Measured_Power = FixedString<2, HexCharValidator>;

  constexpr Measured_Power POWER{"C5"};
  EXPECT_EQ(POWER.size(), 2);
  EXPECT_EQ(POWER.to_string_view(), "C5");
}

TEST(FixedString, PIONumbersType) {
  // Ada: type PIO_Numbers is array (1 .. 3) of Hex_Character;
  using PIO_Numbers = FixedString<3, HexCharValidator>;

  constexpr PIO_Numbers PIO{"1FF"};
  EXPECT_EQ(PIO.size(), 3);
  EXPECT_EQ(PIO.to_string_view(), "1FF");
}

TEST(FixedString, WorkIntervalType) {
  // Ada: type Work_Interval is array (1 .. 2) of Digit_Character;
  using Work_Interval = FixedString<2, DigitCharValidator>;

  constexpr Work_Interval INTERVAL{"30"};
  EXPECT_EQ(INTERVAL.size(), 2);
  EXPECT_EQ(INTERVAL.to_string_view(), "30");
}

TEST(FixedString, ConnectTimeoutType) {
  // Ada: type Connect_Timeout is array (1 .. 6) of Digit_Character;
  using Connect_Timeout = FixedString<6, DigitCharValidator>;

  constexpr Connect_Timeout TIMEOUT{"120000"};
  EXPECT_EQ(TIMEOUT.size(), 6);
  EXPECT_EQ(TIMEOUT.to_string_view(), "120000");
}

TEST(FixedString, AdvertisingFLAGType) {
  // Ada: type Advertising_FLAG is array (1 .. 2) of Hex_Character;
  using Advertising_FLAG = FixedString<2, HexCharValidator>;

  constexpr Advertising_FLAG FLAG{"06"};
  EXPECT_EQ(FLAG.size(), 2);
  EXPECT_EQ(FLAG.to_string_view(), "06");
}

TEST(FixedString, AdvertisingTemperatureType) {
  // Ada: type Advertising_Temperature_Type is array (1 .. 2) of Hex_Character;
  using Advertising_Temperature_Type = FixedString<2, HexCharValidator>;

  constexpr Advertising_Temperature_Type TEMP{"19"};
  EXPECT_EQ(TEMP.size(), 2);
  EXPECT_EQ(TEMP.to_string_view(), "19");
}

TEST(FixedString, AdvertisementDataType) {
  // Ada: type Advertisement_Data is array (1 .. 12) of Hex_Character;
  using Advertisement_Data = FixedString<12, HexCharValidator>;

  constexpr Advertisement_Data AD_DATA{"0201061AFF00"};
  EXPECT_EQ(AD_DATA.size(), 12);
  EXPECT_EQ(AD_DATA.to_string_view(), "0201061AFF00");
}
