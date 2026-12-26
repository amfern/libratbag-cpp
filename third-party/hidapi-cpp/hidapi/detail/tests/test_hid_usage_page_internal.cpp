#include "hidapi/detail/hid_usage_page_internal.hpp"

#include "gtest/gtest.h"

TEST(HIDUsagePageToStringTest, IsHIDUserPageInReservedRange) {
  // Reserved1Start and Reserved1End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x16}));
  // Reserved2Start and Reserved2End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x21}));
  // Reserved3Start and Reserved3End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x43}));
  // Reserved4Start and Reserved4End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x5B}));
  // Reserved6Start and Reserved6End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x87}));
  // Reserved7Start and Reserved7End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x94}));
  // Reserved8Start and Reserved8End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0xF1D}));
}

TEST(HIDUsagePageToStringTest, IsHIDUserPageNotInReservedRange) {
  EXPECT_FALSE(is_hid_user_page_reserved_range(hidapi::detail::HIDUsagePageInternal{0x14}));
}

TEST(HIDUsagePageToStringTest, IsHIDUserPageInVendoredRange) {
  EXPECT_TRUE(is_hid_user_page_vendor_range(hidapi::detail::HIDUsagePageInternal{0xFF01}));
}

TEST(HIDUsagePageToStringTest, CanReturnCorrectStringToEnum) {
  using hidapi::detail::hid_user_page_to_string;
  using hidapi::detail::HIDUsagePageInternal;

  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::Undefined), "Undefined");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::GenericDesktopPage), "GenericDesktopPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::SimulationControlsPage), "SimulationControlsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::VRControlsPage), "VRControlsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::SportControlsPage), "SportControlsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::GameControlsPage), "GameControlsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::GenericDeviceControlsPage), "GenericDeviceControlsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::KeyboardKeypadPage), "KeyboardKeypadPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::LEDPage), "LEDPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::ButtonPage), "ButtonPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::OrdinalPage), "OrdinalPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::TelephonyDevicePage), "TelephonyDevicePage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::ConsumerPage), "ConsumerPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::DigitizersPage), "DigitizersPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::HapticsPage), "HapticsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::PhysicalInputDevicePage), "PhysicalInputDevicePage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::UnicodePage), "UnicodePage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::SoCPage), "SoCPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::EyeAndHeadTrackersPage), "EyeAndHeadTrackersPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::AuxiliaryDisplayPage), "AuxiliaryDisplayPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::SensorsPage), "SensorsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::MedicalInstrumentPage), "MedicalInstrumentPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::BrailleDisplayPage), "BrailleDisplayPage");
  EXPECT_EQ(
      hid_user_page_to_string(HIDUsagePageInternal::LightingAndIlluminationPage),
      "LightingAndIlluminationPage"
  );
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::MonitorPage), "MonitorPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::MonitorEnumeratedPage), "MonitorEnumeratedPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::VESAVirtualControlsPage), "VESAVirtualControlsPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::PowerPage), "PowerPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::BatterySystemPage), "BatterySystemPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::BarcodeScannerPage), "BarcodeScannerPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::ScalesPage), "ScalesPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::MagneticStripeReaderPage), "MagneticStripeReaderPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::CameraControlPage), "CameraControlPage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::ArcadePage), "ArcadePage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::GamingDevicePage), "GamingDevicePage");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal::FIDOAlliancePage), "FIDOAlliancePage");
}

TEST(HIDUsagePageToStringTest, CanReturnTheCorrectReservedStringForReservedRanges) {
  using hidapi::detail::hid_user_page_to_string;
  using hidapi::detail::HIDUsagePageInternal;

  // Reserved1Start and Reserved1End
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0x16}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0x21}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0x43}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0x5B}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0x87}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0x94}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0xF1D}), "Reserved");
}

TEST(HIDUsagePageToStringTest, CanReturnTheCorrectVendorStringForVendorRanges) {
  using hidapi::detail::hid_user_page_to_string;
  using hidapi::detail::HIDUsagePageInternal;

  EXPECT_EQ(hid_user_page_to_string(HIDUsagePageInternal{0xFF01}), "VendorDefined");
}

TEST(HIDUsagePageToStringTest, CanFormatString) {
  using hidapi::detail::HIDUsagePageInternal;

  ASSERT_EQ(std::format("This is {}", HIDUsagePageInternal::SportControlsPage), "This is SportControlsPage");
}
