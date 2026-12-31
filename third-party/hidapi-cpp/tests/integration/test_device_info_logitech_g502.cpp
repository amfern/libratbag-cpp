#include "hidapi/device_info.hpp"

#include "gtest/gtest.h"
// #include "gmock/gmock.h"

#include <algorithm>
#include <codecvt>
#include <print>
#include <ranges>
#include <regex>
#include <stdexcept>

using hidapi::DeviceID;
using hidapi::HidBusType;
using hidapi::HIDDeviceInfo;

static constexpr hidapi::VendorID G502_VID = 0x046d;
static constexpr hidapi::ProductID G502_PID = 0xc332;

// call the underlying API and compare the two...will work on all PC's
TEST(DeviceTestSuit, ListDeviceLogitechG502Info) {
  // TODO(ask): how do catch error and return the std::vector out of the catch block?
  //            Because in this code, the std::vector is created, and then a new std::vector returned rom
  //            enumerate_hid_devices is copied over. will the copy constructor be called, Or there will be a copy
  //            elission? If copy elission happens, then i guess it documented in the language somewhere?
  hidapi::HIDDeviceInfoList deviceInfos;
  try {
    deviceInfos = HIDDeviceInfo::enumerate_hid_devices({G502_VID, G502_PID});
  } catch (std::runtime_error e) {
  }

  if (deviceInfos.empty()) {
    GTEST_SKIP() << "Skipping this test because the device Logitech Gaming "
                    "Mouse G502 not found.";
  }

  // Single USB can identify as multiple hid devices
  ASSERT_EQ(deviceInfos.size(), 6);

  std::array<hidapi::HIDUsagePage, 6> expectedUsagePages{
      hidapi::HIDUsagePage::GenericDesktopPage,
      hidapi::HIDUsagePage::GenericDesktopPage,
      hidapi::HIDUsagePage::ConsumerPage,
      hidapi::HIDUsagePage::GenericDesktopPage,
      hidapi::HIDUsagePage::VendorDefinedStart,
      hidapi::HIDUsagePage::VendorDefinedStart
  };
  // TODO(ask): Usage enum changes based on the usagePage enum, they are connected.
  //            What would the better way to represent such relationship.
  std::array<hidapi::Usage, 6> usages{0x02, 0x06, 0x01, 0x80, 0x01, 0x02};

  // C++23 structured binding with zip view
  for (auto&& [info, usagePage, usage] : std::views::zip(deviceInfos, expectedUsagePages, usages)) {
    EXPECT_TRUE(
        std::regex_match(info.path().begin(), info.path().end(), std::regex("/dev/hidraw\\d+"))
    );  // /dev/hidraw0
    ASSERT_EQ(info.device_id().vid(), G502_VID);
    ASSERT_EQ(info.device_id().pid(), G502_PID);
    EXPECT_TRUE(
        std::regex_match(info.serial_number().toString(), std::regex("0E\\d{10}"))
    );                                        // eg: my mouse serial is 0E6935743730
    ASSERT_GT(info.release_number(), 0x100);  // eg: my mouse release is 0x301
    ASSERT_EQ(info.manufacturer_string().toString(), "Logitech");
    ASSERT_EQ(info.product_string().toString(), "Gaming Mouse G502");
    ASSERT_EQ(info.usage_page(), usagePage);  // eg. 0x01 means (mouse, keyboard)??
    ASSERT_EQ(info.usage(), usage);
    ASSERT_GE(info.interface_number(), 0);
    ASSERT_EQ(info.bus_type(), HidBusType::USB);

    std::string regex_fmt = std::format(
        "HIDDeviceInfo\\(path: /dev/hidraw\\d+, deviceId: DeviceID\\(vid: 0x046d, pid: 0xc332\\), serial_number: "
        "0E\\d{{10}}, release_number: 0x\\d+, manufacturer_string: Logitech, product_string = Gaming Mouse G502, "
        "usage_page = {}, usage = {:#04x}, interface_number = \\d, bus_type = USB\\)",
        usagePage,
        usage
    );

    auto g502_to_string = std::format("{}", info);

    EXPECT_TRUE(std::regex_match(g502_to_string, std::regex(regex_fmt))) << g502_to_string << std::endl << regex_fmt;
  }
}

// call the underlying API and compare the two...will work on all PC's
TEST(DeviceTestSuit, ListDeviceLogitechG502Info) {
  // TODO(ask): how do catch error and return the std::vector out of the catch block?
  //            Because in this code, the std::vector is created, and then a new std::vector returned rom
  //            enumerate_hid_devices is copied over. will the copy constructor be called, Or there will be a copy
  //            elission? If copy elission happens, then i guess it documented in the language somewhere?
  hidapi::HIDDeviceInfoList deviceInfos;
  try {
    deviceInfos = HIDDeviceInfo::enumerate_hid_devices({G502_VID, G502_PID});
  } catch (std::runtime_error e) {
  }

  if (deviceInfos.empty()) {
    GTEST_SKIP() << "Skipping this test because the device Logitech Gaming "
                    "Mouse G502 not found.";
  }

  auto device = HIDDevice::open(deviceInfos[4]);
  
}
