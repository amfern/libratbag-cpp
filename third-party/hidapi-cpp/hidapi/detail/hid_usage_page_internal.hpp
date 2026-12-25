#pragma once

#include <cassert>
#include <format>
#include <string_view>

namespace hidapi::detail {


// https://usb.org/sites/default/files/hut1_7.pdf
enum class HIDUsagePage : uint16_t {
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


// enum class HidBusTypeInternal : std::underlying_type_t<hid_bus_type> {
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
// inline constexpr HidBusTypeInternal c_hid_bus_type_to_HidBusType(hid_bus_type type) {
//   switch (type) {
//     case HID_API_BUS_UNKNOWN:
//       return HidBusTypeInternal::Unknown;
//     case HID_API_BUS_USB:
//       return HidBusTypeInternal::USB;
//     case HID_API_BUS_BLUETOOTH:
//       return HidBusTypeInternal::Bluetooth;
//     case HID_API_BUS_I2C:
//       return HidBusTypeInternal::I2C;
//     case HID_API_BUS_SPI:
//       return HidBusTypeInternal::SPI;
//   }

//   assert(false && "shouldn't reach here, the hid_bus_type has changed");

//   return HidBusTypeInternal::Unknown;
// }

// with c++26 we can use reflections instead of manual switch case
// helper function to convery bus_type_to_string, a function that is hidden from
// API user, but used internally during std::format
inline constexpr std::string_view hid_page_to_string(HIDUsagePage usage_page) {
  switch (bus_type) {
      case HidBusTypeInternal::Undefined:
        return std::string_view("Undefined")
      case HidBusTypeInternal::GenericDesktopPage:
        return std::string_view("GenericDesktopPage")
      case HidBusTypeInternal::SimulationControlsPage:
        return std::string_view("SimulationControlsPage")
      case HidBusTypeInternal::VRControlsPage:
        return std::string_view("VRControlsPage")
      case HidBusTypeInternal::SportControlsPage:
        return std::string_view("SportControlsPage")
      case HidBusTypeInternal::GameControlsPage:
        return std::string_view("GameControlsPage")
      case HidBusTypeInternal::GenericDeviceControlsPage:
        return std::string_view("GenericDeviceControlsPage")
      case HidBusTypeInternal::KeyboardKeypadPage:
        return std::string_view("KeyboardKeypadPage")
      case HidBusTypeInternal::LEDPage:
        return std::string_view("LEDPage")
      case HidBusTypeInternal::ButtonPage:
        return std::string_view("ButtonPage")
      case HidBusTypeInternal::OrdinalPage:
        return std::string_view("OrdinalPage")
      case HidBusTypeInternal::TelephonyDevicePage:
        return std::string_view("TelephonyDevicePage")
      case HidBusTypeInternal::ConsumerPage:
        return std::string_view("ConsumerPage")
      case HidBusTypeInternal::DigitizersPage:
        return std::string_view("DigitizersPage")
      case HidBusTypeInternal::HapticsPage:
        return std::string_view("HapticsPage")
      case HidBusTypeInternal::PhysicalInputDevicePage:
        return std::string_view("PhysicalInputDevicePage")
      case HidBusTypeInternal::UnicodePage:
        return std::string_view("UnicodePage")
      case HidBusTypeInternal::SoCPage:
        return std::string_view("SoCPage")
      case HidBusTypeInternal::EyeAndHeadTrackersPage:
        return std::string_view("EyeAndHeadTrackersPage")
      case HidBusTypeInternal::Reserved:
        return std::string_view("Reserved")
      case HidBusTypeInternal::AuxiliaryDisplayPage:
        return std::string_view("AuxiliaryDisplayPage")
      case HidBusTypeInternal::Reserved1Start:
        break;
      case HidBusTypeInternal::Reserved1End:
        break;
      case HidBusTypeInternal::SensorsPage:
        return std::string_view("SensorsPage");
      case HidBusTypeInternal::Reserved2Start:
        break;
      case HidBusTypeInternal::Reserved2End:
        break;
      case HidBusTypeInternal::MedicalInstrumentPage:
        return std::string_view("MedicalInstrumentPage");
      case HidBusTypeInternal::BrailleDisplayPage:
        return std::string_view("BrailleDisplayPage");
      case HidBusTypeInternal::Reserved3Start:
        break;
      case HidBusTypeInternal::Reserved3End:
        break;
      case HidBusTypeInternal::LightingAndIlluminationPage:
        return std::string_view("LightingAndIlluminationPage");
      case HidBusTypeInternal::Reserved4Start:
        break;
      case HidBusTypeInternal::Reserved4End:
        break;
      case HidBusTypeInternal::MonitorPage:
        return std::string_view("MonitorPage");
      case HidBusTypeInternal::MonitorEnumeratedPage:
        return std::string_view("MonitorEnumeratedPage");
      case HidBusTypeInternal::VESAVirtualControlsPage:
        return std::string_view("VESAVirtualControlsPage");
      case HidBusTypeInternal::Reserved5:
        break;
      case HidBusTypeInternal::PowerPage:
        return std::string_view("PowerPage");
      case HidBusTypeInternal::BatterySystemPage:
        return std::string_view("BatterySystemPage");
      case HidBusTypeInternal::Reserved6Start:
        break;
      case HidBusTypeInternal::Reserved6End:
        break;
      case HidBusTypeInternal::BarcodeScannerPage:
        return std::string_view("BarcodeScannerPage");
      case HidBusTypeInternal::ScalesPage:
        return std::string_view("ScalesPage");
      case HidBusTypeInternal::MagneticStripeReaderPage:
        return std::string_view("MagneticStripeReaderPage");
      case HidBusTypeInternal::Reserved7:
        break;
      case HidBusTypeInternal::CameraControlPage:
        return std::string_view("CameraControlPage");
      case HidBusTypeInternal::ArcadePage:
        return std::string_view("ArcadePage");
      case HidBusTypeInternal::GamingDevicePage:
        return std::string_view("GamingDevicePage");
      case HidBusTypeInternal::Reserved8Start:
        break;
      case HidBusTypeInternal::Reserved8End:
        break;
      case HidBusTypeInternal::FIDOAlliancePage:
        return std::string_view("FIDOAlliancePage");
      case HidBusTypeInternal::Reserved9Start:
        break;
      case HidBusTypeInternal::Reserved9End:
        break;
      case HidBusTypeInternal::VendorDefinedStart:
        break;
      case HidBusTypeInternal::VendorDefinedEnd:
        break;
  }

  if (HidBusTypeInternal::Reserved1Start > bus_type > HidBusTypeInternal::Reserved1End ||
    HidBusTypeInternal::Reserved2Start > bus_type > HidBusTypeInternal::Reserved2End ||
    HidBusTypeInternal::Reserved3Start > bus_type > HidBusTypeInternal::Reserved3End ||
    HidBusTypeInternal::Reserved4Start > bus_type > HidBusTypeInternal::Reserved4End ||
    bus_type == HidBusTypeInternal::Reserved5 ||
    HidBusTypeInternal::Reserved6Start > bus_type > HidBusTypeInternal::Reserved6End ||
    bus_type == HidBusTypeInternal::Reserved7 ||
    HidBusTypeInternal::Reserved8Start > bus_type > HidBusTypeInternal::Reserved8End ||
    HidBusTypeInternal::Reserved9Start > bus_type > HidBusTypeInternal::Reserved9End ||
     ) {
    return std::string_view("Reserved");
  }

  if (HidBusTypeInternal::VendorDefinedStart > bus_type > HidBusTypeInternal::VendorDefinedEnd) {
    return std::string_view("VendorDefined");
  }

  return std::string_view("Unknown");
}

}  // namespace hidapi::detail

namespace std {

template <>
struct formatter<hidapi::detail::HidBusTypeInternal> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator
  format(hidapi::detail::HidBusTypeInternal const& bus_type, FormatContext& ctx) const {
    auto name = hidapi::detail::bus_type_to_string(bus_type);
    return format_to(ctx.out(), "{}", name);
  }
};
}  // namespace std
