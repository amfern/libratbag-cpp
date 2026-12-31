#include "hidapi/device_info.hpp"
#include "hidapi/device.hpp"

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
using hidapi::HIDDevice;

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

  auto device = HIDDevice::open(std::move(deviceInfos[4]));
  // TODO: now we cal call
  // device.receive_feature_report(ReportID report_id, std::size_t length);
}
