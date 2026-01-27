//==============================================================================
// Unit Tests for HM11 Driver Types
//==============================================================================
// Tests for all driver domain types including enumerations, range-constrained
// integers, fixed-size strings, and protocol constants.
//==============================================================================

#include "hm11/driver_types.hpp"
#include <gtest/gtest.h>
#include <type_traits>

using namespace hm11;

//==============================================================================
// Enumeration Tests
//==============================================================================

TEST(DriverTypesTest, RoleEnumeration) {
    // Verify enum values exist
    Role peripheral = Role::Peripheral;
    Role central = Role::Central;

    EXPECT_EQ(peripheral, Role::Peripheral);
    EXPECT_EQ(central, Role::Central);
    EXPECT_NE(peripheral, central);
}

TEST(DriverTypesTest, AdvertisingIntervalEnumeration) {
    // Verify enum has expected values
    AdvertisingInterval interval = AdvertisingInterval::ms_100;
    EXPECT_EQ(static_cast<std::uint16_t>(interval), 100);

    interval = AdvertisingInterval::ms_7000;
    EXPECT_EQ(static_cast<std::uint16_t>(interval), 7000);
}

TEST(DriverTypesTest, UARTBaudRateEnumeration) {
    // Verify baud rate values
    EXPECT_EQ(static_cast<std::uint32_t>(UARTBaudRate::BR_9600), 9600u);
    EXPECT_EQ(static_cast<std::uint32_t>(UARTBaudRate::BR_115200), 115200u);
    EXPECT_EQ(static_cast<std::uint32_t>(UARTBaudRate::BR_230400), 230400u);
}

TEST(DriverTypesTest, ConnectResultEnumeration) {
    // Verify connection result states
    ConnectResult result = ConnectResult::Connected;
    EXPECT_EQ(result, ConnectResult::Connected);
    EXPECT_NE(result, ConnectResult::Connect_Error);
}

TEST(DriverTypesTest, ModulePowerEnumeration) {
    // Verify power levels with negative values
    EXPECT_EQ(static_cast<std::int8_t>(ModulePower::Dbm_Minus_23), -23);
    EXPECT_EQ(static_cast<std::int8_t>(ModulePower::Dbm_Minus_6), -6);
    EXPECT_EQ(static_cast<std::int8_t>(ModulePower::Dbm_0), 0);
    EXPECT_EQ(static_cast<std::int8_t>(ModulePower::Dbm_6), 6);
}

//==============================================================================
// Range-Constrained Integer Tests
//==============================================================================

TEST(DriverTypesTest, PercentType) {
    // Test valid construction
    Percent p1{0};
    EXPECT_EQ(p1.value(), 0);

    Percent p2{50};
    EXPECT_EQ(p2.value(), 50);

    Percent p3{100};
    EXPECT_EQ(p3.value(), 100);

    // Test default construction (should be min value)
    Percent p_default;
    EXPECT_EQ(p_default.value(), 0);

    // Test min/max constants
    EXPECT_EQ(Percent::min_value, 0);
    EXPECT_EQ(Percent::max_value, 100);
}

TEST(DriverTypesTest, LayerConnectionLatency) {
    // Test valid construction
    LayerConnectionLatency lat{0};
    EXPECT_EQ(lat.value(), 0);

    LayerConnectionLatency lat2{4};
    EXPECT_EQ(lat2.value(), 4);

    // Test range
    EXPECT_EQ(LayerConnectionLatency::min_value, 0);
    EXPECT_EQ(LayerConnectionLatency::max_value, 4);
}

TEST(DriverTypesTest, TemperatureType) {
    // Test valid range (0-120)
    TemperatureType temp{0};
    EXPECT_EQ(temp.value(), 0);

    TemperatureType temp2{25};
    EXPECT_EQ(temp2.value(), 25);

    TemperatureType temp3{120};
    EXPECT_EQ(temp3.value(), 120);

    EXPECT_EQ(TemperatureType::min_value, 0);
    EXPECT_EQ(TemperatureType::max_value, 120);
}

