#pragma once

#include "hidapi/device_info.hpp"
// #include <cstdint>
// #include <string_view>
// #include <vector>

namespace hidapi {

class HIDDeviceInfoGroup {
public:

  // list all hid devices grouped by their respective DeviceId and serial
  static HIDDeviceInfoGroupList enumerate_hid_device_groups(DeviceID deviceID = {0, 0});

  // friend std::ostream& operator<<(std::ostream& os, HIDDeviceInfo const& info);

  ~HIDDeviceInfoGroup();  // destructor

  HIDDeviceInfoGroup(HIDDeviceInfoGroup const& other) = delete;           // copy constructor
  HIDDeviceInfoGroup(HIDDeviceInfoGroup&& other) noexcept;                // move constructor
  HIDDeviceInfoGroup& operator=(HIDDeviceInfoGroup const& rhs) = delete;  // copy operator
  HIDDeviceInfoGroup& operator=(HIDDeviceInfoGroup&& rhs) noexcept;       // move operator

  /** Platform-specific device path */
  HIDPath path() const;
  DeviceID device_id() const;
  HIDAPIString serial_number() const;
  /** Device Release Number in binary-coded decimal,
          also known as Device Version Number */
  ReleaseNumber release_number() const;
  HIDAPIString manufacturer_string() const;
  HIDAPIString product_string() const;
  /** Usage Page for this Device/Interface
          (Windows/Mac/hidraw only) */

  // TODO: this should be a bitmask, of all of the supported usage_page
  // HIDUsagePage usage_page() const;
  // /** Usage for this Device/Interface
  //         (Windows/Mac/hidraw only) */

  // // TOOD: This is also a collection of bitmask, but each usage enum depends on the what is the usage_page
  // Usage usage() const;
  // InterfaceNumber interface_number() const;
  // HidBusType bus_type() const;

  // TODO: need to list all description, they contain the mapping between report and usage_page+usage. and reportId is what we receive from read
  // ReportDescription report_descriptions() const;
  // seems like with hidpp20, we send the reportID 16, and we read some some raw data from hid. It doesn't have an reportId prefeixed to it.

 private:
  // explicit HIDDeviceInfo(hid_device_info* device_info);

  // struct hid_device_info* device_info_;

  // HIDPath hid_path_;
  // DeviceID device_id_;
  // HIDAPIString serial_number_;
  // HIDAPIString manufacturer_string_;
  // HIDAPIString product_string_;
};

}  // namespace hidapi

namespace std {

template <>
struct formatter<hidapi::DeviceID> : formatter<string_view> {
  auto format(hidapi::DeviceID const& id, auto& ctx) const {
    return format_to(ctx.out(), "DeviceID(vid: {:#06x}, pid: {:#06x})", id.vid(), id.pid());
  }
};

template <>
struct formatter<hidapi::HIDAPIString> : formatter<string_view> {
  auto format(hidapi::HIDAPIString const& hidapi_string, auto& ctx) const {
    std::string string_utf8 = hidapi_string.toString();
    return format_to(ctx.out(), "{}", string_utf8);
  }
};

template <>
struct formatter<hidapi::HIDDeviceInfo> : formatter<string_view> {
  auto format(hidapi::HIDDeviceInfo const& info, auto& ctx) const {
    return format_to(
        ctx.out(),
        "HIDDeviceInfo(path: {}, deviceId: {}, serial_number: {}, "
        "release_number: {:#05x}, "
        "manufacturer_string: {}, product_string = {}, usage_page "
        "= {}, usage = {:#04x}, interface_number = {}, bus_type = {})",
        info.path(),
        info.device_id(),
        info.serial_number(),
        info.release_number(),
        info.manufacturer_string(),
        info.product_string(),
        info.usage_page(),
        info.usage(),
        info.interface_number(),
        info.bus_type()
    );
  }
};

}  // namespace std
