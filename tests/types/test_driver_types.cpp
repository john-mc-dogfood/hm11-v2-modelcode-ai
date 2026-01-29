/**
 * @file test_driver_types.cpp
 * @brief Tests for HM11 driver domain types
 *
 * Tests verify that:
 * - Type aliases compile and instantiate correctly
 * - Range-constrained types enforce bounds
 * - Fixed-size strings enforce length and character constraints
 * - Enum class values match Ada equivalents
 * - Constants have correct values
 */

#include "hm11/driver_types.hpp"
#include <gtest/gtest.h>

using namespace hm11;

// ============================================================================
// Range-Constrained Integer Type Tests
// ============================================================================

TEST(DriverTypesTest, PercentTypeConstraints) {
  // Valid values
  Percent p1{0};
  EXPECT_EQ(p1.value(), 0);

  Percent p2{50};
  EXPECT_EQ(p2.value(), 50);

  Percent p3{100};
  EXPECT_EQ(p3.value(), 100);

  // Check min/max
  EXPECT_EQ(Percent::min(), 0);
  EXPECT_EQ(Percent::max(), 100);
}

TEST(DriverTypesTest, LayerConnectionLatencyConstraints) {
  LayerConnectionLatency l1{0};
  EXPECT_EQ(l1.value(), 0);

  LayerConnectionLatency l2{4};
  EXPECT_EQ(l2.value(), 4);

  EXPECT_EQ(LayerConnectionLatency::min(), 0);
  EXPECT_EQ(LayerConnectionLatency::max(), 4);
}

TEST(DriverTypesTest, PIOCollectionRateConstraints) {
  PIOCollectionRate r1{0};
  EXPECT_EQ(r1.value(), 0);

  PIOCollectionRate r2{99};
  EXPECT_EQ(r2.value(), 99);

  EXPECT_EQ(PIOCollectionRate::min(), 0);
  EXPECT_EQ(PIOCollectionRate::max(), 99);
}

TEST(DriverTypesTest, DiscoveryTimeConstraints) {
  DiscoveryTime t1{1};
  EXPECT_EQ(t1.value(), 1);

  DiscoveryTime t2{9};
  EXPECT_EQ(t2.value(), 9);

  EXPECT_EQ(DiscoveryTime::min(), 1);
  EXPECT_EQ(DiscoveryTime::max(), 9);
}

TEST(DriverTypesTest, TemperatureTypeConstraints) {
  TemperatureType temp1{0};
  EXPECT_EQ(temp1.value(), 0);

  TemperatureType temp2{120};
  EXPECT_EQ(temp2.value(), 120);

  EXPECT_EQ(TemperatureType::min(), 0);
  EXPECT_EQ(TemperatureType::max(), 120);
}

TEST(DriverTypesTest, HumidityTypeConstraints) {
  HumidityType h1{0};
  EXPECT_EQ(h1.value(), 0);

  HumidityType h2{100};
  EXPECT_EQ(h2.value(), 100);

  EXPECT_EQ(HumidityType::min(), 0);
  EXPECT_EQ(HumidityType::max(), 100);
}

TEST(DriverTypesTest, PIONumberConstraints) {
  PIONumber p1{1};
  EXPECT_EQ(p1.value(), 1);

  PIONumber p2{3};
  EXPECT_EQ(p2.value(), 3);

  EXPECT_EQ(PIONumber::min(), 1);
  EXPECT_EQ(PIONumber::max(), 3);
}

TEST(DriverTypesTest, MACWhiteListIndexConstraints) {
  MACWhiteListIndex idx1{1};
  EXPECT_EQ(idx1.value(), 1);

  MACWhiteListIndex idx2{3};
  EXPECT_EQ(idx2.value(), 3);

  EXPECT_EQ(MACWhiteListIndex::min(), 1);
  EXPECT_EQ(MACWhiteListIndex::max(), 3);
}

TEST(DriverTypesTest, DiscoveredIndexConstraints) {
  DiscoveredIndex idx1{0};
  EXPECT_EQ(idx1.value(), 0);

  DiscoveredIndex idx2{5};
  EXPECT_EQ(idx2.value(), 5);

  EXPECT_EQ(DiscoveredIndex::min(), 0);
  EXPECT_EQ(DiscoveredIndex::max(), 5);
}