TEST(DriverTypesTest, HumidityType) {
    // Test valid range (0-100)
    HumidityType hum{0};
    EXPECT_EQ(hum.value(), 0);

    HumidityType hum2{60};
    EXPECT_EQ(hum2.value(), 60);

    HumidityType hum3{100};
    EXPECT_EQ(hum3.value(), 100);

    EXPECT_EQ(HumidityType::min_value, 0);
    EXPECT_EQ(HumidityType::max_value, 100);
}

TEST(DriverTypesTest, PIONumber) {
    // Test valid range (1-3)
    PIONumber pio{1};
    EXPECT_EQ(pio.value(), 1);

    PIONumber pio2{2};
    EXPECT_EQ(pio2.value(), 2);

    PIONumber pio3{3};
    EXPECT_EQ(pio3.value(), 3);

    EXPECT_EQ(PIONumber::min_value, 1);
    EXPECT_EQ(PIONumber::max_value, 3);
}

TEST(DriverTypesTest, DiscoveryTime) {
    // Test valid range (1-9)
    DiscoveryTime time{1};
    EXPECT_EQ(time.value(), 1);

    DiscoveryTime time2{5};
    EXPECT_EQ(time2.value(), 5);

    DiscoveryTime time3{9};
    EXPECT_EQ(time3.value(), 9);

    EXPECT_EQ(DiscoveryTime::min_value, 1);
    EXPECT_EQ(DiscoveryTime::max_value, 9);
}

TEST(DriverTypesTest, PIOCollectionRate) {
    // Test valid range (0-99)
    PIOCollectionRate rate{0};
    EXPECT_EQ(rate.value(), 0);

    PIOCollectionRate rate2{50};
    EXPECT_EQ(rate2.value(), 50);

    PIOCollectionRate rate3{99};
    EXPECT_EQ(rate3.value(), 99);

    EXPECT_EQ(PIOCollectionRate::min_value, 0);
    EXPECT_EQ(PIOCollectionRate::max_value, 99);
}

TEST(DriverTypesTest, MACWhiteListIndex) {
    // Test valid range (1-3)
    MACWhiteListIndex idx{1};
    EXPECT_EQ(idx.value(), 1);

    MACWhiteListIndex idx2{3};
    EXPECT_EQ(idx2.value(), 3);

    EXPECT_EQ(MACWhiteListIndex::min_value, 1);
    EXPECT_EQ(MACWhiteListIndex::max_value, 3);
}

TEST(DriverTypesTest, DiscoveredIndex) {
    // Test valid range (0-5)
    DiscoveredIndex idx{0};
    EXPECT_EQ(idx.value(), 0);

    DiscoveredIndex idx2{5};
    EXPECT_EQ(idx2.value(), 5);

    EXPECT_EQ(DiscoveredIndex::min_value, 0);
    EXPECT_EQ(DiscoveredIndex::max_value, 5);
}

TEST(DriverTypesTest, RangedIntegerComparison) {
    // Test comparison operators
    Percent p1{50};
    Percent p2{50};
    Percent p3{75};

    EXPECT_EQ(p1, p2);
    EXPECT_NE(p1, p3);
    EXPECT_LT(p1, p3);
    EXPECT_LE(p1, p2);
    EXPECT_LE(p1, p3);
    EXPECT_GT(p3, p1);
    EXPECT_GE(p3, p1);
    EXPECT_GE(p1, p2);
}

TEST(DriverTypesTest, RangedIntegerArithmetic) {
    // Test arithmetic operations
    Percent p1{30};
    Percent p2{20};

    Percent sum = p1 + p2;
    EXPECT_EQ(sum.value(), 50);

    Percent diff = p1 - p2;
    EXPECT_EQ(diff.value(), 10);
}

