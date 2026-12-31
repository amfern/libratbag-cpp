#pragma once

#include <algorithm>
#include <cassert>
#include <format>
#include <string_view>
#include <utility>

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
  AuxiliaryDisplayPage = 0x14,
  // 0x15-0x1F Reserved
  SensorsPage = 0x20,
  // 0x21-0x3F Reserved
  MedicalInstrumentPage = 0x40,
  BrailleDisplayPage = 0x41,
  // 0x42-0x58 Reserved
  LightingAndIlluminationPage = 0x59,
  // 0x5A-0x7A Reserved
  MonitorPage = 0x27,
  MonitorEnumeratedPage = 0x81,
  VESAVirtualControlsPage = 0x82,
  // 0x83 Reserved
  PowerPage = 0x84,
  BatterySystemPage = 0x85,
  // 0x86-0x8B Reserved
  BarcodeScannerPage = 0x8C,
  ScalesPage = 0x8D,
  MagneticStripeReaderPage = 0x8E,
  // 0x8F Reserved
  CameraControlPage = 0x90,
  ArcadePage = 0x91,
  GamingDevicePage = 0x92,
  // 0x93-0xF1CF Reserved
  FIDOAlliancePage = 0xF1D0,
  // 0xF1D1-0xFEFF Reserved
  VendorDefined = 0xFF00, // - 0xFFFF
};

constexpr bool is_hid_user_page_vendor_range(HIDUsagePageInternal usage_page) {
  return usage_page >= HIDUsagePageInternal::VendorDefined;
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
    case HIDUsagePageInternal::AuxiliaryDisplayPage:
      return std::string_view("AuxiliaryDisplayPage");
    case HIDUsagePageInternal::SensorsPage:
      return std::string_view("SensorsPage");
    case HIDUsagePageInternal::MedicalInstrumentPage:
      return std::string_view("MedicalInstrumentPage");
    case HIDUsagePageInternal::BrailleDisplayPage:
      return std::string_view("BrailleDisplayPage");
    case HIDUsagePageInternal::LightingAndIlluminationPage:
      return std::string_view("LightingAndIlluminationPage");
    case HIDUsagePageInternal::MonitorPage:
      return std::string_view("MonitorPage");
    case HIDUsagePageInternal::MonitorEnumeratedPage:
      return std::string_view("MonitorEnumeratedPage");
    case HIDUsagePageInternal::VESAVirtualControlsPage:
      return std::string_view("VESAVirtualControlsPage");
    case HIDUsagePageInternal::PowerPage:
      return std::string_view("PowerPage");
    case HIDUsagePageInternal::BatterySystemPage:
      return std::string_view("BatterySystemPage");
    case HIDUsagePageInternal::BarcodeScannerPage:
      return std::string_view("BarcodeScannerPage");
    case HIDUsagePageInternal::ScalesPage:
      return std::string_view("ScalesPage");
    case HIDUsagePageInternal::MagneticStripeReaderPage:
      return std::string_view("MagneticStripeReaderPage");
    case HIDUsagePageInternal::CameraControlPage:
      return std::string_view("CameraControlPage");
    case HIDUsagePageInternal::ArcadePage:
      return std::string_view("ArcadePage");
    case HIDUsagePageInternal::GamingDevicePage:
      return std::string_view("GamingDevicePage");
    case HIDUsagePageInternal::FIDOAlliancePage:
      return std::string_view("FIDOAlliancePage");
    case HIDUsagePageInternal::VendorDefined:
  }

  if (is_hid_user_page_vendor_range(usage_page)) {
    return std::string_view("VendorDefined");
  }

  return std::string_view("Reserved");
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