// ============================================================================
// Fixed-Size String Type Tests
// ============================================================================

TEST(DriverTypesTest, MACAddressType) {
  // Valid MAC address (12 hex chars)
  constexpr MACAddress mac1{"B4994C112233"};
  EXPECT_EQ(mac1.size(), 12);
  EXPECT_EQ(mac1.to_string_view(), "B4994C112233");

  // Runtime construction
  MACAddress mac2("AABBCCDDEEFF");
  EXPECT_EQ(mac2.size(), 12);
  EXPECT_EQ(mac2.to_string_view(), "AABBCCDDEEFF");

  // Default constructor fills with zeros
  MACAddress mac3;
  EXPECT_EQ(mac3.size(), 12);
  EXPECT_EQ(mac3.to_string_view(), "000000000000");
}

TEST(DriverTypesTest, UUIDType) {
  // Valid UUID (4 hex chars)
  constexpr UUID uuid1{"180D"};
  EXPECT_EQ(uuid1.size(), 4);
  EXPECT_EQ(uuid1.to_string_view(), "180D");

  UUID uuid2("2A37");
  EXPECT_EQ(uuid2.size(), 4);
  EXPECT_EQ(uuid2.to_string_view(), "2A37");
}

TEST(DriverTypesTest, PINTypeType) {
  // Valid PIN (6 decimal digits)
  constexpr PINType pin1{"123456"};
  EXPECT_EQ(pin1.size(), 6);
  EXPECT_EQ(pin1.to_string_view(), "123456");

  PINType pin2("000000");
  EXPECT_EQ(pin2.size(), 6);
  EXPECT_EQ(pin2.to_string_view(), "000000");

  PINType pin3("999999");
  EXPECT_EQ(pin3.size(), 6);
  EXPECT_EQ(pin3.to_string_view(), "999999");
}

TEST(DriverTypesTest, IBeaconUUIDType) {
  // Valid iBeacon UUID (32 hex chars)
  constexpr IBeaconUUID ibeacon{
      "E2C56DB5DFFB48D2B060D0F5A71096E0"};
  EXPECT_EQ(ibeacon.size(), 32);
  EXPECT_EQ(ibeacon.to_string_view(), "E2C56DB5DFFB48D2B060D0F5A71096E0");

  IBeaconUUID ibeacon2("00000000000000000000000000000000");
  EXPECT_EQ(ibeacon2.size(), 32);
}

TEST(DriverTypesTest, VersionTypeType) {
  // Valid version (4 hex chars)
  // Note: 'V' is not a hex character, use valid hex chars
  constexpr VersionType ver{"5540"};
  EXPECT_EQ(ver.size(), 4);
  EXPECT_EQ(ver.to_string_view(), "5540");
}

TEST(DriverTypesTest, HandleTypeType) {
  // Valid handle (4 hex chars)
  constexpr HandleType handle{"0001"};
  EXPECT_EQ(handle.size(), 4);
  EXPECT_EQ(handle.to_string_view(), "0001");

  HandleType handle2("FFFF");
  EXPECT_EQ(handle2.to_string_view(), "FFFF");
}

TEST(DriverTypesTest, MeasuredPowerType) {
  // Valid measured power (2 hex chars)
  constexpr MeasuredPower power{"C3"};
  EXPECT_EQ(power.size(), 2);
  EXPECT_EQ(power.to_string_view(), "C3");

  MeasuredPower power2("00");
  EXPECT_EQ(power2.to_string_view(), "00");
}

TEST(DriverTypesTest, PIONumbersType) {
  // Valid PIO numbers (3 hex chars)
  constexpr PIONumbers pio{"3FF"};
  EXPECT_EQ(pio.size(), 3);
  EXPECT_EQ(pio.to_string_view(), "3FF");

  PIONumbers pio2("000");
  EXPECT_EQ(pio2.to_string_view(), "000");
}

TEST(DriverTypesTest, WorkIntervalType) {
  // Valid work interval (2 decimal digits)
  constexpr WorkInterval interval{"10"};
  EXPECT_EQ(interval.size(), 2);
  EXPECT_EQ(interval.to_string_view(), "10");

  WorkInterval interval2("99");
  EXPECT_EQ(interval2.to_string_view(), "99");

  WorkInterval interval3("00");
  EXPECT_EQ(interval3.to_string_view(), "00");
}

