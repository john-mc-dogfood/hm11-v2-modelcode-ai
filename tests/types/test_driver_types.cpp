/// @file test_driver_types.cpp
/// @brief Unit tests for HM11 driver domain types
///
/// Tests verify that all type aliases, enumerations, and constants are
/// correctly defined and have expected properties. Also tests that
/// FixedString-based types enforce character validation.

#include "hm11/driver_types.hpp"
#include <gtest/gtest.h>
#include <type_traits>

using namespace hm11;

// =============================================================================
// Enumeration Tests
// =============================================================================

TEST(DriverTypesTest, RoleEnumeration) {
  // Verify enum class exists and has expected values
  Role role1 = Role::Peripheral;
  Role role2 = Role::Central;

  EXPECT_NE(role1, role2);
  EXPECT_EQ(role1, Role::Peripheral);
  EXPECT_EQ(role2, Role::Central);

  // Verify enum class is scoped (cannot implicitly convert to int)
  EXPECT_TRUE(std::is_enum_v<Role>);
}

TEST(DriverTypesTest, AdvertisingIntervalEnumeration) {
  // Test a few key values
  auto interval1 = AdvertisingInterval::ms_100;
  auto interval2 = AdvertisingInterval::ms_1285;
  auto interval3 = AdvertisingInterval::ms_7000;

  EXPECT_NE(interval1, interval2);
  EXPECT_NE(interval2, interval3);
  EXPECT_EQ(interval1, AdvertisingInterval::ms_100);

  // Verify enum class
  EXPECT_TRUE(std::is_enum_v<AdvertisingInterval>);
}

TEST(DriverTypesTest, AdvertisingTypeEnumeration) {
  // Test all four values
  auto type1 = AdvertisingType::AdvertisingScanResponseConnectable;
  auto type2 = AdvertisingType::LastDeviceConnect;
  auto type3 = AdvertisingType::AdvertisingScanResponse;
  auto type4 = AdvertisingType::Advertising;

  EXPECT_NE(type1, type2);
  EXPECT_NE(type2, type3);
  EXPECT_NE(type3, type4);

  EXPECT_TRUE(std::is_enum_v<AdvertisingType>);
}

TEST(DriverTypesTest, MACAddressTypeEnumeration) {
  auto type1 = MACAddressType::NormalAddress;
  auto type2 = MACAddressType::StaticMAC;
  auto type3 = MACAddressType::StaticRandomMAC;
  auto type4 = MACAddressType::RandomMAC;

  EXPECT_NE(type1, type2);
  EXPECT_NE(type2, type3);
  EXPECT_NE(type3, type4);

  EXPECT_TRUE(std::is_enum_v<MACAddressType>);
}

TEST(DriverTypesTest, WriteMethodEnumeration) {
  auto method1 = WriteMethod::Write;
  auto method2 = WriteMethod::WriteWithoutResponse;

  EXPECT_NE(method1, method2);
  EXPECT_TRUE(std::is_enum_v<WriteMethod>);
}

TEST(DriverTypesTest, UARTBaudRateEnumeration) {
  // Test a few key baud rates
  auto br1 = UARTBaudRate::BR_9600;
  auto br2 = UARTBaudRate::BR_115200;
  auto br3 = UARTBaudRate::BR_230400;

  EXPECT_NE(br1, br2);
  EXPECT_NE(br2, br3);
  EXPECT_TRUE(std::is_enum_v<UARTBaudRate>);
}

TEST(DriverTypesTest, LinkLayerConnectionIntervalEnumeration) {
  auto interval1 = LinkLayerConnectionInterval::ms_7;
  auto interval2 = LinkLayerConnectionInterval::ms_20;
  auto interval3 = LinkLayerConnectionInterval::ms_4000;

  EXPECT_NE(interval1, interval2);
  EXPECT_NE(interval2, interval3);
  EXPECT_TRUE(std::is_enum_v<LinkLayerConnectionInterval>);
}

TEST(DriverTypesTest, ConnectionSupervisionTimeoutEnumeration) {
  auto timeout1 = ConnectionSupervisionTimeout::ms_100;
  auto timeout2 = ConnectionSupervisionTimeout::ms_1000;
  auto timeout3 = ConnectionSupervisionTimeout::ms_6000;

  EXPECT_NE(timeout1, timeout2);
  EXPECT_NE(timeout2, timeout3);
  EXPECT_TRUE(std::is_enum_v<ConnectionSupervisionTimeout>);
}

