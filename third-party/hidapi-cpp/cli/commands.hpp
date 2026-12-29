#include "hidapi/hidapi.hpp"

#include <algorithm>
#include <iostream>

using hidapi::HIDDeviceInfo;

namespace hidapi::cli {

  class Commands {
  public:
    // Commands(std::ostream& oss, std::ostream& ess)
    //     : oss_(oss),
    //       ess_(ess) {}

  static void list_all_hid_devices(std::ostream& oss = std::cout) {
      auto deviceInfos = HIDDeviceInfo::enumerate_hid_devices();
      for (auto& info : deviceInfos) {
        std::println(oss,"{}", info);
      }

      // TODO: The same hid devices can have multiple usage_page, but the device is always the same
      // perhaps we can group all of the usage page under the same device to avoid confusing, cus now the api is awkward
      // perhaps create another top level entity DeviceInfoGroup(that points to list of all of the deviceInfo while
      // exposting the common portions like path and vid,pid, serial)
    }

  static void
  send_buffer_to_hid_device(hidapi::DeviceID device_id, std::optional<hidapi::HIDPath> path, hidapi::HIDBuffer buf, std::ostream& oss = std::cout) {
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

    std::println(oss, "will send to {}, {}", device_id, device_info.path());

    auto device = hidapi::HIDDevice::open(std::move(device_info));
  }

// private:
//     std::ostream & oss_;
//     std::ostream & ess_;
};

}  // namespace hidapi::cli
