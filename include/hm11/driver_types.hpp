#ifndef HM11_DRIVER_TYPES_HPP
#define HM11_DRIVER_TYPES_HPP

#include "hm11/types/fixed_string.hpp"
#include "hm11/types/ranged_integer.hpp"
#include <cstdint>
#include <string_view>

/**
 * @file driver_types.hpp
 * @brief HM11 driver domain types and type aliases
 *
 * This file contains all domain-specific types used by the HM11 driver,
 * including:
 * - Range-constrained integers (Percent, latencies, intervals, etc.)
 * - Fixed-size strings (MAC addresses, UUIDs, PINs, etc.)
 * - Enumerations (Role, Advertising_Interval, etc.)
 * - Protocol constants
 *
 * These types directly replace Ada's type definitions from hm11.ads,
 * providing equivalent type safety using RangedInteger and FixedString
 * templates.
 *
 * Ada source reference: hm11.ads lines 76-284
 */

namespace hm11 {

// ============================================================================
// Enumerations
// ============================================================================

/**
 * @brief BLE role (Peripheral or Central).
 *
 * Ada source: hm11.ads:76
 */
enum class Role {
  Peripheral, ///< Peripheral role (advertising, connectable)
  Central     ///< Central role (scanning, initiating connections)
};

/**
 * @brief Advertising interval values.
 *
 * Ada source: hm11.ads:81-83
 */
enum class AdvertisingInterval {
  Ms100,   ///< 100ms interval
  Ms211,   ///< 211ms interval
  Ms252,   ///< 252ms interval
  Ms318,   ///< 318ms interval
  Ms417,   ///< 417ms interval
  Ms546,   ///< 546ms interval
  Ms760,   ///< 760ms interval
  Ms852,   ///< 852ms interval
  Ms1022,  ///< 1022ms interval
  Ms1285,  ///< 1285ms interval
  Ms2000,  ///< 2000ms interval
  Ms3000,  ///< 3000ms interval
  Ms4000,  ///< 4000ms interval
  Ms5000,  ///< 5000ms interval
  Ms6000,  ///< 6000ms interval
  Ms7000   ///< 7000ms interval
};

/**
 * @brief Advertising type.
 *
 * Ada source: hm11.ads:85-89
 */
enum class AdvertisingType {
  AdvertisingScanResponseConnectable, ///< Advertising + scan response +
                                      ///< connectable
  LastDeviceConnect,                  ///< Last device connect mode
  AdvertisingScanResponse,            ///< Advertising + scan response only
  Advertising                         ///< Advertising only
};

/**
 * @brief Advertising mode.
 *
 * Ada source: hm11.ads:94
 */
enum class AdvertisingMode {
  NormalAdvertising,   ///< Normal advertising mode
  ReliableAdvertising  ///< Reliable advertising mode
};

/**
 * @brief MAC address type.
 *
 * Ada source: hm11.ads:98-99
 */
enum class MACAddressType {
  NormalAddress,     ///< Normal address
  StaticMAC,         ///< Static MAC address
  StaticRandomMAC,   ///< Static random MAC address
  RandomMAC          ///< Random MAC address
};

/**
 * @brief Write method for BLE characteristics.
 *
 * Ada source: hm11.ads:107
 */
enum class WriteMethod {
  Write,                 ///< Write with response
  WriteWithoutResponse   ///< Write without response
};

/**
 * @brief UART baud rate values.
 *
 * Ada source: hm11.ads:113-115
 */
enum class UARTBaudRate {
  Br9600,    ///< 9600 baud
  Br19200,   ///< 19200 baud
  Br38400,   ///< 38400 baud
  Br57600,   ///< 57600 baud
  Br115200,  ///< 115200 baud
  Br4800,    ///< 4800 baud
  Br2400,    ///< 2400 baud
  Br1200,    ///< 1200 baud
  Br230400   ///< 230400 baud
};

/**
 * @brief Link layer connection interval.
 *
 * Ada source: hm11.ads:117-118
 */
enum class LinkLayerConnectionInterval {
  Ms7,     ///< 7ms interval
  Ms10,    ///< 10ms interval
  Ms15,    ///< 15ms interval
  Ms20,    ///< 20ms interval
  Ms25,    ///< 25ms interval
  Ms30,    ///< 30ms interval
  Ms35,    ///< 35ms interval
  Ms40,    ///< 40ms interval
  Ms45,    ///< 45ms interval
  Ms4000   ///< 4000ms interval
};

/**
 * @brief Connection supervision timeout values.
 *
 * Ada source: hm11.ads:122-123
 */
enum class ConnectionSupervisionTimeout {
  Ms100,   ///< 100ms timeout
  Ms1000,  ///< 1000ms timeout
  Ms2000,  ///< 2000ms timeout
  Ms3000,  ///< 3000ms timeout
  Ms4000,  ///< 4000ms timeout
  Ms5000,  ///< 5000ms timeout
  Ms6000   ///< 6000ms timeout
};

/**
 * @brief Connection result status.
 *
 * Ada source: hm11.ads:125-127
 */
enum class ConnectResult {
  Connecting,     ///< Connection in progress
  Connected,      ///< Successfully connected
  ConnectError,   ///< Connection error
  ConnectFail,    ///< Connection failed
  NoAddress,      ///< No address available
  OtherError      ///< Other error
};

/**
 * @brief iBeacon deployment mode.
 *
 * Ada source: hm11.ads:169
 */
enum class IBeaconDeployMode {
  BroadcastScanning,  ///< Broadcast and scanning mode
  OnlyBroadcast       ///< Only broadcast mode
};

/**
 * @brief Notification response status.
 *
 * Ada source: hm11.ads:191-194
 */
enum class NotifyResponse {
  SendOk,   ///< Send command successful
  SendEr,   ///< Send command error
  DataEr    ///< Characteristic doesn't have notify property
};

/**
 * @brief Send data method for BLE operations.
 *
 * Ada source: hm11.ads:196
 */
enum class SendDataMethod {
  Write,                 ///< Write method
  WriteWithoutResponse,  ///< Write without response
  Indicate,              ///< Indicate method
  Notify                 ///< Notify method
};

/**
 * @brief Send data characteristic type.
 *
 * Ada source: hm11.ads:198
 */
enum class SendDataCharacteristic {
  Write,                 ///< Write characteristic
  WriteWithoutResponse   ///< Write without response characteristic
};

/**
 * @brief Characteristic UUID count mode.
 *
 * Ada source: hm11.ads:200-208
 */
enum class CharacteristicUUIDCount {
  Query,         ///< Query mode
  One,           ///< Use one characteristic
  OneAndNext,    ///< Use two characteristics (current + next)
  OneAndPrev     ///< Use two characteristics (current + previous)
};

/**
 * @brief RX gain setting.
 *
 * Ada source: hm11.ads:210
 */
enum class RXGain {
  No,    ///< RX gain disabled
  Open   ///< RX gain enabled
};

/**
 * @brief Work type for module initialization.
 *
 * Ada source: hm11.ads:215
 */
enum class WorkType {
  StartImmediately,   ///< Start immediately on power-up
  RespondATCommand    ///< Wait for AT command before starting
};

/**
 * @brief Work mode for module operation.
 *
 * Ada source: hm11.ads:223-224
 */
enum class WorkMode {
  TransmissionMode,     ///< Transmission mode
  PIOCollectionMode,    ///< PIO collection mode
  RemoteControlMode     ///< Remote control mode
};

/**
 * @brief Notify mode with or without address.
 *
 * Ada source: hm11.ads:226
 */
enum class NotifyMode {
  WithoutAddress,  ///< Notify without address
  WithAddress      ///< Notify with address
};

/**
 * @brief Output power level.
 *
 * Ada source: hm11.ads:228
 */
enum class OutputPower {
  NormalPower,  ///< Normal power level
  MaxPower      ///< Maximum power level
};

/**
 * @brief UART parity bit setting.
 *
 * Ada source: hm11.ads:230
 */
enum class ParityBit {
  None,  ///< No parity
  Odd,   ///< Odd parity
  Even   ///< Even parity
};

/**
 * @brief PIO output level.
 *
 * Ada source: hm11.ads:236
 */
enum class PIOOutput {
  Low,   ///< Low output level
  High   ///< High output level
};

/**
 * @brief Module transmit power.
 *
 * Ada source: hm11.ads:243
 */
enum class ModulePower {
  DbmMinus23,  ///< -23dBm
  DbmMinus6,   ///< -6dBm
  Dbm0,        ///< 0dBm
  Dbm6         ///< +6dBm
};

/**
 * @brief UART stop bit setting.
 *
 * Ada source: hm11.ads:247
 */
enum class StopBit {
  OneStopBit,  ///< 1 stop bit
  TwoStopBit   ///< 2 stop bits
};

/**
 * @brief Sensor type for HMSensor modules.
 *
 * Ada source: hm11.ads:251
 */
enum class SensorType {
  None,      ///< No sensor
  DHT11,     ///< DHT11 temperature/humidity sensor
  DS18B20    ///< DS18B20 temperature sensor
};

/**
 * @brief Device information display during discovery.
 *
 * Ada source: hm11.ads:253-254
 */
enum class ShowDeviceInformation {
  DontShow,         ///< Don't show device information
  ShowName,         ///< Show device name only
  ShowRSSI,         ///< Show RSSI only
  ShowRSSIAndName   ///< Show both RSSI and name
};

/**
 * @brief Bond mode for pairing.
 *
 * Ada source: hm11.ads:263-264
 */
enum class BondMode {
  NotNeedPIN,        ///< Bonding not required, no PIN
  AuthNotNeedPIN,    ///< Authentication without PIN
  AuthWithPIN,       ///< Authentication with PIN
  AuthAndBonded      ///< Authentication and bonded
};

/**
 * @brief UART sleep mode type.
 *
 * Ada source: hm11.ads:266
 */
enum class UARTSleepType {
  CanWakeUpThroughUART,  ///< Can wake up through UART
  ShutdownUART           ///< UART shutdown during sleep
};

// ============================================================================
// Range-Constrained Integer Types (using RangedInteger template)
// ============================================================================

/// Tag type for Percent
struct PercentTag {};
/**
 * @brief Percentage value (0-100).
 *
 * Ada source: hm11.ads:111 (type Persent is range 0 .. 100)
 * Note: Ada source has typo "Persent" instead of "Percent"
 */
using Percent = RangedInteger<int, 0, 100, PercentTag>;

/// Tag type for LayerConnectionLatency
struct LatencyTag {};
/**
 * @brief Layer connection latency (0-4).
 *
 * Ada source: hm11.ads:120
 */
using LayerConnectionLatency = RangedInteger<int, 0, 4, LatencyTag>;

/// Tag type for PIOCollectionRate
struct CollectionRateTag {};
/**
 * @brief PIO collection rate in seconds (0-99).
 *
 * Ada source: hm11.ads:272-273
 */
using PIOCollectionRate = RangedInteger<int, 0, 99, CollectionRateTag>;

/// Tag type for DiscoveryTime
struct DiscoveryTimeTag {};
/**
 * @brief Discovery time in seconds (1-9).
 *
 * Ada source: hm11.ads:249
 */
using DiscoveryTime = RangedInteger<int, 1, 9, DiscoveryTimeTag>;

/// Tag type for TemperatureType
struct TemperatureTag {};
/**
 * @brief Temperature value in degrees (0-120).
 *
 * Ada source: hm11.ads:256
 */
using TemperatureType = RangedInteger<int, 0, 120, TemperatureTag>;

/// Tag type for HumidityType
struct HumidityTag {};
/**
 * @brief Humidity percentage (0-100).
 *
 * Ada source: hm11.ads:257
 */
using HumidityType = RangedInteger<int, 0, 100, HumidityTag>;

/// Tag type for PIONumber
struct PIONumberTag {};
/**
 * @brief PIO pin number (1-3).
 *
 * Note: HM-11 only has PIO0, PIO1, PIO2, PIO3.
 * PIO0 has system KEY function, PIO1 has system LED function.
 *
 * Ada source: hm11.ads:232-234
 */
using PIONumber = RangedInteger<int, 1, 3, PIONumberTag>;

/// Tag type for MACWhiteListIndex
struct WhiteListIndexTag {};
/**
 * @brief MAC address white list index (1-3).
 *
 * Ada source: hm11.ads:109
 */
using MACWhiteListIndex = RangedInteger<int, 1, 3, WhiteListIndexTag>;

/// Tag type for DiscoveredIndex
struct DiscoveredIndexTag {};
/**
 * @brief Index in the list of discovered devices (0-5).
 *
 * Ada source: hm11.ads:129-130
 */
using DiscoveredIndex = RangedInteger<int, 0, 5, DiscoveredIndexTag>;

// ============================================================================
// Fixed-Size String Types (using FixedString template)
// ============================================================================

/**
 * @brief MAC address (12 hexadecimal characters).
 *
 * Format: B4994CXXXXXX where B4:99:4C is BLE MAC prefix.
 *
 * Ada source: hm11.ads:101-102
 */
using MACAddress = FixedString<12, HexCharValidator>;

/**
 * @brief UUID (4 hexadecimal characters).
 *
 * 16-bit UUID in hex format.
 *
 * Ada source: hm11.ads:104-105
 */
using UUID = FixedString<4, HexCharValidator>;

/**
 * @brief PIN code (6 decimal digits).
 *
 * Ada source: hm11.ads:241
 */
using PINType = FixedString<6, DigitCharValidator>;

/**
 * @brief iBeacon UUID (32 hexadecimal characters).
 *
 * Ada source: hm11.ads:217
 */
using IBeaconUUID = FixedString<32, HexCharValidator>;

/**
 * @brief Version identifier (4 hexadecimal characters).
 *
 * Ada source: hm11.ads:219
 */
using VersionType = FixedString<4, HexCharValidator>;

/**
 * @brief Handle type for BLE characteristics (4 hexadecimal characters).
 *
 * Ada source: hm11.ads:189
 */
using HandleType = FixedString<4, HexCharValidator>;

/**
 * @brief Measured power for iBeacon (2 hexadecimal characters).
 *
 * Ada source: hm11.ads:221
 */
using MeasuredPower = FixedString<2, HexCharValidator>;

/**
 * @brief PIO numbers bitmap (3 hexadecimal characters).
 *
 * Format: 000 to 3FF in hex.
 *
 * Ada source: hm11.ads:238-239
 */
using PIONumbers = FixedString<3, HexCharValidator>;

/**
 * @brief Work interval (2 decimal digits).
 *
 * Ada source: hm11.ads:245
 */
using WorkInterval = FixedString<2, DigitCharValidator>;

/**
 * @brief Connection timeout (6 decimal digits).
 *
 * Ada source: hm11.ads:261
 */
using ConnectTimeout = FixedString<6, DigitCharValidator>;

/**
 * @brief Advertising FLAG (2 hexadecimal characters).
 *
 * Range: 0x00 to 0xFF.
 *
 * Ada source: hm11.ads:91-92
 */
using AdvertisingFLAG = FixedString<2, HexCharValidator>;

/**
 * @brief Advertising temperature type (2 hexadecimal characters).
 *
 * Ada source: hm11.ads:96
 */
using AdvertisingTemperatureType = FixedString<2, HexCharValidator>;

/**
 * @brief Humidity information (2 hexadecimal characters).
 *
 * Range: 0x00 to 0xFF.
 *
 * Ada source: hm11.ads:212-213
 */
using HumiInformation = FixedString<2, HexCharValidator>;

/**
 * @brief Advertisement data (12 hexadecimal characters).
 *
 * Ada source: hm11.ads:268
 */
using AdvertisementData = FixedString<12, HexCharValidator>;

/**
 * @brief Characteristic type (4 hexadecimal characters).
 *
 * Ada source: hm11.ads:270
 */
using CharacteristicType = FixedString<4, HexCharValidator>;

// ============================================================================
// Callback Function Types
// ============================================================================

/**
 * @brief Callback for discovered BLE devices.
 *
 * @param device_id Device ID character
 * @param mac MAC address of discovered device
 * @param name Device name (may be empty)
 * @param rssi RSSI signal strength (may be empty)
 *
 * Called when Scan method discovers a device. Name and RSSI may be empty
 * depending on Set_Show_Device_Information_When_Discovery setting.
 *
 * Ada source: hm11.ads:139-145
 */
using DiscoveredCallback = void (*)(char device_id, const MACAddress &mac,
                                     std::string_view name,
                                     std::string_view rssi);

/**
 * @brief Callback for discovered iBeacon devices.
 *
 * @param device Device string with format P0:P1:P2:P3:P4 where:
 *               - P0: Factory ID (8 bytes)
 *               - P1: iBeacon UUID (32 bytes)
 *               - P2: Major/Minor/Measured Power (10 bytes total)
 *               - P3: MAC address (12 bytes)
 *               - P4: RSSI (4 bytes)
 *               All values in ASCII mode. If device doesn't have iBeacon
 *               enabled, P0, P1, P2 are filled with '0'.
 *
 * Ada source: hm11.ads:154-167
 */
using DiscoveredIBeaconCallback = void (*)(std::string_view device);

/**
 * @brief Callback for service UUID discovery.
 *
 * @param service Service string with format [P1]:[P2]:[P3] where:
 *                - P1: Services start handle (4 bytes)
 *                - P2: Services end handle (4 bytes)
 *                - P3: Services UUID (4 bytes)
 *
 * Ada source: hm11.ads:171-175
 */
using ServiceUUIDCallback = void (*)(std::string_view service);

/**
 * @brief Callback for characteristic UUID discovery.
 *
 * @param characteristic Characteristic string with format [P1]:[P2]:[P3] where:
 *                       - P1: Characteristic handle (4 bytes)
 *                       - P2: Properties "RD|WR|WN|NO|IN" (14 bytes)
 *                            WR=Write, WN=Write_Without_Response,
 *                            IN=Indicate, NO=Notify, RD=Read
 *                            Unsupported properties replaced by "--"
 *                       - P3: Characteristic UUID (4 bytes)
 *
 * Ada source: hm11.ads:177-187
 */
using CharacteristicUUIDCallback = void (*)(std::string_view characteristic);

// ============================================================================
// Protocol Constants
// ============================================================================

/**
 * @brief Maximum device name length in discovery responses.
 *
 * Ada source: hm11.ads:132
 */
inline constexpr int kMaxNameLength = 248;

/**
 * @brief Maximum RSSI string length.
 *
 * Ada source: hm11.ads:133
 */
inline constexpr int kMaxRssiLength = 4;

/**
 * @brief Maximum length of discovered device message.
 *
 * Calculated as:
 * - 8 bytes: "OK+DISCS" discovery hello
 * - 8 + 12 bytes: "OK+DISC:" + MAC address
 * - 8 + 248 + 2 bytes: "OK+NAME:" + Name + CRLF
 * - 8 + 4 + 2 bytes: "OK+RSSI:" + RSSI + CRLF
 *
 * Ada source: hm11.ads:134-137
 */
inline constexpr int kDiscoveredLength =
    8 +                         // OK+DISCS
    8 + 12 +                    // OK+DISC: + MAC
    8 + kMaxNameLength + 2 +    // OK+NAME: + Name + CRLF
    8 + kMaxRssiLength + 2;     // OK+RSSI: + RSSI + CRLF

/**
 * @brief Maximum length of discovered iBeacon message.
 *
 * Calculated as:
 * - 8 bytes: "OK+DISCS" discovery hello
 * - 8 bytes: Factory ID
 * - 32 bytes: iBeacon UUID
 * - 10 bytes: P2 (Major + Minor + Measured Power)
 * - 12 bytes: MAC
 * - 4 bytes: RSSI
 *
 * Ada source: hm11.ads:147-152
 */
inline constexpr int kDiscoveredIBeaconLength = 8 + 8 + 32 + 10 + 12 + 4;

/**
 * @brief Maximum message length (maximum of all message types).
 *
 * Ada source: hm11.ads:283
 */
inline constexpr int kMaxMessageLength = kDiscoveredLength;

/**
 * @brief Message sent via UART when device is connected (Peripheral role).
 *
 * Ada source: hm11.ads:275-277
 */
inline constexpr std::string_view kWhenConnectedMessage = "OK+CONN";

/**
 * @brief Message sent via UART when device is disconnected (Peripheral role).
 *
 * Ada source: hm11.ads:279-281
 */
inline constexpr std::string_view kWhenDisconnectedMessage = "OK+LOST";

} // namespace hm11

#endif // HM11_DRIVER_TYPES_HPP