TEST(DriverTypesTest, RangedIntegerIncrement) {
    // Test increment/decrement
    Percent p{50};

    ++p;
    EXPECT_EQ(p.value(), 51);

    p++;
    EXPECT_EQ(p.value(), 52);

    --p;
    EXPECT_EQ(p.value(), 51);

    p--;
    EXPECT_EQ(p.value(), 50);
}

TEST(DriverTypesTest, RangedIntegerTypeSafety) {
    // Verify different tag types are incompatible
    Percent p{50};
    HumidityType h{50};

    // These should be different types despite same range
    EXPECT_TRUE((std::is_same_v<decltype(p)::tag_type, detail::PercentTag>));
    EXPECT_TRUE((std::is_same_v<decltype(h)::tag_type, detail::HumidityTag>));
    EXPECT_FALSE((std::is_same_v<decltype(p)::tag_type, decltype(h)::tag_type>));

    // This should not compile (different types):
    // bool same = (p == h); // Compilation error
}

//==============================================================================
// Fixed-Size String Tests
//==============================================================================

TEST(DriverTypesTest, MACAddressType) {
    // Test valid MAC address construction
    constexpr MACAddress mac{"B4994C123456"};
    EXPECT_EQ(mac.size(), 12);
    EXPECT_EQ(mac[0], 'B');
    EXPECT_EQ(mac[11], '6');

    // Test view
    std::string_view view = mac.view();
    EXPECT_EQ(view, "B4994C123456");
    EXPECT_EQ(view.size(), 12);
}

TEST(DriverTypesTest, UUIDType) {
    // Test valid UUID construction (4 hex chars)
    constexpr UUID uuid{"FFE0"};
    EXPECT_EQ(uuid.size(), 4);
    EXPECT_EQ(uuid.view(), "FFE0");
}

TEST(DriverTypesTest, PINType) {
    // Test valid PIN construction (6 digits)
    constexpr PINType pin{"123456"};
    EXPECT_EQ(pin.size(), 6);
    EXPECT_EQ(pin.view(), "123456");

    PINType pin2{"000000"};
    EXPECT_EQ(pin2.view(), "000000");
}

TEST(DriverTypesTest, iBeaconUUIDType) {
    // Test valid iBeacon UUID construction (32 hex chars)
    constexpr iBeaconUUID beacon{"74278BDAB64445208F0C720EAF059935"};
    EXPECT_EQ(beacon.size(), 32);
    EXPECT_EQ(beacon.view(), "74278BDAB64445208F0C720EAF059935");
}

TEST(DriverTypesTest, VersionType) {
    // Test version type (4 hex chars)
    constexpr VersionType version{"0540"};
    EXPECT_EQ(version.size(), 4);
    EXPECT_EQ(version.view(), "0540");
}

TEST(DriverTypesTest, HandleType) {
    // Test GATT handle (4 hex chars)
    constexpr HandleType handle{"002A"};
    EXPECT_EQ(handle.size(), 4);
    EXPECT_EQ(handle.view(), "002A");
}

TEST(DriverTypesTest, MeasuredPower) {
    // Test measured power (2 hex chars)
    constexpr MeasuredPower power{"C5"};
    EXPECT_EQ(power.size(), 2);
    EXPECT_EQ(power.view(), "C5");
}

TEST(DriverTypesTest, PIONumbers) {
    // Test PIO numbers (3 hex chars, 000-3FF)
    constexpr PIONumbers pio{"1A3"};
    EXPECT_EQ(pio.size(), 3);
    EXPECT_EQ(pio.view(), "1A3");

    PIONumbers pio2{"000"};
    EXPECT_EQ(pio2.view(), "000");

    PIONumbers pio3{"3FF"};
    EXPECT_EQ(pio3.view(), "3FF");
}

TEST(DriverTypesTest, WorkInterval) {
    // Test work interval (2 digits)
    constexpr WorkInterval interval{"05"};
    EXPECT_EQ(interval.size(), 2);
    EXPECT_EQ(interval.view(), "05");

    WorkInterval interval2{"99"};
    EXPECT_EQ(interval2.view(), "99");
}

