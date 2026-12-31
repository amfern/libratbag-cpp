#pragma once

#include <algorithm>
#include <cassert>
#include <format>
#include <string_view>
#include <utility>

namespace hidapi::detail {

// https://usb.org/sites/default/files/hut1_7.pdf
enum class HIDUsagePageGenericDesktopInternal : uint16_t {
  Undefined = 0x00,
  Pointer = 0x01,
  Mouse = 0x02,
  // 0x03-0x03 Reserved
  Joystick = 0x04,
  Gamepad = 0x05,
  Keyboard = 0x06,
  Keypad = 0x07,
  MultiAxisController = 0x08,
  TabletPCSystemControls = 0x09,
  WaterCoolingDevice = 0x0A,
  ComputerChassisDevice = 0x0B,
  WirelessRadioControls = 0x0C,
  PortableDeviceControl = 0x0D,
  SystemMultiAxisController = 0x0E,
  SpatialController = 0x0F,
  AssistiveControl = 0x10,
  DeviceDock = 0x11,
  DockableDevice = 0x12,
  CallStateManagementControl = 0x13,
  // 0x14-0x2F Reserved
  X = 0x30,
  Y = 0x31,
  Z = 0x32,
  Rx = 0x33,
  Ry = 0x34,
  Rz = 0x35,
  Slider = 0x36,
  Dial = 0x37,
  Wheel = 0x38,
  HatSwitch = 0x39,
  CountedBuffer = 0x3A,
  ByteCount = 0x3B,
  MotionWakeup = 0x3C,
  Start = 0x3D,
  Select = 0x3E,
  // 0x3F Reserved
  Vx = 0x40,
  Vy = 0x41,
  Vz = 0x42,
  Vbrx = 0x43,
  Vbry = 0x44,
  Vbrz = 0x45,
  Vno = 0x46,
  FeatureNotification = 0x47,
  ResolutionMultiplier = 0x48,
  Qx = 0x49,
  Qy = 0x4A,
  Qz = 0x4B,
  Qw = 0x4C,
  // 0x4D-0x7F Reserved
  SystemControl = 0x80,
  SystemPowerDown = 0x81,
  SystemSleep = 0x82,
  SystemWakeUp = 0x83,
  SystemContextMenu = 0x84,
  SystemMainMenu = 0x85,
  SystemAppMenu = 0x86,
  SystemMenuHelp = 0x87,
  SystemMenuExit = 0x88,
  SystemMenuSelect = 0x89,
  SystemMenuRight = 0x8A,
  SystemMenuLeft = 0x8B,
  SystemMenuUp = 0x8C,
  SystemMenuDown = 0x8D,
  SystemColdRestart = 0x8E,
  SystemWarmRestart = 0x8F,
  DPadUp = 0x90,
  DPadDown = 0x91,
  DPadRight = 0x92,
  DPadLeft = 0x93,
  IndexTrigger = 0x94,
  PalmTrigger = 0x95,
  Thumbstick = 0x96,
  SystemFunctionShift = 0x97,
  SystemFunctionShiftLock = 0x98,
  SystemFunctionShiftLockIndicator = 0x99,
  SystemDismissNotification = 0x9A,
  SystemDoNotDisturb = 0x9B,
  // 0x9C-0x9F Reserved
  SystemDock = 0xA0,
  SystemUndock = 0xA1,
  SystemSetup = 0xA2,
  SystemBreak = 0xA3,
  SystemDebuggerBreak = 0xA4,
  ApplicationBreak = 0xA5,
  ApplicationDebuggerBreak = 0xA6,
  SystemSpeakerMute = 0xA7,
  SystemHibernate = 0xA8,
  SystemMicrophoneMute = 0xA9,
  SystemAccessibilityBinding = 0xAA,
  // 0xAB-0xAF Reserved
  SystemDisplayInvert = 0xB0,
  SystemDisplayInternal = 0xB1,
  SystemDisplayExternal = 0xB2,
  SystemDisplayBoth = 0xB3,
  SystemDisplayDual = 0xB4,
  SystemDisplayToggleIntExtMode = 0xB5,
  SystemDisplaySwapPrimarySecondary = 0xB6,
  SystemDisplayToggleLCDAutoscale = 0xB7,
  // 0xB8-0xBF Reserved
  SensorZone = 0xC0,
  RPM = 0xC1,
  CoolantLevel = 0xC2,
  CoolantCriticalLevel = 0xC3,
  CoolantPump = 0xC4,
  ChassisEnclosure = 0xC5,
  WirelessRadioButton = 0xC6,
  WirelessRadioLED = 0xC7,
  WirelessRadioSliderSwitch = 0xC8,
  SystemDisplayRotationLockButton = 0xC9,
  SystemDisplayRotationLockSliderSwitch = 0xCA,
  ControlEnable = 0xCB,
  // 0xCC-0xCF Reserved
  DockableDeviceUniqueID = 0xD0,
  DockableDeviceVendorID = 0xD1,
  DockableDevicePrimaryUsagePage = 0xD2,
  DockableDevicePrimaryUsageID = 0xD3,
  DockableDeviceDockingState = 0xD4,
  DockableDeviceDisplayOcclusion = 0xD5,
  DockableDeviceObjectType = 0xD6,
  // 0xD7-0xDF Reserved
  CallActiveLED = 0xE0,
  CallMuteToggle = 0xE1,
  CallMuteLED = 0xE2,
  // 0xE3-0xFFFF Reserved
};

// with c++26 we can use reflections instead of manual switch case
// helper function to convery bus_type_to_string, a function that is hidden from
// API user, but used internally during std::format
inline constexpr std::string_view hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal usage_page_generic) {
  switch (usage_page_generic) {
    case HIDUsagePageGenericDesktopInternal::Undefined:
      return std::string_view("Undefined");
    case HIDUsagePageGenericDesktopInternal::Pointer:
      return std::string_view("Pointer");
    case HIDUsagePageGenericDesktopInternal::Mouse:
      return std::string_view("Mouse");
    case HIDUsagePageGenericDesktopInternal::Joystick:
      return std::string_view("Joystick");
    case HIDUsagePageGenericDesktopInternal::Gamepad:
      return std::string_view("Gamepad");
    case HIDUsagePageGenericDesktopInternal::Keyboard:
      return std::string_view("Keyboard");
    case HIDUsagePageGenericDesktopInternal::Keypad:
      return std::string_view("Keypad");
    case HIDUsagePageGenericDesktopInternal::MultiAxisController:
      return std::string_view("MultiAxisController");
    case HIDUsagePageGenericDesktopInternal::TabletPCSystemControls:
      return std::string_view("TabletPCSystemControls");
    case HIDUsagePageGenericDesktopInternal::WaterCoolingDevice:
      return std::string_view("WaterCoolingDevice");
    case HIDUsagePageGenericDesktopInternal::ComputerChassisDevice:
      return std::string_view("ComputerChassisDevice");
    case HIDUsagePageGenericDesktopInternal::WirelessRadioControls:
      return std::string_view("WirelessRadioControls");
    case HIDUsagePageGenericDesktopInternal::PortableDeviceControl:
      return std::string_view("PortableDeviceControl");
    case HIDUsagePageGenericDesktopInternal::SystemMultiAxisController:
      return std::string_view("SystemMultiAxisController");
    case HIDUsagePageGenericDesktopInternal::SpatialController:
      return std::string_view("SpatialController");
    case HIDUsagePageGenericDesktopInternal::AssistiveControl:
      return std::string_view("AssistiveControl");
    case HIDUsagePageGenericDesktopInternal::DeviceDock:
      return std::string_view("DeviceDock");
    case HIDUsagePageGenericDesktopInternal::DockableDevice:
      return std::string_view("DockableDevice");
    case HIDUsagePageGenericDesktopInternal::CallStateManagementControl:
      return std::string_view("CallStateManagementControl");
    case HIDUsagePageGenericDesktopInternal::X:
      return std::string_view("X");
    case HIDUsagePageGenericDesktopInternal::Y:
      return std::string_view("Y");
    case HIDUsagePageGenericDesktopInternal::Z:
      return std::string_view("Z");
    case HIDUsagePageGenericDesktopInternal::Rx:
      return std::string_view("Rx");
    case HIDUsagePageGenericDesktopInternal::Ry:
      return std::string_view("Ry");
    case HIDUsagePageGenericDesktopInternal::Rz:
      return std::string_view("Rz");
    case HIDUsagePageGenericDesktopInternal::Slider:
      return std::string_view("Slider");
    case HIDUsagePageGenericDesktopInternal::Dial:
      return std::string_view("Dial");
    case HIDUsagePageGenericDesktopInternal::Wheel:
      return std::string_view("Wheel");
    case HIDUsagePageGenericDesktopInternal::HatSwitch:
      return std::string_view("HatSwitch");
    case HIDUsagePageGenericDesktopInternal::CountedBuffer:
      return std::string_view("CountedBuffer");
    case HIDUsagePageGenericDesktopInternal::ByteCount:
      return std::string_view("ByteCount");
    case HIDUsagePageGenericDesktopInternal::MotionWakeup:
      return std::string_view("MotionWakeup");
    case HIDUsagePageGenericDesktopInternal::Start:
      return std::string_view("Start");
    case HIDUsagePageGenericDesktopInternal::Select:
      return std::string_view("Select");
    case HIDUsagePageGenericDesktopInternal::Vx:
      return std::string_view("Vx");
    case HIDUsagePageGenericDesktopInternal::Vy:
      return std::string_view("Vy");
    case HIDUsagePageGenericDesktopInternal::Vz:
      return std::string_view("Vz");
    case HIDUsagePageGenericDesktopInternal::Vbrx:
      return std::string_view("Vbrx");
    case HIDUsagePageGenericDesktopInternal::Vbry:
      return std::string_view("Vbry");
    case HIDUsagePageGenericDesktopInternal::Vbrz:
      return std::string_view("Vbrz");
    case HIDUsagePageGenericDesktopInternal::Vno:
      return std::string_view("Vno");
    case HIDUsagePageGenericDesktopInternal::FeatureNotification:
      return std::string_view("FeatureNotification");
    case HIDUsagePageGenericDesktopInternal::ResolutionMultiplier:
      return std::string_view("ResolutionMultiplier");
    case HIDUsagePageGenericDesktopInternal::Qx:
      return std::string_view("Qx");
    case HIDUsagePageGenericDesktopInternal::Qy:
      return std::string_view("Qy");
    case HIDUsagePageGenericDesktopInternal::Qz:
      return std::string_view("Qz");
    case HIDUsagePageGenericDesktopInternal::Qw:
      return std::string_view("Qw");
    case HIDUsagePageGenericDesktopInternal::SystemControl:
      return std::string_view("SystemControl");
    case HIDUsagePageGenericDesktopInternal::SystemPowerDown:
      return std::string_view("SystemPowerDown");
    case HIDUsagePageGenericDesktopInternal::SystemSleep:
      return std::string_view("SystemSleep");
    case HIDUsagePageGenericDesktopInternal::SystemWakeUp:
      return std::string_view("SystemWakeUp");
    case HIDUsagePageGenericDesktopInternal::SystemContextMenu:
      return std::string_view("SystemContextMenu");
    case HIDUsagePageGenericDesktopInternal::SystemMainMenu:
      return std::string_view("SystemMainMenu");
    case HIDUsagePageGenericDesktopInternal::SystemAppMenu:
      return std::string_view("SystemAppMenu");
    case HIDUsagePageGenericDesktopInternal::SystemMenuHelp:
      return std::string_view("SystemMenuHelp");
    case HIDUsagePageGenericDesktopInternal::SystemMenuExit:
      return std::string_view("SystemMenuExit");
    case HIDUsagePageGenericDesktopInternal::SystemMenuSelect:
      return std::string_view("SystemMenuSelect");
    case HIDUsagePageGenericDesktopInternal::SystemMenuRight:
      return std::string_view("SystemMenuRight");
    case HIDUsagePageGenericDesktopInternal::SystemMenuLeft:
      return std::string_view("SystemMenuLeft");
    case HIDUsagePageGenericDesktopInternal::SystemMenuUp:
      return std::string_view("SystemMenuUp");
    case HIDUsagePageGenericDesktopInternal::SystemMenuDown:
      return std::string_view("SystemMenuDown");
    case HIDUsagePageGenericDesktopInternal::SystemColdRestart:
      return std::string_view("SystemColdRestart");
    case HIDUsagePageGenericDesktopInternal::SystemWarmRestart:
      return std::string_view("SystemWarmRestart");
    case HIDUsagePageGenericDesktopInternal::DPadUp:
      return std::string_view("DPadUp");
    case HIDUsagePageGenericDesktopInternal::DPadDown:
      return std::string_view("DPadDown");
    case HIDUsagePageGenericDesktopInternal::DPadRight:
      return std::string_view("DPadRight");
    case HIDUsagePageGenericDesktopInternal::DPadLeft:
      return std::string_view("DPadLeft");
    case HIDUsagePageGenericDesktopInternal::IndexTrigger:
      return std::string_view("IndexTrigger");
    case HIDUsagePageGenericDesktopInternal::PalmTrigger:
      return std::string_view("PalmTrigger");
    case HIDUsagePageGenericDesktopInternal::Thumbstick:
      return std::string_view("Thumbstick");
    case HIDUsagePageGenericDesktopInternal::SystemFunctionShift:
      return std::string_view("SystemFunctionShift");
    case HIDUsagePageGenericDesktopInternal::SystemFunctionShiftLock:
      return std::string_view("SystemFunctionShiftLock");
    case HIDUsagePageGenericDesktopInternal::SystemFunctionShiftLockIndicator:
      return std::string_view("SystemFunctionShiftLockIndicator");
    case HIDUsagePageGenericDesktopInternal::SystemDismissNotification:
      return std::string_view("SystemDismissNotification");
    case HIDUsagePageGenericDesktopInternal::SystemDoNotDisturb:
      return std::string_view("SystemDoNotDisturb");
    case HIDUsagePageGenericDesktopInternal::SystemDock:
      return std::string_view("SystemDock");
    case HIDUsagePageGenericDesktopInternal::SystemUndock:
      return std::string_view("SystemUndock");
    case HIDUsagePageGenericDesktopInternal::SystemSetup:
      return std::string_view("SystemSetup");
    case HIDUsagePageGenericDesktopInternal::SystemBreak:
      return std::string_view("SystemBreak");
    case HIDUsagePageGenericDesktopInternal::SystemDebuggerBreak:
      return std::string_view("SystemDebuggerBreak");
    case HIDUsagePageGenericDesktopInternal::ApplicationBreak:
      return std::string_view("ApplicationBreak");
    case HIDUsagePageGenericDesktopInternal::ApplicationDebuggerBreak:
      return std::string_view("ApplicationDebuggerBreak");
    case HIDUsagePageGenericDesktopInternal::SystemSpeakerMute:
      return std::string_view("SystemSpeakerMute");
    case HIDUsagePageGenericDesktopInternal::SystemHibernate:
      return std::string_view("SystemHibernate");
    case HIDUsagePageGenericDesktopInternal::SystemMicrophoneMute:
      return std::string_view("SystemMicrophoneMute");
    case HIDUsagePageGenericDesktopInternal::SystemAccessibilityBinding:
      return std::string_view("SystemAccessibilityBinding");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayInvert:
      return std::string_view("SystemDisplayInvert");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayInternal:
      return std::string_view("SystemDisplayInternal");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayExternal:
      return std::string_view("SystemDisplayExternal");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayBoth:
      return std::string_view("SystemDisplayBoth");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayDual:
      return std::string_view("SystemDisplayDual");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayToggleIntExtMode:
      return std::string_view("SystemDisplayToggleIntExtMode");
    case HIDUsagePageGenericDesktopInternal::SystemDisplaySwapPrimarySecondary:
      return std::string_view("SystemDisplaySwapPrimarySecondary");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayToggleLCDAutoscale:
      return std::string_view("SystemDisplayToggleLCDAutoscale");
    case HIDUsagePageGenericDesktopInternal::SensorZone:
      return std::string_view("SensorZone");
    case HIDUsagePageGenericDesktopInternal::RPM:
      return std::string_view("RPM");
    case HIDUsagePageGenericDesktopInternal::CoolantLevel:
      return std::string_view("CoolantLevel");
    case HIDUsagePageGenericDesktopInternal::CoolantCriticalLevel:
      return std::string_view("CoolantCriticalLevel");
    case HIDUsagePageGenericDesktopInternal::CoolantPump:
      return std::string_view("CoolantPump");
    case HIDUsagePageGenericDesktopInternal::ChassisEnclosure:
      return std::string_view("ChassisEnclosure");
    case HIDUsagePageGenericDesktopInternal::WirelessRadioButton:
      return std::string_view("WirelessRadioButton");
    case HIDUsagePageGenericDesktopInternal::WirelessRadioLED:
      return std::string_view("WirelessRadioLED");
    case HIDUsagePageGenericDesktopInternal::WirelessRadioSliderSwitch:
      return std::string_view("WirelessRadioSliderSwitch");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayRotationLockButton:
      return std::string_view("SystemDisplayRotationLockButton");
    case HIDUsagePageGenericDesktopInternal::SystemDisplayRotationLockSliderSwitch:
      return std::string_view("SystemDisplayRotationLockSliderSwitch");
    case HIDUsagePageGenericDesktopInternal::ControlEnable:
      return std::string_view("ControlEnable");
    case HIDUsagePageGenericDesktopInternal::DockableDeviceUniqueID:
      return std::string_view("DockableDeviceUniqueID");
    case HIDUsagePageGenericDesktopInternal::DockableDeviceVendorID:
      return std::string_view("DockableDeviceVendorID");
    case HIDUsagePageGenericDesktopInternal::DockableDevicePrimaryUsagePage:
      return std::string_view("DockableDevicePrimaryUsagePage");
    case HIDUsagePageGenericDesktopInternal::DockableDevicePrimaryUsageID:
      return std::string_view("DockableDevicePrimaryUsageID");
    case HIDUsagePageGenericDesktopInternal::DockableDeviceDockingState:
      return std::string_view("DockableDeviceDockingState");
    case HIDUsagePageGenericDesktopInternal::DockableDeviceDisplayOcclusion:
      return std::string_view("DockableDeviceDisplayOcclusion");
    case HIDUsagePageGenericDesktopInternal::DockableDeviceObjectType:
      return std::string_view("DockableDeviceObjectType");
    case HIDUsagePageGenericDesktopInternal::CallActiveLED:
      return std::string_view("CallActiveLED");
    case HIDUsagePageGenericDesktopInternal::CallMuteToggle:
      return std::string_view("CallMuteToggle");
    case HIDUsagePageGenericDesktopInternal::CallMuteLED:
      return std::string_view("CallMuteLED");
  }

  return std::string_view("Reserved");
}

}  // namespace hidapi::detail

namespace std {

template <>
struct formatter<hidapi::detail::HIDUsagePageGenericDesktopInternal> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator
  format(hidapi::detail::HIDUsagePageGenericDesktopInternal const& bus_type, FormatContext& ctx) const {
    auto name = hidapi::detail::hid_user_page_generic_desktop_to_string(bus_type);
    return format_to(ctx.out(), "{}", name);
  }
};
}  // namespace std
