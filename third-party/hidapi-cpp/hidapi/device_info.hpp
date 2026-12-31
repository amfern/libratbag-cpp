#pragma once

#include "hidapi/detail/hid_bus_type_internal.hpp"
#include "hidapi/detail/hid_usage_page_internal.hpp"

#include <atomic>
#include <cstdint>
#include <string_view>
#include <utility>
#include <vector>
#include <span>

namespace hidapi {

// TODO: should i put those using under related class? like DeviceID
using HIDPath = std::string_view;
using VendorID = uint16_t;
using ProductID = uint16_t;

class DeviceID {
 public:
  DeviceID(VendorID vid, ProductID pid);

  VendorID vid() const;
  ProductID pid() const;

  bool operator==(DeviceID const&) const = default;

 private:
  VendorID vid_;
  ProductID pid_;

  friend std::ostream& operator<<(std::ostream& os, DeviceID const& di);
  friend class HIDDeviceInfo;
};

using DeviceIDList = std::vector<DeviceID>;

class HIDDeviceInfo;

// TODO: update hidapi repo to support utf-8 alongside wchat_t
// By default, the HIDAPI library uses wchar_t in its API for returning strings.
// This choice was primarily made to align with the Windows API, which natively
// uses wchar_t. However, this design introduces several issues for downstream
// users:
// - On Linux and macOS, it requires converting UTF-8 strings to wchar_t, adding
// unnecessary conversion overhead (for example, see the implementation in the
// HIDAPI Linux backend).
// - It forces the use of wchar_t throughout the codebase, propagating the same
// requirement downstream to dependent projects.
// - It complicates otherwise simple scenarios—for instance, using std::cout is
// no longer sufficient and must be replaced with std::wcout. Additionally, many
// C++ libraries and containers do not fully support wchar_t.
//
// For a cross-platform library, it’s generally better to avoid enforcing either
// wchat_t or UTF-8(char*) at the API level. Instead, the API should align with
// the native string type of the target operating system, since most UI
// frameworks and system libraries expect the platform’s default encoding (UTF-8
// on Unix-like systems, wide strings on Windows). This approach avoids
// unnecessary allocations and string re-encoding. A better design for HIDAPI
// would be to use C++ templates to select the appropriate character type per
// platform, or alternatively use conditional compilation (#ifdef) in C to
// adjust the return type based on the target OS. Adopting this strategy would
// make HIDAPI more natural and efficient to use in cross-platform projects.
class HIDAPIString : public std::wstring_view {
 public:
  std::string toString() const;
  friend std::ostream& operator<<(std::ostream& os, HIDAPIString const& s);
};
using ReleaseNumber = uint16_t;

using HIDUsagePage = hidapi::detail::HIDUsagePageInternal;
using HIDUsagePageList = std::vector<hidapi::detail::HIDUsagePageInternal>;

// TODO: usage meaning is also an enum that changes based on the UsagePage enum
using Usage = uint16_t;
using InterfaceNumber = int32_t;
using HIDDeviceInfoList = std::vector<HIDDeviceInfo>;
using HidBusType = hidapi::detail::HidBusTypeInternal;

class HIDDeviceInfo {
  // orgnaize all other classes methond into the following groups
  // - constructor
  // - assigments
  // - comparitors
  // - member function
public:

  // list all hid devices
  static HIDDeviceInfoList enumerate_hid_devices(DeviceID deviceID = {0, 0});

  friend std::ostream& operator<<(std::ostream& os, HIDDeviceInfo const& info);

  ~HIDDeviceInfo();  // destructor

  HIDDeviceInfo(HIDDeviceInfo const& other) = delete;           // copy constructor
  HIDDeviceInfo(HIDDeviceInfo&& other) noexcept;                // move constructor
  HIDDeviceInfo& operator=(HIDDeviceInfo const& rhs) = delete;  // copy operator
  HIDDeviceInfo& operator=(HIDDeviceInfo&& rhs) noexcept;       // move operator

  bool isValid() const;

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
  // TODO: move usage_page to private detail only implementation, will need to adjust the tests.
  // HIDUsagePage usage_page() const;
  // TODO(ask): should i use "const &auto" or std::span<> to return an view to the std::vector object
  std::span<const HIDUsagePage> usage_pages() const;
  /** Usage for this Device/Interface
          (Windows/Mac/hidraw only) */

  // TODO: move usage to private detail only implementation
  Usage usage() const;
  InterfaceNumber interface_number() const;
  HidBusType bus_type() const;

 private:
  explicit HIDDeviceInfo(hid_device_info* device_info);

  struct hid_device_info* device_info_;

  HIDPath hid_path_;
  DeviceID device_id_;
  HIDAPIString serial_number_;
  HIDAPIString manufacturer_string_;
  HIDAPIString product_string_;
  HIDUsagePageList usage_pages_;  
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
        "manufacturer_string: {}, product_string = {}, usage_pages "
        "= {}, usage = {:#04x}, interface_number = {}, bus_type = {})",
        info.path(),
        info.device_id(),
        info.serial_number(),
        info.release_number(),
        info.manufacturer_string(),
        info.product_string(),
        info.usage_pages(),
        // std::to_underlying(info.usage_pages()),
        info.usage(),
        info.interface_number(),
        info.bus_type()
    );
  }
};

}  // namespace std