TEST(DriverTypesTest, ConnectTimeout) {
    // Test connection timeout (6 digits)
    constexpr ConnectTimeout timeout{"100000"};
    EXPECT_EQ(timeout.size(), 6);
    EXPECT_EQ(timeout.view(), "100000");
}

TEST(DriverTypesTest, AdvertisingFLAG) {
    // Test advertising flag (2 hex chars)
    constexpr AdvertisingFLAG flag{"06"};
    EXPECT_EQ(flag.size(), 2);
    EXPECT_EQ(flag.view(), "06");
}

TEST(DriverTypesTest, AdvertisingTemperatureType) {
    // Test advertising temperature type (2 hex chars)
    constexpr AdvertisingTemperatureType temp{"1A"};
    EXPECT_EQ(temp.size(), 2);
    EXPECT_EQ(temp.view(), "1A");
}

TEST(DriverTypesTest, HumiInformation) {
    // Test humidity information (2 hex chars)
    constexpr HumiInformation humi{"5F"};
    EXPECT_EQ(humi.size(), 2);
    EXPECT_EQ(humi.view(), "5F");
}

TEST(DriverTypesTest, AdvertisementData) {
    // Test advertisement data (12 hex chars)
    constexpr AdvertisementData data{"0201060AFF4C"};
    EXPECT_EQ(data.size(), 12);
    EXPECT_EQ(data.view(), "0201060AFF4C");
}

TEST(DriverTypesTest, CharacteristicType) {
    // Test characteristic type (4 hex chars)
    constexpr CharacteristicType characteristic{"FFE1"};
    EXPECT_EQ(characteristic.size(), 4);
    EXPECT_EQ(characteristic.view(), "FFE1");
}

TEST(DriverTypesTest, FixedStringComparison) {
    // Test string comparison
    MACAddress mac1{"B4994C123456"};
    MACAddress mac2{"B4994C123456"};
    MACAddress mac3{"AABBCCDDEEFF"};

    EXPECT_EQ(mac1, mac2);
    EXPECT_NE(mac1, mac3);
    EXPECT_LT(mac3, mac1);  // Lexicographic comparison
}

TEST(DriverTypesTest, FixedStringDefaultConstruction) {
    // Test default construction (should initialize to '0')
    MACAddress mac_default;
    EXPECT_EQ(mac_default.view(), "000000000000");

    UUID uuid_default;
    EXPECT_EQ(uuid_default.view(), "0000");

    PINType pin_default;
    EXPECT_EQ(pin_default.view(), "000000");
}

TEST(DriverTypesTest, FixedStringFromStringView) {
    // Test construction from string_view
    std::string_view mac_str = "AABBCCDDEEFF";
    MACAddress mac{mac_str};
    EXPECT_EQ(mac.view(), "AABBCCDDEEFF");

    std::string_view uuid_str = "FFE0";
    UUID uuid{uuid_str};
    EXPECT_EQ(uuid.view(), "FFE0");
}

//==============================================================================
// Protocol Constants Tests
//==============================================================================

TEST(DriverTypesTest, ProtocolConstants) {
    // Test protocol constants
    EXPECT_EQ(MAX_NAME_LENGTH, 248);
    EXPECT_EQ(MAX_RSSI_LENGTH, 4);

    // Test discovered length calculation
    std::size_t expected_length = 8 + 8 + 12 + 8 + 248 + 2 + 8 + 4 + 2;
    EXPECT_EQ(DISCOVERED_LENGTH, expected_length);
    EXPECT_EQ(DISCOVERED_LENGTH, 300);

    // Test iBeacon length
    std::size_t expected_ibeacon_length = 8 + 8 + 32 + 10 + 12 + 4;
    EXPECT_EQ(DISCOVERED_IBEACON_LENGTH, expected_ibeacon_length);
    EXPECT_EQ(DISCOVERED_IBEACON_LENGTH, 74);

    // Test message length
    EXPECT_EQ(MAX_MESSAGE_LENGTH, DISCOVERED_LENGTH);
}

