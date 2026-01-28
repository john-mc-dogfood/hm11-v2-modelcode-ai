/// @file driver_types.hpp
/// @brief HM11 driver domain types - enumerations, strong types, and constants
///
/// This file defines all domain-specific types used by the HM11 BLE driver,
/// including:
/// - Enumerations for BLE configuration (Role, intervals, modes, etc.)
/// - Fixed-size string types (MAC addresses, UUIDs, PINs, handles, etc.)
/// - Range-constrained integer types (percentages, latencies, timeouts, etc.)
/// - Protocol constants (connection messages, buffer sizes, etc.)
///
/// Ada Reference: hm11.ads lines 76-284
///
/// This implements Design Decision #2 (Strong Type System Translation),
/// reducing ~300 lines of Ada type definitions to ~100-120 lines of C++
/// type aliases using RangedInteger and FixedString templates.

#ifndef HM11_DRIVER_TYPES_HPP
#define HM11_DRIVER_TYPES_HPP

#include "hm11/types/fixed_string.hpp"
// #include "hm11/types/ranged_integer.hpp"  // TODO: Uncomment when Task 4 is complete
#include <cstddef>
#include <cstdint>
#include <string_view>

// Forward declaration for RangedInteger template (defined in Task 4)
// This allows type aliases to be defined before the template implementation exists
template<typename T, T Min, T Max, typename Tag>
class RangedInteger;

