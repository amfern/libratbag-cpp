#pragma once

#include <algorithm>
#include <cassert>
#include <format>
#include <string_view>
#include <utility>

namespace hidapi::detail {

// https://usb.org/sites/default/files/hut1_7.pdf
enum class UsagePageInternal : uint16_t {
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

constexpr bool is_hid_user_page_reserved_range(UsagePageInternal usage_page) {
  static std::pair<UsagePageInternal, UsagePageInternal> reserved_ranges[] = {
      {UsagePageInternal::Reserved1Start, UsagePageInternal::Reserved1End},
      {UsagePageInternal::Reserved2Start, UsagePageInternal::Reserved2End},
      {UsagePageInternal::Reserved3Start, UsagePageInternal::Reserved3End},
      {UsagePageInternal::Reserved4Start, UsagePageInternal::Reserved4End},
      {UsagePageInternal::Reserved5, UsagePageInternal::Reserved5},
      {UsagePageInternal::Reserved6Start, UsagePageInternal::Reserved6End},
      {UsagePageInternal::Reserved7, UsagePageInternal::Reserved7},
      {UsagePageInternal::Reserved8Start, UsagePageInternal::Reserved8End},
      {UsagePageInternal::Reserved9Start, UsagePageInternal::Reserved9End},
  };

  return std::ranges::any_of(reserved_ranges, [usage_page](auto reserved_range) -> bool {
    return usage_page >= reserved_range.first && usage_page <= reserved_range.second;
  });
}

constexpr bool is_hid_user_page_vendor_range(UsagePageInternal usage_page) {
  return usage_page >= UsagePageInternal::VendorDefinedStart && usage_page <= UsagePageInternal::VendorDefinedEnd;
}

// with c++26 we can use reflections instead of manual switch case
// helper function to convery bus_type_to_string, a function that is hidden from
// API user, but used internally during std::format
inline constexpr std::string_view hid_user_page_to_string(UsagePageInternal usage_page) {
  switch (usage_page) {
    case UsagePageInternal::Undefined:
      return std::string_view("Undefined");
    case UsagePageInternal::GenericDesktopPage:
      return std::string_view("GenericDesktopPage");
    case UsagePageInternal::SimulationControlsPage:
      return std::string_view("SimulationControlsPage");
    case UsagePageInternal::VRControlsPage:
      return std::string_view("VRControlsPage");
    case UsagePageInternal::SportControlsPage:
      return std::string_view("SportControlsPage");
    case UsagePageInternal::GameControlsPage:
      return std::string_view("GameControlsPage");
    case UsagePageInternal::GenericDeviceControlsPage:
      return std::string_view("GenericDeviceControlsPage");
    case UsagePageInternal::KeyboardKeypadPage:
      return std::string_view("KeyboardKeypadPage");
    case UsagePageInternal::LEDPage:
      return std::string_view("LEDPage");
    case UsagePageInternal::ButtonPage:
      return std::string_view("ButtonPage");
    case UsagePageInternal::OrdinalPage:
      return std::string_view("OrdinalPage");
    case UsagePageInternal::TelephonyDevicePage:
      return std::string_view("TelephonyDevicePage");
    case UsagePageInternal::ConsumerPage:
      return std::string_view("ConsumerPage");
    case UsagePageInternal::DigitizersPage:
      return std::string_view("DigitizersPage");
    case UsagePageInternal::HapticsPage:
      return std::string_view("HapticsPage");
    case UsagePageInternal::PhysicalInputDevicePage:
      return std::string_view("PhysicalInputDevicePage");
    case UsagePageInternal::UnicodePage:
      return std::string_view("UnicodePage");
    case UsagePageInternal::SoCPage:
      return std::string_view("SoCPage");
    case UsagePageInternal::EyeAndHeadTrackersPage:
      return std::string_view("EyeAndHeadTrackersPage");
    case UsagePageInternal::Reserved:
      return std::string_view("Reserved");
    case UsagePageInternal::AuxiliaryDisplayPage:
      return std::string_view("AuxiliaryDisplayPage");
    case UsagePageInternal::Reserved1Start:
      break;
    case UsagePageInternal::Reserved1End:
      break;
    case UsagePageInternal::SensorsPage:
      return std::string_view("SensorsPage");
    case UsagePageInternal::Reserved2Start:
      break;
    case UsagePageInternal::Reserved2End:
      break;
    case UsagePageInternal::MedicalInstrumentPage:
      return std::string_view("MedicalInstrumentPage");
    case UsagePageInternal::BrailleDisplayPage:
      return std::string_view("BrailleDisplayPage");
    case UsagePageInternal::Reserved3Start:
      break;
    case UsagePageInternal::Reserved3End:
      break;
    case UsagePageInternal::LightingAndIlluminationPage:
      return std::string_view("LightingAndIlluminationPage");
    case UsagePageInternal::Reserved4Start:
      break;
    case UsagePageInternal::Reserved4End:
      break;
    case UsagePageInternal::MonitorPage:
      return std::string_view("MonitorPage");
    case UsagePageInternal::MonitorEnumeratedPage:
      return std::string_view("MonitorEnumeratedPage");
    case UsagePageInternal::VESAVirtualControlsPage:
      return std::string_view("VESAVirtualControlsPage");
    case UsagePageInternal::Reserved5:
      break;
    case UsagePageInternal::PowerPage:
      return std::string_view("PowerPage");
    case UsagePageInternal::BatterySystemPage:
      return std::string_view("BatterySystemPage");
    case UsagePageInternal::Reserved6Start:
      break;
    case UsagePageInternal::Reserved6End:
      break;
    case UsagePageInternal::BarcodeScannerPage:
      return std::string_view("BarcodeScannerPage");
    case UsagePageInternal::ScalesPage:
      return std::string_view("ScalesPage");
    case UsagePageInternal::MagneticStripeReaderPage:
      return std::string_view("MagneticStripeReaderPage");
    case UsagePageInternal::Reserved7:
      break;
    case UsagePageInternal::CameraControlPage:
      return std::string_view("CameraControlPage");
    case UsagePageInternal::ArcadePage:
      return std::string_view("ArcadePage");
    case UsagePageInternal::GamingDevicePage:
      return std::string_view("GamingDevicePage");
    case UsagePageInternal::Reserved8Start:
      break;
    case UsagePageInternal::Reserved8End:
      break;
    case UsagePageInternal::FIDOAlliancePage:
      return std::string_view("FIDOAlliancePage");
    case UsagePageInternal::Reserved9Start:
      break;
    case UsagePageInternal::Reserved9End:
      break;
    case UsagePageInternal::VendorDefinedStart:
      break;
    case UsagePageInternal::VendorDefinedEnd:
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
struct formatter<hidapi::detail::UsagePageInternal> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator
  format(hidapi::detail::UsagePageInternal const& bus_type, FormatContext& ctx) const {
    auto name = hidapi::detail::hid_user_page_to_string(bus_type);
    return format_to(ctx.out(), "{}", name);
  }
};
}  // namespace std
