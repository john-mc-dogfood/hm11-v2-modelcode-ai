//==============================================================================
// HM11 Driver Domain Types
//==============================================================================
// This file provides all domain-specific type definitions for the HM11 BLE
// driver, migrated from Ada's HM11 package (hm11.ads lines 76-284).
//
// This file completes Design Decision #2 by defining all type aliases that
// use RangedInteger and FixedString templates, reducing ~300 lines of Ada
// type definitions to ~120 lines of C++ type aliases.
//
// Type Categories:
// - Enumerations: Role, Advertising intervals/types, Connection parameters, etc.
// - Range-Constrained Integers: Percent, latencies, collection rates, etc.
// - Fixed-Size Strings: MAC addresses, UUIDs, PINs, iBeacon data, etc.
// - Constants: Protocol messages and size limits
//
// Namespace Organization (Decision #24):
// All driver types are in namespace hm11 (top-level driver namespace)
//==============================================================================

#pragma once

#include "hm11/types/fixed_string.hpp"
#include "hm11/types/ranged_integer.hpp"
#include <cstddef>
#include <cstdint>
#include <string_view>

namespace hm11 {

//==============================================================================
// Basic Enumerations
//==============================================================================

/// BLE device role
/// Ada: type Role is (Peripheral, Central);
enum class Role : std::uint8_t {
    Peripheral, ///< Peripheral role (advertises, accepts connections)
    Central     ///< Central role (scans, initiates connections)
};

//==============================================================================
// Advertising Configuration Types
//==============================================================================

/// Advertising interval values (milliseconds)
/// Ada: type Advertising_Interval is (ms_100, ms_211, ..., ms_7000);
enum class AdvertisingInterval : std::uint16_t {
    ms_100 = 100,
    ms_211 = 211,
    ms_252 = 252,
    ms_318 = 318,
    ms_417 = 417,
    ms_546 = 546,
    ms_760 = 760,
    ms_852 = 852,
    ms_1022 = 1022,
    ms_1285 = 1285,
    ms_2000 = 2000,
    ms_3000 = 3000,
    ms_4000 = 4000,
    ms_5000 = 5000,
    ms_6000 = 6000,
    ms_7000 = 7000
};

/// Advertising type configuration
/// Ada: type Advertising_Type is (Advertising_ScanResponse_Connectable, ...);
enum class AdvertisingType : std::uint8_t {
    Advertising_ScanResponse_Connectable, ///< Default advertising mode
    Last_Device_Connect,                  ///< Auto-reconnect to last device
    Advertising_ScanResponse,             ///< Advertising with scan response
    Advertising                           ///< Simple advertising only
};

/// Advertising mode
/// Ada: type Advertising_Mode is (Normal_Advertising, Reliable_Advertising);
enum class AdvertisingMode : std::uint8_t {
    Normal_Advertising,   ///< Standard advertising
    Reliable_Advertising  ///< Reliable advertising mode
};

//==============================================================================
// BLE Address and UUID Types
//==============================================================================

/// MAC address type configuration
/// Ada: type MAC_Address_Type is (Normal_Address, Static_MAC, ...);
enum class MACAddressType : std::uint8_t {
    Normal_Address,      ///< Normal public address
    Static_MAC,          ///< Static MAC address
    Static_Random_MAC,   ///< Static random MAC address
    Random_MAC           ///< Random MAC address
};

// Tag types for type safety
namespace detail {
struct MACAddressTag {};
struct UUIDTag {};
struct PINTag {};
struct iBeaconUUIDTag {};
struct VersionTag {};
struct HandleTag {};
struct MeasuredPowerTag {};
struct PIONumbersTag {};
struct WorkIntervalTag {};
struct ConnectTimeoutTag {};
struct AdvertisingFLAGTag {};
struct AdvertisingTemperatureTag {};
struct HumiInformationTag {};
struct AdvertisementDataTag {};
struct CharacteristicTag {};
}  // namespace detail

/// 12-character hexadecimal MAC address (e.g., "B4994C123456")
/// Ada: type MAC_Address is array (1 .. 12) of Hex_Character;
using MACAddress = types::FixedString<12, types::HexCharValidator>;

/// 4-character hexadecimal UUID (16-bit UUID)
/// Ada: type UUID is array (1 .. 4) of Hex_Character;
using UUID = types::FixedString<4, types::HexCharValidator>;

/// 6-digit decimal PIN code
/// Ada: type PIN_Type is array (1 .. 6) of Digit_Character;
using PINType = types::FixedString<6, types::DigitCharValidator>;

/// 32-character hexadecimal iBeacon UUID
/// Ada: type iBeacon_UUID is array (1 .. 32) of Hex_Character;
using iBeaconUUID = types::FixedString<32, types::HexCharValidator>;

/// 4-character hexadecimal version (e.g., firmware version)
/// Ada: type Version_Type is array (1 .. 4) of Hex_Character;
using VersionType = types::FixedString<4, types::HexCharValidator>;

/// 4-character hexadecimal GATT handle
/// Ada: type Handle_Type is array (1 .. 4) of Hex_Character;
using HandleType = types::FixedString<4, types::HexCharValidator>;

/// 2-character hexadecimal measured power for iBeacon
/// Ada: type Measured_Power is array (1 .. 2) of Hex_Character;
using MeasuredPower = types::FixedString<2, types::HexCharValidator>;

/// 3-character hexadecimal PIO configuration (000-3FF)
/// Ada: type PIO_Numbers is array (1 .. 3) of Hex_Character;
using PIONumbers = types::FixedString<3, types::HexCharValidator>;

/// 2-digit decimal work interval
/// Ada: type Work_Interval is array (1 .. 2) of Digit_Character;
using WorkInterval = types::FixedString<2, types::DigitCharValidator>;

/// 6-digit decimal connection timeout
/// Ada: type Connect_Timeout is array (1 .. 6) of Digit_Character;
using ConnectTimeout = types::FixedString<6, types::DigitCharValidator>;

/// 2-character hexadecimal advertising flag (0x00-0xFF)
/// Ada: type Advertising_FLAG is array (1 .. 2) of Hex_Character;
using AdvertisingFLAG = types::FixedString<2, types::HexCharValidator>;

/// 2-character hexadecimal advertising temperature type
/// Ada: type Advertising_Temperature_Type is array (1 .. 2) of Hex_Character;
using AdvertisingTemperatureType = types::FixedString<2, types::HexCharValidator>;

/// 2-character hexadecimal humidity information (0x00-0xFF)
/// Ada: type Humi_Information is array (1 .. 2) of Hex_Character;
using HumiInformation = types::FixedString<2, types::HexCharValidator>;

/// 12-character hexadecimal advertisement data
/// Ada: type Advertisement_Data is array (1 .. 12) of Hex_Character;
using AdvertisementData = types::FixedString<12, types::HexCharValidator>;

/// 4-character hexadecimal characteristic UUID
/// Ada: type Characteristic_Type is array (1 .. 4) of Hex_Character;
using CharacteristicType = types::FixedString<4, types::HexCharValidator>;

//==============================================================================
// GATT and Connection Configuration Types
//==============================================================================

/// Write method for GATT operations
/// Ada: type Write_Method is (Write, Write_Without_Response);
enum class WriteMethod : std::uint8_t {
    Write,                 ///< Write with response
    Write_Without_Response ///< Write without response
};

// Tag types for range-constrained integers
namespace detail {
struct WhiteListIndexTag {};
struct PercentTag {};
struct LatencyTag {};
struct DiscoveredIndexTag {};
struct PIONumberTag {};
struct CollectionRateTag {};
struct DiscoveryTimeTag {};
struct TemperatureTag {};
struct HumidityTag {};
}  // namespace detail

/// MAC address white list index (1-3)
/// Ada: type MAC_White_List_Index is range 1 .. 3;
using MACWhiteListIndex = types::RangedInteger<int, 1, 3, detail::WhiteListIndexTag>;

/// Percentage value (0-100)
/// Ada: type Persent is range 0 .. 100;
/// Note: Ada source has typo "Persent", we use correct spelling "Percent"
using Percent = types::RangedInteger<int, 0, 100, detail::PercentTag>;

/// UART baud rate configuration
/// Ada: type UART_Baud_Rate is (BR_9600, BR_19200, ..., BR_230400);
enum class UARTBaudRate : std::uint32_t {
    BR_1200 = 1200,
    BR_2400 = 2400,
    BR_4800 = 4800,
    BR_9600 = 9600,
    BR_19200 = 19200,
    BR_38400 = 38400,
    BR_57600 = 57600,
    BR_115200 = 115200,
    BR_230400 = 230400
};

/// Link layer connection interval (milliseconds)
/// Ada: type Link_Layer_Connection_Interval is (ms_7, ms_10, ..., ms_4000);
enum class LinkLayerConnectionInterval : std::uint16_t {
    ms_7 = 7,
    ms_10 = 10,
    ms_15 = 15,
    ms_20 = 20,
    ms_25 = 25,
    ms_30 = 30,
    ms_35 = 35,
    ms_40 = 40,
    ms_45 = 45,
    ms_4000 = 4000
};

/// Layer connection latency (0-4)
/// Ada: type Layer_Connection_Latency is range 0 .. 4;
using LayerConnectionLatency = types::RangedInteger<int, 0, 4, detail::LatencyTag>;

/// Connection supervision timeout (milliseconds)
/// Ada: type Connection_Supervision_Timeout is (ms_100, ms_1000, ..., ms_6000);
enum class ConnectionSupervisionTimeout : std::uint16_t {
    ms_100 = 100,
    ms_1000 = 1000,
    ms_2000 = 2000,
    ms_3000 = 3000,
    ms_4000 = 4000,
    ms_5000 = 5000,
    ms_6000 = 6000
};

/// Connection result status
/// Ada: type Connect_Result is (Connecting, Connected, ..., Other_Error);
enum class ConnectResult : std::uint8_t {
    Connecting,     ///< Connection in progress
    Connected,      ///< Successfully connected
    Connect_Error,  ///< Connection error
    Connect_Fail,   ///< Connection failed
    No_Address,     ///< No address specified
    Other_Error     ///< Other error
};

//==============================================================================
// Discovery Types
//==============================================================================

/// Index in discovered devices list (0-5)
/// Ada: type Discovered_Index is range 0 .. 5;
using DiscoveredIndex = types::RangedInteger<int, 0, 5, detail::DiscoveredIndexTag>;

//==============================================================================
// iBeacon Configuration Types
//==============================================================================

/// iBeacon deployment mode
/// Ada: type iBeacon_Deploy_Mode is (Broadcast_Scanning, Only_Broadcast);
enum class iBeaconDeployMode : std::uint8_t {
    Broadcast_Scanning, ///< Broadcast and scanning
    Only_Broadcast      ///< Broadcast only
};

//==============================================================================
// GATT Service and Characteristic Types
//==============================================================================

/// GATT notify response status
/// Ada: type Notify_Responce is (Send_Ok, Send_Er, Data_Er);
/// Note: Ada source has typo "Responce", we use correct spelling "Response"
enum class NotifyResponse : std::uint8_t {
    Send_Ok,  ///< Send command successful
    Send_Er,  ///< Send command error
    Data_Er   ///< Characteristic doesn't have notify property
};

/// GATT send data method
/// Ada: type Send_Data_Method is (Write, Write_Without_Response, Indicate, Notify);
enum class SendDataMethod : std::uint8_t {
    Write,                 ///< Write with response
    Write_Without_Response,///< Write without response
    Indicate,              ///< Indication (reliable notification)
    Notify                 ///< Notification (unreliable)
};

/// GATT send data characteristic
/// Ada: type Send_Data_Characteristic is (Write, Write_Without_Response);
enum class SendDataCharacteristic : std::uint8_t {
    Write,                 ///< Write with response
    Write_Without_Response ///< Write without response
};

/// Characteristic UUID count configuration
/// Ada: type Characteristic_UUID_Count is (Query, One, One_And_Next, One_And_Prev);
enum class CharacteristicUUIDCount : std::uint8_t {
    Query,        ///< Query characteristic
    One,          ///< Use one characteristic
    One_And_Next, ///< Use characteristic and next (value + 1)
    One_And_Prev  ///< Use characteristic and previous (value - 1)
};

//==============================================================================
// Hardware Configuration Types
//==============================================================================

/// RX gain configuration
/// Ada: type RX_Gain is (No, Open);
enum class RXGain : std::uint8_t {
    No,   ///< RX gain disabled
    Open  ///< RX gain enabled
};

/// Work type configuration
/// Ada: type Work_Type is (Start_Immediately, Respond_AT_Command);
enum class WorkType : std::uint8_t {
    Start_Immediately, ///< Start work immediately after power on
    Respond_AT_Command ///< Wait for AT command before starting
};

/// Work mode configuration
/// Ada: type Work_Mode is (Transmission_Mode, PIO_Collection_Mode, Remote_Control_Mode);
enum class WorkMode : std::uint8_t {
    Transmission_Mode,   ///< Transmission mode
    PIO_Collection_Mode, ///< PIO collection mode
    Remote_Control_Mode  ///< Remote control mode
};

/// Notify mode configuration
/// Ada: type Notify_Mode is (Without_Address, With_Address);
enum class NotifyMode : std::uint8_t {
    Without_Address, ///< Notify without address
    With_Address     ///< Notify with address
};

/// Output power configuration
/// Ada: type Output_Power is (Normal_Power, Max_Power);
enum class OutputPower : std::uint8_t {
    Normal_Power, ///< Normal output power
    Max_Power     ///< Maximum output power
};

/// UART parity bit configuration
/// Ada: type Parity_Bit is (None, Odd, Even);
enum class ParityBit : std::uint8_t {
    None, ///< No parity
    Odd,  ///< Odd parity
    Even  ///< Even parity
};

/// PIO number (1-3)
/// Ada: subtype PIO_Number is Positive range 1 .. 3;
/// Note: HM-11 only has PIO0, PIO1, PIO2, PIO3 but PIO0 has system KEY
/// function and PIO1 has system LED function
using PIONumber = types::RangedInteger<int, 1, 3, detail::PIONumberTag>;

/// PIO output state
/// Ada: type PIO_Output is (Low, High);
enum class PIOOutput : std::uint8_t {
    Low,  ///< Logic low (0V)
    High  ///< Logic high (3.3V)
};

/// Module transmission power
/// Ada: type Module_Power is (Dbm_Minus_23, Dbm_Minus_6, Dbm_0, Dbm_6);
enum class ModulePower : std::int8_t {
    Dbm_Minus_23 = -23, ///< -23 dBm
    Dbm_Minus_6 = -6,   ///< -6 dBm
    Dbm_0 = 0,          ///< 0 dBm
    Dbm_6 = 6           ///< +6 dBm
};

/// UART stop bit configuration
/// Ada: type Stop_Bit is (One_Stop_Bit, Two_Stop_Bit);
enum class StopBit : std::uint8_t {
    One_Stop_Bit, ///< 1 stop bit
    Two_Stop_Bit  ///< 2 stop bits
};

/// Discovery time in seconds (1-9)
/// Ada: subtype Discovery_Time is Positive range 1 .. 9;
using DiscoveryTime = types::RangedInteger<int, 1, 9, detail::DiscoveryTimeTag>;

//==============================================================================
// HMSensor-Specific Types
//==============================================================================

/// Sensor type configuration (HMSensor only)
/// Ada: type Sensor_Type is (None, DHT11, DS18B20);
enum class SensorType : std::uint8_t {
    None,    ///< No sensor
    DHT11,   ///< DHT11 temperature/humidity sensor
    DS18B20  ///< DS18B20 temperature sensor
};

/// Device information display configuration for discovery
/// Ada: type Show_Device_Information is (Dont_Show, Show_Name, Show_RSSI, ...);
enum class ShowDeviceInformation : std::uint8_t {
    Dont_Show,          ///< Don't show device information
    Show_Name,          ///< Show device name
    Show_RSSI,          ///< Show RSSI
    Show_RSSI_And_Name  ///< Show both RSSI and name
};

/// Temperature reading value (0-120 degrees)
/// Ada: subtype Temperature_Type is Natural range 0 .. 120;
using TemperatureType = types::RangedInteger<int, 0, 120, detail::TemperatureTag>;

/// Humidity reading value (0-100 percent)
/// Ada: subtype Humidity_Type is Natural range 0 .. 100;
using HumidityType = types::RangedInteger<int, 0, 100, detail::HumidityTag>;

/// PIO collection rate in seconds (0-99)
/// Ada: type PIO_Collection_Rate is range 0 .. 99;
using PIOCollectionRate = types::RangedInteger<int, 0, 99, detail::CollectionRateTag>;

//==============================================================================
// Security and Bonding Types
//==============================================================================

/// Bond mode configuration
/// Ada: type Bond_Mode is (Not_Need_PIN, Auth_Not_Need_PIN, Auth_With_PIN, ...);
enum class BondMode : std::uint8_t {
    Not_Need_PIN,      ///< No PIN required
    Auth_Not_Need_PIN, ///< Authentication without PIN
    Auth_With_PIN,     ///< Authentication with PIN
    Auth_And_Bonded    ///< Authentication and bonded
};

/// UART sleep type configuration
/// Ada: type UART_Sleep_Type is (Can_Wake_Up_Through_UART, Shutdown_UART);
enum class UARTSleepType : std::uint8_t {
    Can_Wake_Up_Through_UART, ///< Can wake up via UART
    Shutdown_UART             ///< UART shutdown
};

//==============================================================================
// Protocol Constants
//==============================================================================

/// Maximum device name length in discovery responses
/// Ada: Max_Name_Length : constant := 248;
inline constexpr std::size_t MAX_NAME_LENGTH = 248;

/// Maximum RSSI string length in discovery responses
/// Ada: Max_RSII_Length : constant := 4;
/// Note: Ada source has typo "RSII", should be "RSSI"
inline constexpr std::size_t MAX_RSSI_LENGTH = 4;

/// Total length of discovery response message
/// Ada: Discovered_Lenght : constant := 8 + 8 + MAC_Address'Length + ...;
/// Note: Ada source has typo "Lenght", should be "Length"
inline constexpr std::size_t DISCOVERED_LENGTH =
    8 +   // "OK+DISCS" discovery hello
    8 +   // "OK+DISC:" prefix
    12 +  // MAC address
    8 +   // "OK+NAME:" prefix
    MAX_NAME_LENGTH +
    2 +   // CRLF
    8 +   // "OK+RSSI:" prefix
    MAX_RSSI_LENGTH +
    2;    // CRLF

/// Total length of iBeacon discovery response
/// Ada: Discovered_iBeacon_Lenght : constant := 8 + 8 + 32 + 10 + 12 + 4;
inline constexpr std::size_t DISCOVERED_IBEACON_LENGTH =
    8 +   // "OK+DISCS" discovery hello
    8 +   // Factory ID
    32 +  // iBeacon UUID
    10 +  // P2 (Major 4 + Minor 4 + Measured Power 2)
    12 +  // MAC
    4;    // RSSI

/// Message sent when device connects (Peripheral role)
/// Ada: When_Connected_Message : constant String := "OK+CONN";
inline constexpr std::string_view WHEN_CONNECTED_MESSAGE = "OK+CONN";

/// Message sent when device disconnects (Peripheral role)
/// Ada: When_Disconnected_Message : constant String := "OK+LOST";
inline constexpr std::string_view WHEN_DISCONNECTED_MESSAGE = "OK+LOST";

/// Maximum message length for protocol operations
/// Ada: Max_Message_Length : constant := Discovered_Lenght;
inline constexpr std::size_t MAX_MESSAGE_LENGTH = DISCOVERED_LENGTH;

} // namespace hm11