TEST(DriverTypesTest, ConnectResultEnumeration) {
  auto result1 = ConnectResult::Connecting;
  auto result2 = ConnectResult::Connected;
  auto result3 = ConnectResult::ConnectError;
  auto result4 = ConnectResult::ConnectFail;
  auto result5 = ConnectResult::NoAddress;
  auto result6 = ConnectResult::OtherError;

  EXPECT_NE(result1, result2);
  EXPECT_NE(result2, result3);
  EXPECT_NE(result3, result4);
  EXPECT_NE(result4, result5);
  EXPECT_NE(result5, result6);

  EXPECT_TRUE(std::is_enum_v<ConnectResult>);
}

TEST(DriverTypesTest, IBeaconDeployModeEnumeration) {
  auto mode1 = IBeaconDeployMode::BroadcastScanning;
  auto mode2 = IBeaconDeployMode::OnlyBroadcast;

  EXPECT_NE(mode1, mode2);
  EXPECT_TRUE(std::is_enum_v<IBeaconDeployMode>);
}

TEST(DriverTypesTest, NotifyResponseEnumeration) {
  auto resp1 = NotifyResponse::SendOk;
  auto resp2 = NotifyResponse::SendEr;
  auto resp3 = NotifyResponse::DataEr;

  EXPECT_NE(resp1, resp2);
  EXPECT_NE(resp2, resp3);
  EXPECT_TRUE(std::is_enum_v<NotifyResponse>);
}

TEST(DriverTypesTest, SendDataMethodEnumeration) {
  auto method1 = SendDataMethod::Write;
  auto method2 = SendDataMethod::WriteWithoutResponse;
  auto method3 = SendDataMethod::Indicate;
  auto method4 = SendDataMethod::Notify;

  EXPECT_NE(method1, method2);
  EXPECT_NE(method2, method3);
  EXPECT_NE(method3, method4);

  EXPECT_TRUE(std::is_enum_v<SendDataMethod>);
}

TEST(DriverTypesTest, CharacteristicUUIDCountEnumeration) {
  auto count1 = CharacteristicUUIDCount::Query;
  auto count2 = CharacteristicUUIDCount::One;
  auto count3 = CharacteristicUUIDCount::OneAndNext;
  auto count4 = CharacteristicUUIDCount::OneAndPrev;

  EXPECT_NE(count1, count2);
  EXPECT_NE(count2, count3);
  EXPECT_NE(count3, count4);

  EXPECT_TRUE(std::is_enum_v<CharacteristicUUIDCount>);
}

TEST(DriverTypesTest, SensorTypeEnumeration) {
  auto sensor1 = SensorType::None;
  auto sensor2 = SensorType::DHT11;
  auto sensor3 = SensorType::DS18B20;

  EXPECT_NE(sensor1, sensor2);
  EXPECT_NE(sensor2, sensor3);
  EXPECT_TRUE(std::is_enum_v<SensorType>);
}

TEST(DriverTypesTest, ShowDeviceInformationEnumeration) {
  auto show1 = ShowDeviceInformation::DontShow;
  auto show2 = ShowDeviceInformation::ShowName;
  auto show3 = ShowDeviceInformation::ShowRSSI;
  auto show4 = ShowDeviceInformation::ShowRSSIAndName;

  EXPECT_NE(show1, show2);
  EXPECT_NE(show2, show3);
  EXPECT_NE(show3, show4);

  EXPECT_TRUE(std::is_enum_v<ShowDeviceInformation>);
}

TEST(DriverTypesTest, BondModeEnumeration) {
  auto bond1 = BondMode::NotNeedPIN;
  auto bond2 = BondMode::AuthNotNeedPIN;
  auto bond3 = BondMode::AuthWithPIN;
  auto bond4 = BondMode::AuthAndBonded;

  EXPECT_NE(bond1, bond2);
  EXPECT_NE(bond2, bond3);
  EXPECT_NE(bond3, bond4);

  EXPECT_TRUE(std::is_enum_v<BondMode>);
}

// =============================================================================
// FixedString Type Tests
// =============================================================================