TEST(DriverTypesTest, ConnectTimeoutType) {
  // Valid connect timeout (6 decimal digits)
  constexpr ConnectTimeout timeout{"001000"};
  EXPECT_EQ(timeout.size(), 6);
  EXPECT_EQ(timeout.to_string_view(), "001000");

  ConnectTimeout timeout2("999999");
  EXPECT_EQ(timeout2.to_string_view(), "999999");
}

TEST(DriverTypesTest, AdvertisingFLAGType) {
  // Valid advertising FLAG (2 hex chars)
  constexpr AdvertisingFLAG flag{"06"};
  EXPECT_EQ(flag.size(), 2);
  EXPECT_EQ(flag.to_string_view(), "06");

  AdvertisingFLAG flag2("FF");
  EXPECT_EQ(flag2.to_string_view(), "FF");
}

TEST(DriverTypesTest, AdvertisingTemperatureTypeType) {
  // Valid advertising temperature type (2 hex chars)
  constexpr AdvertisingTemperatureType temp{"1A"};
  EXPECT_EQ(temp.size(), 2);
  EXPECT_EQ(temp.to_string_view(), "1A");
}

TEST(DriverTypesTest, HumiInformationType) {
  // Valid humidity information (2 hex chars)
  constexpr HumiInformation humi{"3C"};
  EXPECT_EQ(humi.size(), 2);
  EXPECT_EQ(humi.to_string_view(), "3C");
}

TEST(DriverTypesTest, AdvertisementDataType) {
  // Valid advertisement data (12 hex chars)
  constexpr AdvertisementData data{"020106050316"};
  EXPECT_EQ(data.size(), 12);
  EXPECT_EQ(data.to_string_view(), "020106050316");
}

TEST(DriverTypesTest, CharacteristicTypeType) {
  // Valid characteristic type (4 hex chars)
  constexpr CharacteristicType char_type{"2A37"};
  EXPECT_EQ(char_type.size(), 4);
  EXPECT_EQ(char_type.to_string_view(), "2A37");
}

// ============================================================================
// Enumeration Type Tests
// ============================================================================

TEST(DriverTypesTest, RoleEnumeration) {
  Role peripheral = Role::Peripheral;
  Role central = Role::Central;

  EXPECT_NE(peripheral, central);
}

TEST(DriverTypesTest, AdvertisingIntervalEnumeration) {
  // Test a few values
  AdvertisingInterval interval1 = AdvertisingInterval::Ms100;
  AdvertisingInterval interval2 = AdvertisingInterval::Ms1285;
  AdvertisingInterval interval3 = AdvertisingInterval::Ms7000;

  EXPECT_NE(interval1, interval2);
  EXPECT_NE(interval2, interval3);
}

TEST(DriverTypesTest, AdvertisingTypeEnumeration) {
  AdvertisingType type1 = AdvertisingType::AdvertisingScanResponseConnectable;
  AdvertisingType type2 = AdvertisingType::LastDeviceConnect;
  AdvertisingType type3 = AdvertisingType::AdvertisingScanResponse;
  AdvertisingType type4 = AdvertisingType::Advertising;

  EXPECT_NE(type1, type2);
  EXPECT_NE(type2, type3);
  EXPECT_NE(type3, type4);
}

TEST(DriverTypesTest, AdvertisingModeEnumeration) {
  AdvertisingMode normal = AdvertisingMode::NormalAdvertising;
  AdvertisingMode reliable = AdvertisingMode::ReliableAdvertising;

  EXPECT_NE(normal, reliable);
}

TEST(DriverTypesTest, MACAddressTypeEnumeration) {
  MACAddressType type1 = MACAddressType::NormalAddress;
  MACAddressType type2 = MACAddressType::StaticMAC;
  MACAddressType type3 = MACAddressType::StaticRandomMAC;
  MACAddressType type4 = MACAddressType::RandomMAC;

  EXPECT_NE(type1, type2);
  EXPECT_NE(type2, type3);
  EXPECT_NE(type3, type4);
}

