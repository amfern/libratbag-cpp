#include "hidapi/device_info.hpp"

#include "gtest/gtest.h"

#include <codecvt>
#include <concepts>
#include <type_traits>

TEST(DeviceInfoTest, FailedToEnumarate) {
  hidapi::HIDDeviceInfoList deviceInfos;
  try {
    deviceInfos = hidapi::HIDDeviceInfo::enumerate_hid_devices();
    FAIL() << "Expected std::runtime_error was not thrown";
  } catch (std::runtime_error const& err) {
    EXPECT_STREQ("Failed to enumarate HID devices: Couldn't create udev context", err.what());
  } catch (...) {
    FAIL() << "Expected std::runtime_error, but a different exception was thrown";
  }
}

TEST(DeviceInfoTest, FailedToSpecificEnumarate) {
  hidapi::HIDDeviceInfoList deviceInfos;
  try {
    deviceInfos = hidapi::HIDDeviceInfo::enumerate_hid_devices(hidapi::DeviceID(0x1234, 0x4321));
    FAIL() << "Expected std::runtime_error was not thrown";
  } catch (std::runtime_error const& err) {
    EXPECT_STREQ("Failed to enumarate HID devices: Couldn't create udev context", err.what());
  } catch (...) {
    FAIL() << "Expected std::runtime_error, but a different exception was thrown";
  }
}