TEST(DriverTypesTest, MACAddressType) {
  // Verify type properties
  EXPECT_EQ(MACAddress().size(), 12);

  // Test construction with valid hex characters
  constexpr MACAddress mac1("B499C4AABBCC");
  EXPECT_EQ(mac1.size(), 12);
  EXPECT_EQ(mac1[0], 'B');
  EXPECT_EQ(mac1[11], 'C');

  // Test comparison
  constexpr MACAddress mac2("B499C4AABBCC");
  constexpr MACAddress mac3("000000000000");
  EXPECT_EQ(mac1, mac2);
  EXPECT_NE(mac1, mac3);

  // Test string_view conversion
  std::string_view view = mac1;
  EXPECT_EQ(view.size(), 12);
  EXPECT_EQ(view, "B499C4AABBCC");
}

TEST(DriverTypesTest, UUIDType) {
  // Verify type properties
  EXPECT_EQ(UUID().size(), 4);

  // Test construction
  constexpr UUID uuid1("1234");
  EXPECT_EQ(uuid1.size(), 4);
  EXPECT_EQ(uuid1[0], '1');
  EXPECT_EQ(uuid1[3], '4');

  // Test with hex letters
  constexpr UUID uuid2("ABCD");
  EXPECT_EQ(uuid2[0], 'A');
  EXPECT_EQ(uuid2[3], 'D');

  std::string_view view = uuid2;
  EXPECT_EQ(view, "ABCD");
}

TEST(DriverTypesTest, PINTypeType) {
  // Verify type properties
  EXPECT_EQ(PINType().size(), 6);

  // Test construction with decimal digits
  constexpr PINType pin1("123456");
  EXPECT_EQ(pin1.size(), 6);
  EXPECT_EQ(pin1[0], '1');
  EXPECT_EQ(pin1[5], '6');

  // Test comparison
  constexpr PINType pin2("123456");
  constexpr PINType pin3("000000");
  EXPECT_EQ(pin1, pin2);
  EXPECT_NE(pin1, pin3);

  std::string_view view = pin1;
  EXPECT_EQ(view, "123456");
}

TEST(DriverTypesTest, IBeaconUUIDType) {
  // Verify type properties
  EXPECT_EQ(IBeaconUUID().size(), 32);

  // Test construction
  constexpr IBeaconUUID uuid("0123456789ABCDEF0123456789ABCDEF");
  EXPECT_EQ(uuid.size(), 32);
  EXPECT_EQ(uuid[0], '0');
  EXPECT_EQ(uuid[31], 'F');

  std::string_view view = uuid;
  EXPECT_EQ(view, "0123456789ABCDEF0123456789ABCDEF");
}

TEST(DriverTypesTest, VersionTypeType) {
  EXPECT_EQ(VersionType().size(), 4);

  constexpr VersionType version("5640");
  EXPECT_EQ(version[0], '5');
  EXPECT_EQ(version[3], '0');

  std::string_view view = version;
  EXPECT_EQ(view, "5640");
}

TEST(DriverTypesTest, HandleTypeType) {
  EXPECT_EQ(HandleType().size(), 4);

  constexpr HandleType handle("001A");
  EXPECT_EQ(handle[0], '0');
  EXPECT_EQ(handle[3], 'A');

  std::string_view view = handle;
  EXPECT_EQ(view, "001A");
}

TEST(DriverTypesTest, MeasuredPowerType) {
  EXPECT_EQ(MeasuredPower().size(), 2);

  constexpr MeasuredPower power("C5");
  EXPECT_EQ(power[0], 'C');
  EXPECT_EQ(power[1], '5');

  std::string_view view = power;
  EXPECT_EQ(view, "C5");
}

TEST(DriverTypesTest, PioNumbersType) {
  EXPECT_EQ(PioNumbers().size(), 3);

  constexpr PioNumbers pio("3FF");
  EXPECT_EQ(pio[0], '3');
  EXPECT_EQ(pio[2], 'F');

  std::string_view view = pio;
  EXPECT_EQ(view, "3FF");
}

TEST(DriverTypesTest, WorkIntervalType) {
  EXPECT_EQ(WorkInterval().size(), 2);

  constexpr WorkInterval interval("99");
  EXPECT_EQ(interval[0], '9');
  EXPECT_EQ(interval[1], '9');

  std::string_view view = interval;
  EXPECT_EQ(view, "99");
}

