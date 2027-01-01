#include "hidapi/device.hpp"

#include "gtest/gtest.h"

#include <algorithm>
#include <codecvt>
#include <cstddef>
#include <memory>
#include <ranges>

TEST(DeviceTestSuit, DeviceFailedRead) {
  auto deviceInfos = hidapi::DeviceInfo::enumerate_hid_devices();
  auto device = hidapi::Device::open(std::move(deviceInfos[0]));

  auto buf = device.read(64);

  EXPECT_FALSE(buf.has_value());
}