namespace hm11 {

// =============================================================================
// Enumerations - BLE Configuration Types
// =============================================================================

/// @brief BLE device role
///
/// Determines whether the device operates as a Peripheral (server) or
/// Central (client) in BLE connections.
///
/// Ada Reference: hm11.ads line 76
enum class Role {
  Peripheral, ///< Peripheral role (server, advertises and accepts connections)
  Central     ///< Central role (client, scans and initiates connections)
};

/// @brief Advertising interval timing values
///
/// Defines the time interval between advertising packets. Lower intervals
/// increase power consumption but improve discoverability.
///
/// Ada Reference: hm11.ads lines 81-83
enum class AdvertisingInterval {
  ms_100,  ///< 100 milliseconds
  ms_211,  ///< 211 milliseconds
  ms_252,  ///< 252 milliseconds
  ms_318,  ///< 318 milliseconds
  ms_417,  ///< 417 milliseconds
  ms_546,  ///< 546 milliseconds
  ms_760,  ///< 760 milliseconds
  ms_852,  ///< 852 milliseconds
  ms_1022, ///< 1022 milliseconds
  ms_1285, ///< 1285 milliseconds
  ms_2000, ///< 2000 milliseconds (2 seconds)
  ms_3000, ///< 3000 milliseconds (3 seconds)
  ms_4000, ///< 4000 milliseconds (4 seconds)
  ms_5000, ///< 5000 milliseconds (5 seconds)
  ms_6000, ///< 6000 milliseconds (6 seconds)
  ms_7000  ///< 7000 milliseconds (7 seconds)
};

/// @brief Advertising type/mode configuration
///
/// Controls advertising behavior and connectivity options.
///
/// Ada Reference: hm11.ads lines 85-89
enum class AdvertisingType {
  AdvertisingScanResponseConnectable, ///< Full advertising with scan response and connectable
  LastDeviceConnect,                  ///< Only allow last connected device to reconnect
  AdvertisingScanResponse,            ///< Advertising with scan response, not connectable
  Advertising                         ///< Simple advertising only, not connectable
};

/// @brief Advertising mode - normal or reliable
///
/// Ada Reference: hm11.ads line 94
enum class AdvertisingMode {
  NormalAdvertising,   ///< Normal advertising mode
  ReliableAdvertising  ///< Reliable advertising mode (more robust)
};

/// @brief MAC address type configuration
///
/// Determines how the BLE MAC address is generated or assigned.
///
/// Ada Reference: hm11.ads lines 98-99
enum class MACAddressType {
  NormalAddress,    ///< Normal MAC address
  StaticMAC,        ///< Static MAC address
  StaticRandomMAC,  ///< Static random MAC address
  RandomMAC         ///< Random MAC address
};

/// @brief GATT write method
///
/// Specifies whether write operations require acknowledgment.
///
/// Ada Reference: hm11.ads line 107
enum class WriteMethod {
  Write,                 ///< Write with response (acknowledged)
  WriteWithoutResponse   ///< Write without response (unacknowledged, faster)
};

/// @brief UART baud rate configuration
///
/// Ada Reference: hm11.ads lines 113-115
enum class UARTBaudRate {
  BR_9600,   ///< 9600 baud
  BR_19200,  ///< 19200 baud
  BR_38400,  ///< 38400 baud
  BR_57600,  ///< 57600 baud
  BR_115200, ///< 115200 baud
  BR_4800,   ///< 4800 baud
  BR_2400,   ///< 2400 baud
  BR_1200,   ///< 1200 baud
  BR_230400  ///< 230400 baud
};

/// @brief Link layer connection interval
///
/// Defines the time between connection events. Lower intervals reduce latency
/// but increase power consumption.
///
/// Ada Reference: hm11.ads lines 117-118
enum class LinkLayerConnectionInterval {
  ms_7,    ///< 7.5 milliseconds
  ms_10,   ///< 10 milliseconds
  ms_15,   ///< 15 milliseconds
  ms_20,   ///< 20 milliseconds
  ms_25,   ///< 25 milliseconds
  ms_30,   ///< 30 milliseconds
  ms_35,   ///< 35 milliseconds
  ms_40,   ///< 40 milliseconds
  ms_45,   ///< 45 milliseconds
  ms_4000  ///< 4000 milliseconds (4 seconds)
};

/// @brief Connection supervision timeout values
///
/// Ada Reference: hm11.ads lines 122-123
enum class ConnectionSupervisionTimeout {
  ms_100,  ///< 100 milliseconds
  ms_1000, ///< 1000 milliseconds (1 second)
  ms_2000, ///< 2000 milliseconds (2 seconds)
  ms_3000, ///< 3000 milliseconds (3 seconds)
  ms_4000, ///< 4000 milliseconds (4 seconds)
  ms_5000, ///< 5000 milliseconds (5 seconds)
  ms_6000  ///< 6000 milliseconds (6 seconds)
};

/// @brief Connection attempt result status
///
/// Ada Reference: hm11.ads lines 125-127
enum class ConnectResult {
  Connecting,    ///< Connection in progress
  Connected,     ///< Successfully connected
  ConnectError,  ///< Connection error occurred
  ConnectFail,   ///< Connection failed
  NoAddress,     ///< No address specified
  OtherError     ///< Other unspecified error
};

/// @brief iBeacon deployment mode
///
/// Ada Reference: hm11.ads line 169
enum class IBeaconDeployMode {
  BroadcastScanning, ///< Both broadcast and scanning enabled
  OnlyBroadcast      ///< Only broadcasting, no scanning
};

/// @brief GATT notify operation response
///
/// Ada Reference: hm11.ads lines 191-194
enum class NotifyResponse {
  SendOk,  ///< Send command successful
  SendEr,  ///< Send command error
  DataEr   ///< Characteristic doesn't have notify property
};

/// @brief GATT send data method
///
/// Ada Reference: hm11.ads line 196
enum class SendDataMethod {
  Write,                 ///< Write with response
  WriteWithoutResponse,  ///< Write without response
  Indicate,              ///< Indicate (notification with acknowledgment)
  Notify                 ///< Notify (notification without acknowledgment)
};

/// @brief GATT send data characteristic type
///
/// Ada Reference: hm11.ads line 198
enum class SendDataCharacteristic {
  Write,                ///< Write characteristic
  WriteWithoutResponse  ///< Write without response characteristic
};

/// @brief Characteristic UUID query/configuration mode
///
/// Ada Reference: hm11.ads lines 200-208
enum class CharacteristicUUIDCount {
  Query,        ///< Query characteristic count
  One,          ///< Use one characteristic only
  OneAndNext,   ///< Use two characteristics: first and first+1
  OneAndPrev    ///< Use two characteristics: first and first-1
};

/// @brief RX gain configuration
///
/// Ada Reference: hm11.ads line 210
enum class RXGain {
  No,   ///< No RX gain
  Open  ///< RX gain open/enabled
};

/// @brief Work type - module startup behavior
///
/// Ada Reference: hm11.ads line 215
enum class WorkType {
  StartImmediately,   ///< Start work immediately on power-up
  RespondATCommand    ///< Wait for AT command before starting work
};

/// @brief Work mode - module operation mode
///
/// Ada Reference: hm11.ads lines 223-224
enum class WorkMode {
  TransmissionMode,     ///< Data transmission mode
  PIOCollectionMode,    ///< PIO collection mode
  RemoteControlMode     ///< Remote control mode
};

/// @brief Notify message format
///
/// Ada Reference: hm11.ads line 226
enum class NotifyMode {
  WithoutAddress, ///< Notification without address
  WithAddress     ///< Notification with address
};

/// @brief Output power level
///
/// Ada Reference: hm11.ads line 228
enum class OutputPower {
  NormalPower, ///< Normal power level
  MaxPower     ///< Maximum power level
};

/// @brief UART parity bit configuration
///
/// Ada Reference: hm11.ads line 230
enum class ParityBit {
  None, ///< No parity
  Odd,  ///< Odd parity
  Even  ///< Even parity
};

/// @brief PIO output state
///
/// Ada Reference: hm11.ads line 236
enum class PIOOutput {
  Low,  ///< Logic low (0V)
  High  ///< Logic high (3.3V)
};

/// @brief Module power level
///
/// Ada Reference: hm11.ads line 243
enum class ModulePower {
  DbmMinus23, ///< -23 dBm
  DbmMinus6,  ///< -6 dBm
  Dbm0,       ///< 0 dBm
  Dbm6        ///< +6 dBm
};

/// @brief UART stop bit configuration
///
/// Ada Reference: hm11.ads line 247
enum class StopBit {
  OneStopBit, ///< One stop bit
  TwoStopBit  ///< Two stop bits
};

/// @brief HMSensor sensor type
///
/// Ada Reference: hm11.ads line 251
enum class SensorType {
  None,     ///< No sensor attached
  DHT11,    ///< DHT11 temperature/humidity sensor
  DS18B20   ///< DS18B20 temperature sensor
};

/// @brief Device discovery information display mode
///
/// Ada Reference: hm11.ads lines 253-254
enum class ShowDeviceInformation {
  DontShow,         ///< Don't show device information
  ShowName,         ///< Show device name only
  ShowRSSI,         ///< Show RSSI only
  ShowRSSIAndName   ///< Show both RSSI and name
};

/// @brief Bond/pairing mode
///
/// Ada Reference: hm11.ads lines 263-264
enum class BondMode {
  NotNeedPIN,       ///< No PIN required
  AuthNotNeedPIN,   ///< Authentication without PIN
  AuthWithPIN,      ///< Authentication with PIN
  AuthAndBonded     ///< Authentication and bonding with PIN
};

/// @brief UART sleep configuration
///
/// Ada Reference: hm11.ads line 266
enum class UARTSleepType {
  CanWakeUpThroughUART, ///< Can wake up via UART activity
  ShutdownUART          ///< UART completely shut down in sleep
};

// =============================================================================
// Fixed-Size String Types (using FixedString template)
// =============================================================================

/// @brief BLE MAC address (12 hex characters)
///
/// Format: B499C4XXYYZZ where B499C4 is the HM-11 vendor prefix.
///
/// Ada Reference: hm11.ads lines 101-102
using MACAddress = FixedString<12, HexCharValidator>;

/// @brief 16-bit UUID (4 hex characters)
///
/// 4-byte length, HEX format string. Only accepts 16-bit UUIDs.
///
/// Ada Reference: hm11.ads lines 104-105
using UUID = FixedString<4, HexCharValidator>;

/// @brief PIN code (6 decimal digits)
///
/// Ada Reference: hm11.ads line 241
using PINType = FixedString<6, DigitCharValidator>;

/// @brief iBeacon UUID (32 hex characters)
///
/// Full 128-bit UUID for iBeacon configuration.
///
/// Ada Reference: hm11.ads line 217
using IBeaconUUID = FixedString<32, HexCharValidator>;

/// @brief Firmware/hardware version (4 hex characters)
///
/// Ada Reference: hm11.ads line 219
using VersionType = FixedString<4, HexCharValidator>;

/// @brief GATT handle value (4 hex characters)
///
/// Ada Reference: hm11.ads line 189
using HandleType = FixedString<4, HexCharValidator>;

/// @brief iBeacon measured power (2 hex characters)
///
/// Ada Reference: hm11.ads line 221
using MeasuredPower = FixedString<2, HexCharValidator>;

/// @brief PIO configuration numbers (3 hex characters)
///
/// Format: 000~3FF (hex). Used for PIO pin configuration.
///
/// Ada Reference: hm11.ads lines 238-239
using PioNumbers = FixedString<3, HexCharValidator>;

/// @brief Work interval for HMSensor (2 decimal digits)
///
/// Ada Reference: hm11.ads line 245
using WorkInterval = FixedString<2, DigitCharValidator>;

/// @brief Connection timeout (6 decimal digits)
///
/// Ada Reference: hm11.ads line 261
using ConnectTimeout = FixedString<6, DigitCharValidator>;

/// @brief Advertising FLAG value (2 hex characters)
///
/// Range: 0x00~0xFF
///
/// Ada Reference: hm11.ads lines 91-92
using AdvertisingFlag = FixedString<2, HexCharValidator>;

/// @brief Advertising temperature type (2 hex characters)
///
/// Ada Reference: hm11.ads line 96
using AdvertisingTemperatureType = FixedString<2, HexCharValidator>;

/// @brief Humidity information (2 hex characters)
///
/// Range: 0x00~0xFF
///
/// Ada Reference: hm11.ads lines 212-213
using HumiInformation = FixedString<2, HexCharValidator>;

/// @brief Advertisement data (12 hex characters)
///
/// Ada Reference: hm11.ads line 268
using AdvertisementData = FixedString<12, HexCharValidator>;

/// @brief Characteristic type value (4 hex characters)
///
/// Ada Reference: hm11.ads line 270
using CharacteristicType = FixedString<4, HexCharValidator>;

/// @brief Internal temperature reading string (7 characters)
///
/// String representation of internal temperature readings.
///
/// Ada Reference: hm11.ads line 259
using InternalTemperatureType = FixedString<7, DigitCharValidator>;

// =============================================================================
// Range-Constrained Integer Types (using RangedInteger from Task 4)
// =============================================================================

// NOTE: These type aliases reference the RangedInteger template from Task 4.
// The template must be implemented before these types can be instantiated.
// The forward declaration above allows these aliases to be defined.

// Unique tag types for each RangedInteger instantiation
struct PercentTag {};
struct LatencyTag {};
struct CollectionRateTag {};
struct DiscoveryTimeTag {};
struct TemperatureTag {};
struct HumidityTag {};
struct PioNumberTag {};
struct WhiteListIndexTag {};
struct DiscoveredIndexTag {};

/// @brief Percentage value (0-100)
///
/// Ada Reference: hm11.ads line 111 (note: Ada has typo "Persent")
using Percent = RangedInteger<int, 0, 100, PercentTag>;

/// @brief Connection latency (0-4)
///
/// Ada Reference: hm11.ads line 120
using LayerConnectionLatency = RangedInteger<int, 0, 4, LatencyTag>;

/// @brief PIO collection rate in seconds (0-99)
///
/// Ada Reference: hm11.ads lines 272-273
using PioCollectionRate = RangedInteger<int, 0, 99, CollectionRateTag>;

/// @brief Discovery time (1-9 seconds)
///
/// Ada Reference: hm11.ads line 249
using DiscoveryTime = RangedInteger<int, 1, 9, DiscoveryTimeTag>;

/// @brief Temperature reading (0-120 degrees)
///
/// Ada Reference: hm11.ads line 256
using TemperatureType = RangedInteger<int, 0, 120, TemperatureTag>;

/// @brief Humidity reading (0-100 percent)
///
/// Ada Reference: hm11.ads line 257
using HumidityType = RangedInteger<int, 0, 100, HumidityTag>;

/// @brief PIO pin number (1-3)
///
/// Note: HM-11 has PIO0-PIO3; PIO0 is system KEY, PIO1 is system LED
///
/// Ada Reference: hm11.ads lines 232-234
using PioNumber = RangedInteger<int, 1, 3, PioNumberTag>;

/// @brief MAC address whitelist index (1-3)
///
/// Ada Reference: hm11.ads line 109
using MacWhiteListIndex = RangedInteger<int, 1, 3, WhiteListIndexTag>;

/// @brief Discovered device index (0-5)
///
/// Ada Reference: hm11.ads lines 129-130
using DiscoveredIndex = RangedInteger<int, 0, 5, DiscoveredIndexTag>;

// =============================================================================
// Constants
// =============================================================================

/// @brief Message sent when device connects (Peripheral role)
///
/// This message is sent via UART when another device connects to this
/// peripheral.
///
/// Ada Reference: hm11.ads lines 275-277
constexpr std::string_view WHEN_CONNECTED_MESSAGE = "OK+CONN";

/// @brief Message sent when device disconnects (Peripheral role)
///
/// This message is sent via UART when a connected device disconnects.
///
/// Ada Reference: hm11.ads lines 279-281
constexpr std::string_view WHEN_DISCONNECTED_MESSAGE = "OK+LOST";

/// @brief Maximum device name length in discovery responses
///
/// Ada Reference: hm11.ads line 132
constexpr std::size_t MAX_NAME_LENGTH = 248;

/// @brief Maximum RSSI string length in discovery responses
///
/// Ada Reference: hm11.ads line 133
constexpr std::size_t MAX_RSSI_LENGTH = 4;

/// @brief Total length of a complete discovery response
///
/// Calculated as:
/// - 8 bytes: "OK+DISCS" discovery hello
/// - 8 bytes: "OK+DISC:" prefix
/// - 12 bytes: MAC address
/// - 8 bytes: "OK+NAME:" prefix
/// - 248 bytes: device name
/// - 2 bytes: CR+LF
/// - 8 bytes: "OK+RSSI:" prefix
/// - 4 bytes: RSSI value
/// - 2 bytes: CR+LF
/// Total: 300 bytes
///
/// Ada Reference: hm11.ads lines 134-137
constexpr std::size_t DISCOVERED_LENGTH =
    8 +                    // OK+DISCS
    8 + 12 +               // OK+DISC: + MAC
    8 + MAX_NAME_LENGTH + 2 + // OK+NAME: + Name + CRLF
    8 + MAX_RSSI_LENGTH + 2;  // OK+RSSI: + RSSI + CRLF

/// @brief Maximum message length (same as discovery length)
///
/// Ada Reference: hm11.ads line 283
constexpr std::size_t MAX_MESSAGE_LENGTH = DISCOVERED_LENGTH;

/// @brief Length of iBeacon discovery response
///
/// Calculated as:
/// - 8 bytes: "OK+DISCS" discovery hello
/// - 8 bytes: factory ID
/// - 32 bytes: iBeacon UUID
/// - 10 bytes: P2 (Major 4 + Minor 4 + Measured Power 2)
/// - 12 bytes: MAC address
/// - 4 bytes: RSSI
/// Total: 74 bytes
///
/// Ada Reference: hm11.ads lines 147-152
constexpr std::size_t DISCOVERED_IBEACON_LENGTH =
    8 +   // OK+DISCS
    8 +   // Factory ID
    32 +  // iBeacon UUID
    10 +  // P2 (Major + Minor + Measured Power)
    12 +  // MAC
    4;    // RSSI

// =============================================================================
// Callback Function Pointer Types
// =============================================================================

/// @brief Callback for device discovery events
///
/// Called when the Scan method discovers a BLE device. Name and RSSI may be
/// empty depending on Set_Show_Device_Information_When_Discovery setting.
///
/// @param id Device ID character
/// @param mac Device MAC address
/// @param name Device name (may be empty)
/// @param rssi RSSI value string (may be empty)
///
/// Ada Reference: hm11.ads lines 139-144
using DiscoveredCallback = void (*)(
    char id,
    const MACAddress& mac,
    std::string_view name,
    std::string_view rssi
);

/// @brief Callback for iBeacon discovery events
///
/// Device string format: P0:P1:P2:P3:P4 where:
/// - P0: Factory ID (8 bytes)
/// - P1: iBeacon UUID (32 bytes)
/// - P2: Major + Minor + Measured Power (10 bytes: 4+4+2)
/// - P3: MAC address (12 bytes)
/// - P4: RSSI (4 bytes)
///
/// All values in ASCII mode. If device doesn't have iBeacon enabled,
/// P0, P1, P2 will be filled with '0'.
///
/// @param device Complete device information string
///
/// Ada Reference: hm11.ads lines 154-167
using DiscoveredIBeaconCallback = void (*)(std::string_view device);

/// @brief Callback for GATT service UUID discovery
///
/// Service format: [P1]:[P2]:[P3] where:
/// - P1: 4 bytes, service start handle
/// - P2: 4 bytes, service end handle
/// - P3: 4 bytes, service UUID
///
/// @param service Service information string
///
/// Ada Reference: hm11.ads lines 171-175
using ServiceUUIDCallback = void (*)(std::string_view service);

/// @brief Callback for GATT characteristic UUID discovery
///
/// Characteristic format: [P1]:[P2]:[P3] where:
/// - P1: 4 bytes, characteristic handle
/// - P2: 14 bytes, properties "RD|WR|WN|NO|IN" where:
///   - RD = Read
///   - WR = Write
///   - WN = Write Without Response
///   - NO = Notify
///   - IN = Indicate
///   Unsupported properties are replaced by "--"
/// - P3: 4 bytes, characteristic UUID
///
/// @param characteristic Characteristic information string
///
/// Ada Reference: hm11.ads lines 177-187
using CharacteristicUUIDCallback = void (*)(std::string_view characteristic);

} // namespace hm11

#endif // HM11_DRIVER_TYPES_HPP