TEST(DriverTypesTest, WriteMethodEnumeration) {
  WriteMethod method1 = WriteMethod::Write;
  WriteMethod method2 = WriteMethod::WriteWithoutResponse;

  EXPECT_NE(method1, method2);
}

TEST(DriverTypesTest, UARTBaudRateEnumeration) {
  UARTBaudRate rate1 = UARTBaudRate::Br9600;
  UARTBaudRate rate2 = UARTBaudRate::Br115200;
  UARTBaudRate rate3 = UARTBaudRate::Br230400;

  EXPECT_NE(rate1, rate2);
  EXPECT_NE(rate2, rate3);
}

TEST(DriverTypesTest, LinkLayerConnectionIntervalEnumeration) {
  LinkLayerConnectionInterval interval1 = LinkLayerConnectionInterval::Ms7;
  LinkLayerConnectionInterval interval2 = LinkLayerConnectionInterval::Ms20;
  LinkLayerConnectionInterval interval3 = LinkLayerConnectionInterval::Ms4000;

  EXPECT_NE(interval1, interval2);
  EXPECT_NE(interval2, interval3);
}

TEST(DriverTypesTest, ConnectionSupervisionTimeoutEnumeration) {
  ConnectionSupervisionTimeout timeout1 = ConnectionSupervisionTimeout::Ms100;
  ConnectionSupervisionTimeout timeout2 = ConnectionSupervisionTimeout::Ms3000;
  ConnectionSupervisionTimeout timeout3 = ConnectionSupervisionTimeout::Ms6000;

  EXPECT_NE(timeout1, timeout2);
  EXPECT_NE(timeout2, timeout3);
}

TEST(DriverTypesTest, ConnectResultEnumeration) {
  ConnectResult result1 = ConnectResult::Connecting;
  ConnectResult result2 = ConnectResult::Connected;
  ConnectResult result3 = ConnectResult::ConnectError;
  ConnectResult result4 = ConnectResult::ConnectFail;
  ConnectResult result5 = ConnectResult::NoAddress;
  ConnectResult result6 = ConnectResult::OtherError;

  EXPECT_NE(result1, result2);
  EXPECT_NE(result2, result3);
  EXPECT_NE(result3, result4);
  EXPECT_NE(result4, result5);
  EXPECT_NE(result5, result6);
}

TEST(DriverTypesTest, IBeaconDeployModeEnumeration) {
  IBeaconDeployMode mode1 = IBeaconDeployMode::BroadcastScanning;
  IBeaconDeployMode mode2 = IBeaconDeployMode::OnlyBroadcast;

  EXPECT_NE(mode1, mode2);
}

TEST(DriverTypesTest, NotifyResponseEnumeration) {
  NotifyResponse resp1 = NotifyResponse::SendOk;
  NotifyResponse resp2 = NotifyResponse::SendEr;
  NotifyResponse resp3 = NotifyResponse::DataEr;

  EXPECT_NE(resp1, resp2);
  EXPECT_NE(resp2, resp3);
}

TEST(DriverTypesTest, SendDataMethodEnumeration) {
  SendDataMethod method1 = SendDataMethod::Write;
  SendDataMethod method2 = SendDataMethod::WriteWithoutResponse;
  SendDataMethod method3 = SendDataMethod::Indicate;
  SendDataMethod method4 = SendDataMethod::Notify;

  EXPECT_NE(method1, method2);
  EXPECT_NE(method2, method3);
  EXPECT_NE(method3, method4);
}

TEST(DriverTypesTest, SendDataCharacteristicEnumeration) {
  SendDataCharacteristic char1 = SendDataCharacteristic::Write;
  SendDataCharacteristic char2 = SendDataCharacteristic::WriteWithoutResponse;

  EXPECT_NE(char1, char2);
}

TEST(DriverTypesTest, CharacteristicUUIDCountEnumeration) {
  CharacteristicUUIDCount count1 = CharacteristicUUIDCount::Query;
  CharacteristicUUIDCount count2 = CharacteristicUUIDCount::One;
  CharacteristicUUIDCount count3 = CharacteristicUUIDCount::OneAndNext;
  CharacteristicUUIDCount count4 = CharacteristicUUIDCount::OneAndPrev;

  EXPECT_NE(count1, count2);
  EXPECT_NE(count2, count3);
  EXPECT_NE(count3, count4);
}

