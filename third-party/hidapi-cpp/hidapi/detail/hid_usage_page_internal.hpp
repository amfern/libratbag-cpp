#pragma once

#include <cassert>
#include <format>
#include <string_view>
#include <utility>
#include <algorithm> 

namespace hidapi::detail {


// https://usb.org/sites/default/files/hut1_7.pdf
enum class HIDUsagePageInternal : uint16_t {
  Undefined = 0,
  GenericDesktopPage = 0x01,
  SimulationControlsPage = 0x02,
  VRControlsPage = 0x03,
  SportControlsPage = 0x04,
  GameControlsPage = 0x05,
  GenericDeviceControlsPage = 0x06,
  KeyboardKeypadPage = 0x07,
  LEDPage = 0x08,
  ButtonPage = 0x09,
  OrdinalPage = 0x0A,
  TelephonyDevicePage = 0x0B,
  ConsumerPage = 0x0C,
  DigitizersPage = 0x0D,
  HapticsPage = 0x0E,
  PhysicalInputDevicePage = 0x0F,
  UnicodePage = 0x10,
  SoCPage = 0x11,
  EyeAndHeadTrackersPage = 0x12,
  Reserved = 0x13,
  AuxiliaryDisplayPage = 0x14,
  Reserved1Start = 0x15,
  Reserved1End = 0x1F,
  SensorsPage = 0x20,
  Reserved2Start = 0x21,
  Reserved2End = 0x3F,
  MedicalInstrumentPage = 0x40,
  BrailleDisplayPage = 0x41,
  Reserved3Start = 0x42,
  Reserved3End = 0x58,
  LightingAndIlluminationPage = 0x59,
  Reserved4Start = 0x5A,
  Reserved4End = 0x7A,
  MonitorPage = 0x27,
  MonitorEnumeratedPage = 0x81,
  VESAVirtualControlsPage = 0x82,
  Reserved5 = 0x83,
  PowerPage = 0x84,
  BatterySystemPage = 0x85,
  Reserved6Start = 0x86,
  Reserved6End = 0x8B,
  BarcodeScannerPage = 0x8C,
  ScalesPage = 0x8D,
  MagneticStripeReaderPage = 0x8E,
  Reserved7 = 0x8F,
  CameraControlPage = 0x90,
  ArcadePage = 0x91,
  GamingDevicePage = 0x92,
  Reserved8Start = 0x93,
  Reserved8End = 0xF1CF,
  FIDOAlliancePage = 0xF1D0,
  Reserved9Start = 0xF1D1,
  Reserved9End = 0xFEFF,
  VendorDefinedStart = 0xFF00,
  VendorDefinedEnd = 0xFFFF,
}; 


// enum class HIDUsagePageInternal : std::underlying_type_t<hid_bus_type> {
//   Unknown = HID_API_BUS_UNKNOWN,
//   // USB bus
//   //   Specifications:
//   //   https://usb.org/hid
//   USB = HID_API_BUS_USB,
//   // Bluetooth or Bluetooth LE bus
//   //    Specifications:
//   //    https://www.bluetooth.com/specifications/specs/human-interface-device-profile-1-1-1/
//   //    https://www.bluetooth.com/specifications/specs/hid-service-1-0/
//   //    https://www.bluetooth.com/specifications/specs/hid-over-gatt-profile-1-0/
//   Bluetooth = HID_API_BUS_BLUETOOTH,
//   // I2C bus
//   //     Specifications:
//   //     https://docs.microsoft.com/previous-versions/windows/hardware/design/dn642101(v=vs.85)
//   I2C = HID_API_BUS_I2C,
//   // SPI bus
//   //   Specifications: https://www.microsoft.com/download/details.aspx?id=103325
//   SPI = HID_API_BUS_SPI,
// };

// // This function is not actually called by anything, it's only used to verify
// // all enum classes are acounted for and prevent future situation where new enum
// // is added. in C++26 we would be able to use reflection to acheive same
// // validation instead
// inline constexpr HIDUsagePageInternal c_hid_bus_type_to_HidBusType(hid_bus_type type) {
//   switch (type) {
//     case HID_API_BUS_UNKNOWN:
//       return HIDUsagePageInternal::Unknown;
//     case HID_API_BUS_USB:
//       return HIDUsagePageInternal::USB;
//     case HID_API_BUS_BLUETOOTH:
//       return HIDUsagePageInternal::Bluetooth;
//     case HID_API_BUS_I2C:
//       return HIDUsagePageInternal::I2C;
//     case HID_API_BUS_SPI:
//       return HIDUsagePageInternal::SPI;
//   }

//   assert(false && "shouldn't reach here, the hid_bus_type has changed");

//   return HIDUsagePageInternal::Unknown;
// }

constexpr bool is_hid_user_page_reserved_range(HIDUsagePageInternal usage_page) {
  static std::pair<HIDUsagePageInternal, HIDUsagePageInternal> reserved_ranges[] = {
    {HIDUsagePageInternal::Reserved1Start, HIDUsagePageInternal::Reserved1End},
    {HIDUsagePageInternal::Reserved2Start, HIDUsagePageInternal::Reserved2End},
    {HIDUsagePageInternal::Reserved3Start, HIDUsagePageInternal::Reserved3End},
    {HIDUsagePageInternal::Reserved4Start, HIDUsagePageInternal::Reserved4End},
    {HIDUsagePageInternal::Reserved5, HIDUsagePageInternal::Reserved5},
    {HIDUsagePageInternal::Reserved6Start, HIDUsagePageInternal::Reserved6End},
    {HIDUsagePageInternal::Reserved7, HIDUsagePageInternal::Reserved7},
    {HIDUsagePageInternal::Reserved8Start, HIDUsagePageInternal::Reserved8End},
    {HIDUsagePageInternal::Reserved9Start, HIDUsagePageInternal::Reserved9End},
  };

  return std::ranges::any_of(reserved_ranges, [usage_page](auto reserved_range) -> bool {
    return usage_page >= reserved_range.first && usage_page <= reserved_range.second; 
  });
}

constexpr bool is_hid_user_page_vendor_range(HIDUsagePageInternal usage_page) {
  return usage_page >= HIDUsagePageInternal::VendorDefinedStart && usage_page <= HIDUsagePageInternal::VendorDefinedEnd;
}

// with c++26 we can use reflections instead of manual switch case
// helper function to convery bus_type_to_string, a function that is hidden from
// API user, but used internally during std::format
inline constexpr std::string_view hid_user_page_to_string(HIDUsagePageInternal usage_page) {
  switch (usage_page) {
      case HIDUsagePageInternal::Undefined:
        return std::string_view("Undefined");
      case HIDUsagePageInternal::GenericDesktopPage:
        return std::string_view("GenericDesktopPage");
      case HIDUsagePageInternal::SimulationControlsPage:
        return std::string_view("SimulationControlsPage");
      case HIDUsagePageInternal::VRControlsPage:
        return std::string_view("VRControlsPage");
      case HIDUsagePageInternal::SportControlsPage:
        return std::string_view("SportControlsPage");
      case HIDUsagePageInternal::GameControlsPage:
        return std::string_view("GameControlsPage");
      case HIDUsagePageInternal::GenericDeviceControlsPage:
        return std::string_view("GenericDeviceControlsPage");
      case HIDUsagePageInternal::KeyboardKeypadPage:
        return std::string_view("KeyboardKeypadPage");
      case HIDUsagePageInternal::LEDPage:
        return std::string_view("LEDPage");
      case HIDUsagePageInternal::ButtonPage:
        return std::string_view("ButtonPage");
      case HIDUsagePageInternal::OrdinalPage:
        return std::string_view("OrdinalPage");
      case HIDUsagePageInternal::TelephonyDevicePage:
        return std::string_view("TelephonyDevicePage");
      case HIDUsagePageInternal::ConsumerPage:
        return std::string_view("ConsumerPage");
      case HIDUsagePageInternal::DigitizersPage:
        return std::string_view("DigitizersPage");
      case HIDUsagePageInternal::HapticsPage:
        return std::string_view("HapticsPage");
      case HIDUsagePageInternal::PhysicalInputDevicePage:
        return std::string_view("PhysicalInputDevicePage");
      case HIDUsagePageInternal::UnicodePage:
        return std::string_view("UnicodePage");
      case HIDUsagePageInternal::SoCPage:
        return std::string_view("SoCPage");
      case HIDUsagePageInternal::EyeAndHeadTrackersPage:
        return std::string_view("EyeAndHeadTrackersPage");
      case HIDUsagePageInternal::Reserved:
        return std::string_view("Reserved");
      case HIDUsagePageInternal::AuxiliaryDisplayPage:
        return std::string_view("AuxiliaryDisplayPage");
      case HIDUsagePageInternal::Reserved1Start:
        break;
      case HIDUsagePageInternal::Reserved1End:
        break;
      case HIDUsagePageInternal::SensorsPage:
        return std::string_view("SensorsPage");;
      case HIDUsagePageInternal::Reserved2Start:
        break;
      case HIDUsagePageInternal::Reserved2End:
        break;
      case HIDUsagePageInternal::MedicalInstrumentPage:
        return std::string_view("MedicalInstrumentPage");;
      case HIDUsagePageInternal::BrailleDisplayPage:
        return std::string_view("BrailleDisplayPage");;
      case HIDUsagePageInternal::Reserved3Start:
        break;
      case HIDUsagePageInternal::Reserved3End:
        break;
      case HIDUsagePageInternal::LightingAndIlluminationPage:
        return std::string_view("LightingAndIlluminationPage");;
      case HIDUsagePageInternal::Reserved4Start:
        break;
      case HIDUsagePageInternal::Reserved4End:
        break;
      case HIDUsagePageInternal::MonitorPage:
        return std::string_view("MonitorPage");;
      case HIDUsagePageInternal::MonitorEnumeratedPage:
        return std::string_view("MonitorEnumeratedPage");;
      case HIDUsagePageInternal::VESAVirtualControlsPage:
        return std::string_view("VESAVirtualControlsPage");;
      case HIDUsagePageInternal::Reserved5:
        break;
      case HIDUsagePageInternal::PowerPage:
        return std::string_view("PowerPage");;
      case HIDUsagePageInternal::BatterySystemPage:
        return std::string_view("BatterySystemPage");;
      case HIDUsagePageInternal::Reserved6Start:
        break;
      case HIDUsagePageInternal::Reserved6End:
        break;
      case HIDUsagePageInternal::BarcodeScannerPage:
        return std::string_view("BarcodeScannerPage");;
      case HIDUsagePageInternal::ScalesPage:
        return std::string_view("ScalesPage");;
      case HIDUsagePageInternal::MagneticStripeReaderPage:
        return std::string_view("MagneticStripeReaderPage");;
      case HIDUsagePageInternal::Reserved7:
        break;
      case HIDUsagePageInternal::CameraControlPage:
        return std::string_view("CameraControlPage");;
      case HIDUsagePageInternal::ArcadePage:
        return std::string_view("ArcadePage");;
      case HIDUsagePageInternal::GamingDevicePage:
        return std::string_view("GamingDevicePage");;
      case HIDUsagePageInternal::Reserved8Start:
        break;
      case HIDUsagePageInternal::Reserved8End:
        break;
      case HIDUsagePageInternal::FIDOAlliancePage:
        return std::string_view("FIDOAlliancePage");;
      case HIDUsagePageInternal::Reserved9Start:
        break;
      case HIDUsagePageInternal::Reserved9End:
        break;
      case HIDUsagePageInternal::VendorDefinedStart:
        break;
      case HIDUsagePageInternal::VendorDefinedEnd:
        break;
  }

  if (is_hid_user_page_reserved_range(usage_page)) {
    return std::string_view("Reserved");
  }

  if (is_hid_user_page_vendor_range(usage_page)) {
    return std::string_view("VendorDefined");
  }

  return std::string_view("Unknown");
}

}  // namespace hidapi::detail

namespace std {

template <>
struct formatter<hidapi::detail::HIDUsagePageInternal> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator
  format(hidapi::detail::HIDUsagePageInternal const& bus_type, FormatContext& ctx) const {
    auto name = hidapi::detail::hid_user_page_to_string(bus_type);
    return format_to(ctx.out(), "{}", name);
  }
};
}  // namespace std
