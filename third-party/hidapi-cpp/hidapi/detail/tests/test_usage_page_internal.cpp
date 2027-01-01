#include "hidapi/detail/usage_page_internal.hpp"

#include "gtest/gtest.h"

TEST(UsagePageToStringTest, IsHIDUserPageInReservedRange) {
  // Reserved1Start and Reserved1End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x16}));
  // Reserved2Start and Reserved2End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x21}));
  // Reserved3Start and Reserved3End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x43}));
  // Reserved4Start and Reserved4End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x5B}));
  // Reserved6Start and Reserved6End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x87}));
  // Reserved7Start and Reserved7End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x94}));
  // Reserved8Start and Reserved8End
  EXPECT_TRUE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0xF1D}));
}

TEST(UsagePageToStringTest, IsHIDUserPageNotInReservedRange) {
  EXPECT_FALSE(is_hid_user_page_reserved_range(hidapi::detail::UsagePageInternal{0x14}));
}

TEST(UsagePageToStringTest, IsHIDUserPageInVendoredRange) {
  EXPECT_TRUE(is_hid_user_page_vendor_range(hidapi::detail::UsagePageInternal{0xFF01}));
}

TEST(UsagePageToStringTest, CanReturnCorrectStringToEnum) {
  using hidapi::detail::hid_user_page_to_string;
  using hidapi::detail::UsagePageInternal;

  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::Undefined), "Undefined");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::GenericDesktopPage), "GenericDesktopPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::SimulationControlsPage), "SimulationControlsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::VRControlsPage), "VRControlsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::SportControlsPage), "SportControlsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::GameControlsPage), "GameControlsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::GenericDeviceControlsPage), "GenericDeviceControlsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::KeyboardKeypadPage), "KeyboardKeypadPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::LEDPage), "LEDPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::ButtonPage), "ButtonPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::OrdinalPage), "OrdinalPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::TelephonyDevicePage), "TelephonyDevicePage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::ConsumerPage), "ConsumerPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::DigitizersPage), "DigitizersPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::HapticsPage), "HapticsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::PhysicalInputDevicePage), "PhysicalInputDevicePage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::UnicodePage), "UnicodePage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::SoCPage), "SoCPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::EyeAndHeadTrackersPage), "EyeAndHeadTrackersPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::AuxiliaryDisplayPage), "AuxiliaryDisplayPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::SensorsPage), "SensorsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::MedicalInstrumentPage), "MedicalInstrumentPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::BrailleDisplayPage), "BrailleDisplayPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::LightingAndIlluminationPage), "LightingAndIlluminationPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::MonitorPage), "MonitorPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::MonitorEnumeratedPage), "MonitorEnumeratedPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::VESAVirtualControlsPage), "VESAVirtualControlsPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::PowerPage), "PowerPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::BatterySystemPage), "BatterySystemPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::BarcodeScannerPage), "BarcodeScannerPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::ScalesPage), "ScalesPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::MagneticStripeReaderPage), "MagneticStripeReaderPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::CameraControlPage), "CameraControlPage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::ArcadePage), "ArcadePage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::GamingDevicePage), "GamingDevicePage");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal::FIDOAlliancePage), "FIDOAlliancePage");
}

TEST(UsagePageToStringTest, CanReturnTheCorrectReservedStringForReservedRanges) {
  using hidapi::detail::hid_user_page_to_string;
  using hidapi::detail::UsagePageInternal;

  // Reserved1Start and Reserved1End
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0x16}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0x21}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0x43}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0x5B}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0x87}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0x94}), "Reserved");
  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0xF1D}), "Reserved");
}

TEST(UsagePageToStringTest, CanReturnTheCorrectVendorStringForVendorRanges) {
  using hidapi::detail::hid_user_page_to_string;
  using hidapi::detail::UsagePageInternal;

  EXPECT_EQ(hid_user_page_to_string(UsagePageInternal{0xFF01}), "VendorDefined");
}

TEST(UsagePageToStringTest, CanFormatString) {
  using hidapi::detail::UsagePageInternal;

  ASSERT_EQ(std::format("This is {}", UsagePageInternal::SportControlsPage), "This is SportControlsPage");
}