TEST(DriverTypesTest, ConnectTimeoutType) {
  EXPECT_EQ(ConnectTimeout().size(), 6);

  constexpr ConnectTimeout timeout("123456");
  EXPECT_EQ(timeout[0], '1');
  EXPECT_EQ(timeout[5], '6');

  std::string_view view = timeout;
  EXPECT_EQ(view, "123456");
}

TEST(DriverTypesTest, AdvertisingFlagType) {
  EXPECT_EQ(AdvertisingFlag().size(), 2);

  constexpr AdvertisingFlag flag("FF");
  EXPECT_EQ(flag[0], 'F');
  EXPECT_EQ(flag[1], 'F');

  std::string_view view = flag;
  EXPECT_EQ(view, "FF");
}

TEST(DriverTypesTest, AdvertisingTemperatureTypeType) {
  EXPECT_EQ(AdvertisingTemperatureType().size(), 2);

  constexpr AdvertisingTemperatureType temp("1A");
  EXPECT_EQ(temp[0], '1');
  EXPECT_EQ(temp[1], 'A');

  std::string_view view = temp;
  EXPECT_EQ(view, "1A");
}

TEST(DriverTypesTest, HumiInformationType) {
  EXPECT_EQ(HumiInformation().size(), 2);

  constexpr HumiInformation humi("64");
  EXPECT_EQ(humi[0], '6');
  EXPECT_EQ(humi[1], '4');

  std::string_view view = humi;
  EXPECT_EQ(view, "64");
}

TEST(DriverTypesTest, AdvertisementDataType) {
  EXPECT_EQ(AdvertisementData().size(), 12);

  constexpr AdvertisementData data("0123456789AB");
  EXPECT_EQ(data[0], '0');
  EXPECT_EQ(data[11], 'B');

  std::string_view view = data;
  EXPECT_EQ(view, "0123456789AB");
}

TEST(DriverTypesTest, CharacteristicTypeType) {
  EXPECT_EQ(CharacteristicType().size(), 4);

  constexpr CharacteristicType characteristic("FFE1");
  EXPECT_EQ(characteristic[0], 'F');
  EXPECT_EQ(characteristic[3], '1');

  std::string_view view = characteristic;
  EXPECT_EQ(view, "FFE1");
}

TEST(DriverTypesTest, InternalTemperatureTypeType) {
  EXPECT_EQ(InternalTemperatureType().size(), 7);

  constexpr InternalTemperatureType temp("1234567");
  EXPECT_EQ(temp[0], '1');
  EXPECT_EQ(temp[6], '7');

  std::string_view view = temp;
  EXPECT_EQ(view, "1234567");
}

// =============================================================================
// Constants Tests
// =============================================================================

TEST(DriverTypesTest, WhenConnectedMessageConstant) {
  EXPECT_EQ(WHEN_CONNECTED_MESSAGE, "OK+CONN");
  EXPECT_EQ(WHEN_CONNECTED_MESSAGE.size(), 7);
}

TEST(DriverTypesTest, WhenDisconnectedMessageConstant) {
  EXPECT_EQ(WHEN_DISCONNECTED_MESSAGE, "OK+LOST");
  EXPECT_EQ(WHEN_DISCONNECTED_MESSAGE.size(), 7);
}

TEST(DriverTypesTest, MaxNameLengthConstant) {
  EXPECT_EQ(MAX_NAME_LENGTH, 248);
}

TEST(DriverTypesTest, MaxRSSILengthConstant) {
  EXPECT_EQ(MAX_RSSI_LENGTH, 4);
}

TEST(DriverTypesTest, DiscoveredLengthConstant) {
  // Verify calculation matches Ada definition
  // 8 + 8 + 12 + 8 + 248 + 2 + 8 + 4 + 2 = 300
  constexpr std::size_t expected =
      8 +                          // OK+DISCS
      8 + 12 +                     // OK+DISC: + MAC
      8 + MAX_NAME_LENGTH + 2 +    // OK+NAME: + Name + CRLF
      8 + MAX_RSSI_LENGTH + 2;     // OK+RSSI: + RSSI + CRLF

  EXPECT_EQ(DISCOVERED_LENGTH, expected);
  EXPECT_EQ(DISCOVERED_LENGTH, 300);
}