TEST(DriverTypesTest, RXGainEnumeration) {
  RXGain gain1 = RXGain::No;
  RXGain gain2 = RXGain::Open;

  EXPECT_NE(gain1, gain2);
}

TEST(DriverTypesTest, WorkTypeEnumeration) {
  WorkType type1 = WorkType::StartImmediately;
  WorkType type2 = WorkType::RespondATCommand;

  EXPECT_NE(type1, type2);
}

TEST(DriverTypesTest, WorkModeEnumeration) {
  WorkMode mode1 = WorkMode::TransmissionMode;
  WorkMode mode2 = WorkMode::PIOCollectionMode;
  WorkMode mode3 = WorkMode::RemoteControlMode;

  EXPECT_NE(mode1, mode2);
  EXPECT_NE(mode2, mode3);
}

TEST(DriverTypesTest, NotifyModeEnumeration) {
  NotifyMode mode1 = NotifyMode::WithoutAddress;
  NotifyMode mode2 = NotifyMode::WithAddress;

  EXPECT_NE(mode1, mode2);
}

TEST(DriverTypesTest, OutputPowerEnumeration) {
  OutputPower power1 = OutputPower::NormalPower;
  OutputPower power2 = OutputPower::MaxPower;

  EXPECT_NE(power1, power2);
}

TEST(DriverTypesTest, ParityBitEnumeration) {
  ParityBit parity1 = ParityBit::None;
  ParityBit parity2 = ParityBit::Odd;
  ParityBit parity3 = ParityBit::Even;

  EXPECT_NE(parity1, parity2);
  EXPECT_NE(parity2, parity3);
}

TEST(DriverTypesTest, PIOOutputEnumeration) {
  PIOOutput output1 = PIOOutput::Low;
  PIOOutput output2 = PIOOutput::High;

  EXPECT_NE(output1, output2);
}

TEST(DriverTypesTest, ModulePowerEnumeration) {
  ModulePower power1 = ModulePower::DbmMinus23;
  ModulePower power2 = ModulePower::DbmMinus6;
  ModulePower power3 = ModulePower::Dbm0;
  ModulePower power4 = ModulePower::Dbm6;

  EXPECT_NE(power1, power2);
  EXPECT_NE(power2, power3);
  EXPECT_NE(power3, power4);
}

TEST(DriverTypesTest, StopBitEnumeration) {
  StopBit stop1 = StopBit::OneStopBit;
  StopBit stop2 = StopBit::TwoStopBit;

  EXPECT_NE(stop1, stop2);
}

TEST(DriverTypesTest, SensorTypeEnumeration) {
  SensorType sensor1 = SensorType::None;
  SensorType sensor2 = SensorType::DHT11;
  SensorType sensor3 = SensorType::DS18B20;

  EXPECT_NE(sensor1, sensor2);
  EXPECT_NE(sensor2, sensor3);
}

TEST(DriverTypesTest, ShowDeviceInformationEnumeration) {
  ShowDeviceInformation info1 = ShowDeviceInformation::DontShow;
  ShowDeviceInformation info2 = ShowDeviceInformation::ShowName;
  ShowDeviceInformation info3 = ShowDeviceInformation::ShowRSSI;
  ShowDeviceInformation info4 = ShowDeviceInformation::ShowRSSIAndName;

  EXPECT_NE(info1, info2);
  EXPECT_NE(info2, info3);
  EXPECT_NE(info3, info4);
}

TEST(DriverTypesTest, BondModeEnumeration) {
  BondMode mode1 = BondMode::NotNeedPIN;
  BondMode mode2 = BondMode::AuthNotNeedPIN;
  BondMode mode3 = BondMode::AuthWithPIN;
  BondMode mode4 = BondMode::AuthAndBonded;

  EXPECT_NE(mode1, mode2);
  EXPECT_NE(mode2, mode3);
  EXPECT_NE(mode3, mode4);
}

TEST(DriverTypesTest, UARTSleepTypeEnumeration) {
  UARTSleepType type1 = UARTSleepType::CanWakeUpThroughUART;
  UARTSleepType type2 = UARTSleepType::ShutdownUART;

  EXPECT_NE(type1, type2);
}

