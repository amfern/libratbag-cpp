#include "hidapi/hid_report.hpp"
#include "hidapi/hidapi.hpp"

#include <algorithm>
#include <iostream>

using hidapi::HIDDeviceInfo;

namespace hidapi::cli {

  class Commands {
  public:

  void list(std::ostream& oss = std::cout) {
      auto deviceInfos = HIDDeviceInfo::enumerate_hid_devices();
      for (auto& info : deviceInfos) {
        std::println(oss,"{}", info);
      }

      // TODO: The same hid devices can have multiple usage_page, but the device is always the same
      // perhaps we can group all of the usage page under the same device to avoid confusing, cus now the api is awkward
      // perhaps create another top level entity DeviceInfoGroup(that points to list of all of the deviceInfo while
      // exposting the common portions like path and vid,pid, serial)
    }

  void
  send(hidapi::DeviceID device_id, std::optional<hidapi::HIDPath> path, hidapi::HIDBuffer buf, std::ostream& oss = std::cout) {
    auto device_info = [device_id, path]() -> hidapi::HIDDeviceInfo {
      auto devices_infos = HIDDeviceInfo::enumerate_hid_devices(device_id);
      if (!path.has_value()) {
        // return the first occurance of the device_info
        return std::move(devices_infos.front());
      }

      auto device_info = std::ranges::find(devices_infos, path, &hidapi::HIDDeviceInfo::path);

      // Search the entire range directly
      if (device_info == devices_infos.end()) {
        throw std::invalid_argument(std::format("Device with path: {} not found", path.value()));
      }

      return std::move(*device_info);
    }();

    std::println(oss, "will send to {}, {}, {}", device_id, device_info.path(), buf);

    auto device = hidapi::HIDDevice::open(std::move(device_info));

    device.write(buf);

    // TODO: we can block the read indefinatly, or block it on timeout.
    // What happens when i receive a timeout? should i throw an error?
    // TODO: Maybe i should have an sane default max size and timeout?
    // TODO: add check that if returned 0, means a timeout? is there anyother way to distinguish from timeout? and a zero response?
    auto response_buf = device.read();
    if (response_buf.has_value()) {
      std::println(oss, "received response of {}", response_buf.value());
    } else {
      std::println(oss, "No response rceived");
    }
  }


  void
  send_feature_report(hidapi::DeviceID device_id, std::optional<hidapi::HIDPath> path, hidapi::HIDReport report, std::ostream& oss = std::cout) {
    auto device_info = [device_id, path]() -> hidapi::HIDDeviceInfo {
      auto devices_infos = HIDDeviceInfo::enumerate_hid_devices(device_id);
      if (!path.has_value()) {
        // return the first occurance of the device_info
        return std::move(devices_infos.front());
      }

      auto device_info = std::ranges::find(devices_infos, path, &hidapi::HIDDeviceInfo::path);

      // Search the entire range directly
      if (device_info == devices_infos.end()) {
        throw std::invalid_argument(std::format("Device with path: {} not found", path.value()));
      }

      return std::move(*device_info);
    }();

    std::println(oss, "will send to {}, {}, {}", device_id, device_info.path(), report);

    auto device = hidapi::HIDDevice::open(std::move(device_info));

    device.send_feature_report(report);

    auto response_buf = device.receive_feature_report(report.report());
    if (response_buf.has_value()) {
      std::println(oss, "received response of {}", response_buf.value());
    } else {
      std::println(oss, "No response rceived");
    }
  }

};

}  // namespace hidapi::cli