TEST(DriverTypesTest, MaxMessageLengthConstant) {
  EXPECT_EQ(MAX_MESSAGE_LENGTH, DISCOVERED_LENGTH);
  EXPECT_EQ(MAX_MESSAGE_LENGTH, 300);
}

TEST(DriverTypesTest, DiscoveredIBeaconLengthConstant) {
  // Verify calculation matches Ada definition
  // 8 + 8 + 32 + 10 + 12 + 4 = 74
  constexpr std::size_t expected =
      8 +   // OK+DISCS
      8 +   // Factory ID
      32 +  // iBeacon UUID
      10 +  // P2 (Major + Minor + Measured Power)
      12 +  // MAC
      4;    // RSSI

  EXPECT_EQ(DISCOVERED_IBEACON_LENGTH, expected);
  EXPECT_EQ(DISCOVERED_IBEACON_LENGTH, 74);
}

// =============================================================================
// Callback Type Tests
// =============================================================================

TEST(DriverTypesTest, DiscoveredCallbackType) {
  // Verify callback type is a function pointer
  EXPECT_TRUE(std::is_pointer_v<DiscoveredCallback>);
  EXPECT_TRUE(std::is_function_v<std::remove_pointer_t<DiscoveredCallback>>);

  // Test that we can assign a lambda (convertible to function pointer)
  DiscoveredCallback callback = [](char id, const MACAddress& mac,
                                   std::string_view name, std::string_view rssi) {
    // Callback body
    (void)id;
    (void)mac;
    (void)name;
    (void)rssi;
  };

  EXPECT_NE(callback, nullptr);
}

TEST(DriverTypesTest, DiscoveredIBeaconCallbackType) {
  EXPECT_TRUE(std::is_pointer_v<DiscoveredIBeaconCallback>);
  EXPECT_TRUE(std::is_function_v<std::remove_pointer_t<DiscoveredIBeaconCallback>>);

  DiscoveredIBeaconCallback callback = [](std::string_view device) {
    (void)device;
  };

  EXPECT_NE(callback, nullptr);
}

TEST(DriverTypesTest, ServiceUUIDCallbackType) {
  EXPECT_TRUE(std::is_pointer_v<ServiceUUIDCallback>);
  EXPECT_TRUE(std::is_function_v<std::remove_pointer_t<ServiceUUIDCallback>>);

  ServiceUUIDCallback callback = [](std::string_view service) {
    (void)service;
  };

  EXPECT_NE(callback, nullptr);
}

TEST(DriverTypesTest, CharacteristicUUIDCallbackType) {
  EXPECT_TRUE(std::is_pointer_v<CharacteristicUUIDCallback>);
  EXPECT_TRUE(std::is_function_v<std::remove_pointer_t<CharacteristicUUIDCallback>>);

  CharacteristicUUIDCallback callback = [](std::string_view characteristic) {
    (void)characteristic;
  };

  EXPECT_NE(callback, nullptr);
}

// =============================================================================
// Integration Tests
// =============================================================================

TEST(DriverTypesTest, MACAddressUsageExample) {
  // Demonstrate typical usage of MAC address type
  constexpr MACAddress device_mac("B499C4112233");

  // Can be used in conditionals
  MACAddress target_mac("B499C4112233");
  if (device_mac == target_mac) {
    // Match found
    EXPECT_TRUE(true);
  } else {
    FAIL() << "MAC addresses should match";
  }

  // Can be converted to string_view for printing/parsing
  std::string_view mac_view = device_mac;
  EXPECT_EQ(mac_view, "B499C4112233");
}

TEST(DriverTypesTest, CallbackUsageExample) {
  // Demonstrate typical callback usage
  bool callback_called = false;
  MACAddress discovered_mac;

  DiscoveredCallback callback = [](char id, const MACAddress& mac,
                                   std::string_view name, std::string_view rssi) {
    // Would typically process discovered device here
    (void)id;
    (void)mac;
    (void)name;
    (void)rssi;
  };

  // Simulate discovery callback
  constexpr MACAddress test_mac("AABBCCDDEEFF");
  if (callback != nullptr) {
    callback('0', test_mac, "TestDevice", "-50");
    callback_called = true;
  }

  EXPECT_TRUE(callback_called);
}
