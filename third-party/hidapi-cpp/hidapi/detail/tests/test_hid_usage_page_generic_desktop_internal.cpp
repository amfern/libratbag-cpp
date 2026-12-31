#include "hidapi/detail/hid_usage_page_generic_desktop_internal.hpp"

#include "gtest/gtest.h"

TEST(HIDUsagePageGenericDesktopInternalTest, CanReturnCorrectStringToEnum) {
  using hidapi::detail::hid_user_page_generic_desktop_to_string;
  using hidapi::detail::HIDUsagePageGenericDesktopInternal;

  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Undefined),"Undefined");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Pointer),"Pointer");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Undefined),"Undefined");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Pointer),"Pointer");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Mouse),"Mouse");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Joystick),"Joystick");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Gamepad),"Gamepad");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Keyboard),"Keyboard");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Keypad),"Keypad");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::MultiAxisController),"MultiAxisController");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::TabletPCSystemControls),"TabletPCSystemControls");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::WaterCoolingDevice),"WaterCoolingDevice");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ComputerChassisDevice),"ComputerChassisDevice");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::WirelessRadioControls),"WirelessRadioControls");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::PortableDeviceControl),"PortableDeviceControl");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMultiAxisController),"SystemMultiAxisController");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SpatialController),"SpatialController");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::AssistiveControl),"AssistiveControl");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DeviceDock),"DeviceDock");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDevice),"DockableDevice");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CallStateManagementControl),"CallStateManagementControl");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::X),"X");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Y),"Y");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Z),"Z");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Rx),"Rx");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Ry),"Ry");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Rz),"Rz");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Slider),"Slider");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Dial),"Dial");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Wheel),"Wheel");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::HatSwitch),"HatSwitch");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CountedBuffer),"CountedBuffer");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ByteCount),"ByteCount");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::MotionWakeup),"MotionWakeup");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Start),"Start");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Select),"Select");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vx),"Vx");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vy),"Vy");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vz),"Vz");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vbrx),"Vbrx");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vbry),"Vbry");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vbrz),"Vbrz");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Vno),"Vno");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::FeatureNotification),"FeatureNotification");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ResolutionMultiplier),"ResolutionMultiplier");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Qx),"Qx");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Qy),"Qy");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Qz),"Qz");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Qw),"Qw");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemControl),"SystemControl");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemPowerDown),"SystemPowerDown");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemSleep),"SystemSleep");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemWakeUp),"SystemWakeUp");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemContextMenu),"SystemContextMenu");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMainMenu),"SystemMainMenu");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemAppMenu),"SystemAppMenu");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuHelp),"SystemMenuHelp");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuExit),"SystemMenuExit");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuSelect),"SystemMenuSelect");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuRight),"SystemMenuRight");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuLeft),"SystemMenuLeft");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuUp),"SystemMenuUp");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMenuDown),"SystemMenuDown");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemColdRestart),"SystemColdRestart");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemWarmRestart),"SystemWarmRestart");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DPadUp),"DPadUp");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DPadDown),"DPadDown");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DPadRight),"DPadRight");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DPadLeft),"DPadLeft");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::IndexTrigger),"IndexTrigger");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::PalmTrigger),"PalmTrigger");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::Thumbstick),"Thumbstick");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemFunctionShift),"SystemFunctionShift");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemFunctionShiftLock),"SystemFunctionShiftLock");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemFunctionShiftLockIndicator),"SystemFunctionShiftLockIndicator");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDismissNotification),"SystemDismissNotification");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDoNotDisturb),"SystemDoNotDisturb");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDock),"SystemDock");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemUndock),"SystemUndock");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemSetup),"SystemSetup");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemBreak),"SystemBreak");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDebuggerBreak),"SystemDebuggerBreak");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ApplicationBreak),"ApplicationBreak");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ApplicationDebuggerBreak),"ApplicationDebuggerBreak");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemSpeakerMute),"SystemSpeakerMute");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemHibernate),"SystemHibernate");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemMicrophoneMute),"SystemMicrophoneMute");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemAccessibilityBinding),"SystemAccessibilityBinding");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayInvert),"SystemDisplayInvert");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayInternal),"SystemDisplayInternal");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayExternal),"SystemDisplayExternal");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayBoth),"SystemDisplayBoth");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayDual),"SystemDisplayDual");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayToggleIntExtMode),"SystemDisplayToggleIntExtMode");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplaySwapPrimarySecondary),"SystemDisplaySwapPrimarySecondary");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayToggleLCDAutoscale),"SystemDisplayToggleLCDAutoscale");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SensorZone),"SensorZone");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::RPM),"RPM");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CoolantLevel),"CoolantLevel");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CoolantCriticalLevel),"CoolantCriticalLevel");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CoolantPump),"CoolantPump");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ChassisEnclosure),"ChassisEnclosure");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::WirelessRadioButton),"WirelessRadioButton");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::WirelessRadioLED),"WirelessRadioLED");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::WirelessRadioSliderSwitch),"WirelessRadioSliderSwitch");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayRotationLockButton),"SystemDisplayRotationLockButton");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::SystemDisplayRotationLockSliderSwitch),"SystemDisplayRotationLockSliderSwitch");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::ControlEnable),"ControlEnable");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDeviceUniqueID),"DockableDeviceUniqueID");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDeviceVendorID),"DockableDeviceVendorID");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDevicePrimaryUsagePage),"DockableDevicePrimaryUsagePage");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDevicePrimaryUsageID),"DockableDevicePrimaryUsageID");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDeviceDockingState),"DockableDeviceDockingState");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDeviceDisplayOcclusion),"DockableDeviceDisplayOcclusion");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::DockableDeviceObjectType),"DockableDeviceObjectType");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CallActiveLED),"CallActiveLED");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CallMuteToggle),"CallMuteToggle");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal::CallMuteLED),"CallMuteLED");
}

TEST(HIDUsagePageGenericDesktopInternalTest, CanReturnTheCorrectReservedStringForReservedRanges) {
  using hidapi::detail::hid_user_page_generic_desktop_to_string;
  using hidapi::detail::HIDUsagePageGenericDesktopInternal;

  // Reserved1Start and Reserved1End
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0x03}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0x15}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0x3F}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0x4E}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0x9D}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0xAE}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0xB9}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0xCD}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0xD8}), "Reserved");
  EXPECT_EQ(hid_user_page_generic_desktop_to_string(HIDUsagePageGenericDesktopInternal{0xE4}), "Reserved");
}

TEST(HIDUsagePageGenericDesktopInternalTest, CanFormatString) {
  using hidapi::detail::HIDUsagePageGenericDesktopInternal;

  ASSERT_EQ(std::format("This is {}", HIDUsagePageGenericDesktopInternal::Mouse), "This is Mouse");
}