TEST(DriverTypesTest, ProtocolMessages) {
    // Test protocol message constants
    EXPECT_EQ(WHEN_CONNECTED_MESSAGE, "OK+CONN");
    EXPECT_EQ(WHEN_DISCONNECTED_MESSAGE, "OK+LOST");

    // Verify they are compile-time constants
    static_assert(WHEN_CONNECTED_MESSAGE.size() == 7);
    static_assert(WHEN_DISCONNECTED_MESSAGE.size() == 7);
}

//==============================================================================
// Type Properties Tests
//==============================================================================

TEST(DriverTypesTest, EnumerationUnderlyingTypes) {
    // Verify enumeration underlying types
    EXPECT_TRUE((std::is_same_v<std::underlying_type_t<Role>, std::uint8_t>));
    EXPECT_TRUE((std::is_same_v<std::underlying_type_t<AdvertisingInterval>, std::uint16_t>));
    EXPECT_TRUE((std::is_same_v<std::underlying_type_t<UARTBaudRate>, std::uint32_t>));
    EXPECT_TRUE((std::is_same_v<std::underlying_type_t<ModulePower>, std::int8_t>));
}

TEST(DriverTypesTest, RangedIntegerProperties) {
    // Test constexpr properties
    static_assert(Percent::min_value == 0);
    static_assert(Percent::max_value == 100);
    static_assert(TemperatureType::min_value == 0);
    static_assert(TemperatureType::max_value == 120);
    static_assert(PIONumber::min_value == 1);
    static_assert(PIONumber::max_value == 3);
}

TEST(DriverTypesTest, FixedStringProperties) {
    // Test constexpr properties
    static_assert(MACAddress::size() == 12);
    static_assert(UUID::size() == 4);
    static_assert(PINType::size() == 6);
    static_assert(iBeaconUUID::size() == 32);
    static_assert(VersionType::size() == 4);
    static_assert(HandleType::size() == 4);
    static_assert(MeasuredPower::size() == 2);
}

//==============================================================================
// Constexpr Tests
//==============================================================================

TEST(DriverTypesTest, ConstexprMACAddress) {
    // Test compile-time MAC address construction
    constexpr MACAddress mac{"B4994C123456"};
    static_assert(mac.size() == 12);
    static_assert(mac[0] == 'B');
    static_assert(mac[11] == '6');

    // Verify can be used in runtime context
    auto view = mac.view();
    EXPECT_EQ(view.size(), 12);
}

TEST(DriverTypesTest, ConstexprRangedInteger) {
    // Test compile-time ranged integer construction
    constexpr Percent p{50};
    static_assert(p.value() == 50);

    constexpr TemperatureType temp{25};
    static_assert(temp.value() == 25);

    // Test compile-time arithmetic
    constexpr Percent p1{30};
    constexpr Percent p2{20};
    constexpr Percent sum = p1 + p2;
    static_assert(sum.value() == 50);
}

//==============================================================================
// Edge Cases Tests
//==============================================================================

TEST(DriverTypesTest, RangedIntegerBoundaries) {
    // Test boundary values
    Percent min{0};
    Percent max{100};
    EXPECT_EQ(min.value(), 0);
    EXPECT_EQ(max.value(), 100);

    TemperatureType temp_min{0};
    TemperatureType temp_max{120};
    EXPECT_EQ(temp_min.value(), 0);
    EXPECT_EQ(temp_max.value(), 120);
}

TEST(DriverTypesTest, AllEnumerationsHaveExpectedSize) {
    // Verify enum sizes for embedded systems
    EXPECT_LE(sizeof(Role), 1);
    EXPECT_LE(sizeof(AdvertisingType), 1);
    EXPECT_LE(sizeof(WriteMethod), 1);
    EXPECT_LE(sizeof(ConnectResult), 1);
    EXPECT_LE(sizeof(SensorType), 1);
}