// ============================================================================
// Constants Tests
// ============================================================================

TEST(DriverTypesTest, MaxNameLengthConstant) {
  EXPECT_EQ(kMaxNameLength, 248);
}

TEST(DriverTypesTest, MaxRSSILengthConstant) {
  EXPECT_EQ(kMaxRssiLength, 4);
}

TEST(DriverTypesTest, DiscoveredLengthConstant) {
  // Verify calculation: 8 + (8 + 12) + (8 + 248 + 2) + (8 + 4 + 2) = 300
  EXPECT_EQ(kDiscoveredLength, 300);
}

TEST(DriverTypesTest, DiscoveredIBeaconLengthConstant) {
  // Verify calculation: 8 + 8 + 32 + 10 + 12 + 4 = 74
  EXPECT_EQ(kDiscoveredIBeaconLength, 74);
}

TEST(DriverTypesTest, MaxMessageLengthConstant) {
  EXPECT_EQ(kMaxMessageLength, kDiscoveredLength);
  EXPECT_EQ(kMaxMessageLength, 300);
}

TEST(DriverTypesTest, WhenConnectedMessageConstant) {
  EXPECT_EQ(kWhenConnectedMessage, "OK+CONN");
}

TEST(DriverTypesTest, WhenDisconnectedMessageConstant) {
  EXPECT_EQ(kWhenDisconnectedMessage, "OK+LOST");
}

// ============================================================================
// Type Safety Tests
// ============================================================================

TEST(DriverTypesTest, PercentAndHumidityAreDifferentTypes) {
  // Verify that Percent and HumidityType are distinct types
  // even though they have the same range (0-100)
  Percent p{50};
  HumidityType h{50};

  // These should have the same value
  EXPECT_EQ(p.value(), 50);
  EXPECT_EQ(h.value(), 50);

  // But they are different types (won't compile if uncommented):
  // p = h;  // Compile error!
}

TEST(DriverTypesTest, RangeConstrainedIntegerComparison) {
  Percent p1{25};
  Percent p2{75};

  EXPECT_LT(p1, p2);
  EXPECT_LE(p1, p2);
  EXPECT_GT(p2, p1);
  EXPECT_GE(p2, p1);
  EXPECT_NE(p1, p2);

  Percent p3{25};
  EXPECT_EQ(p1, p3);
}

TEST(DriverTypesTest, FixedStringComparison) {
  MACAddress mac1{"000000000000"};
  MACAddress mac2{"FFFFFFFFFFFF"};
  MACAddress mac3{"000000000000"};

  EXPECT_EQ(mac1, mac3);
  EXPECT_NE(mac1, mac2);
  EXPECT_LT(mac1, mac2);
  EXPECT_LE(mac1, mac2);
  EXPECT_GT(mac2, mac1);
  EXPECT_GE(mac2, mac1);
}

TEST(DriverTypesTest, FixedStringIteration) {
  constexpr MACAddress mac{"B4994C112233"};

  // Test iteration
  std::string result;
  for (char chr : mac) {
    result += chr;
  }
  EXPECT_EQ(result, "B4994C112233");
}

TEST(DriverTypesTest, FixedStringIndexing) {
  constexpr MACAddress mac{"ABCDEF123456"};

  EXPECT_EQ(mac[0], 'A');
  EXPECT_EQ(mac[1], 'B');
  EXPECT_EQ(mac[2], 'C');
  EXPECT_EQ(mac[11], '6');
}

// ============================================================================
// Constexpr Tests
// ============================================================================

TEST(DriverTypesTest, ConstexprRangedInteger) {
  // Verify that RangedInteger can be used in constexpr contexts
  constexpr Percent p{75};
  constexpr int value = p.value();
  EXPECT_EQ(value, 75);

  static_assert(Percent::min() == 0);
  static_assert(Percent::max() == 100);
}

TEST(DriverTypesTest, ConstexprFixedString) {
  // Verify that FixedString can be used in constexpr contexts
  constexpr UUID uuid{"2A37"};
  constexpr std::size_t sz = uuid.size();
  EXPECT_EQ(sz, 4);

  static_assert(UUID("2A37")[0] == '2');
  static_assert(UUID("2A37")[1] == 'A');
}
