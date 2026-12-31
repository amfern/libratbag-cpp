#include "hidapi/device_info.hpp"
#include "cli/commands.hpp"

#include "gtest/gtest.h"
#include <optional>


TEST(Commnads, ListAllHIDDevices) {
  // Redirect std::cout to a stringstream
  std::stringstream buffer;

  hidapi::cli::Commands::list(buffer);

  EXPECT_EQ(buffer.str(), "HIDDeviceInfo(path: /mock/path, deviceId: DeviceID(vid: 0x1234, pid: 0x4321), serial_number: serial number, release_number: 0x001, manufacturer_string: mock manufacturer, product_string = mock product, usage_page = SimulationControlsPage, usage = 0x03, interface_number = 4, bus_type = SPI)\n");
}

TEST(Commnads, SendToDevice) {
  // Redirect std::cout to a stringstream
  std::stringstream buffer;

  hidapi::cli::Commands::send({0x1234, 0x1234}, std::optional<hidapi::HIDPath>{"/mock/path"}, {std::byte{0xFF}}, buffer);

  EXPECT_EQ(buffer.str(), "will send to DeviceID(vid: 0x1234, pid: 0x1234), /mock/path\n");
}


// TODO: need to add test for send_feature_report
