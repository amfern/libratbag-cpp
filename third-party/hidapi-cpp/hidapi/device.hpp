#pragma once

// prefer header include with full prefix, long explicit paths
#include "hidapi/device_info.hpp"
#include "hidapi/report.hpp"

// C headers after project specific ones before c++ std one, and just use IWYU
// to lint it all
#include "hidapi/hidapi.h"

// it's better to include after the project .hpp files, to avoid accidently
// making thing build even though other header didn't include eg. <vector>
#include <chrono>
#include <cstddef>
#include <span>
#include <vector>

namespace hidapi {

using ReadTimeoutMilli = std::chrono::duration<uint64_t, std::milli>;

class Device {
 public:
  // TODO: inside this function i will call std::move(device_info).
  //            Which can caught the user off guard, because the device_info
  //            moved. So is it good to explicity ask for rvalue(DeviceInfo
  //            &&device_info)? or should i use "static Device
  //            popen(DeviceInfo device_info) {"
  // TODO: return const & is okay, but never return const because it will lead
  // to wierd things and copy constructor to be called.
  // TODO: read
  // https://github.com/xuchen-tech/Books/blob/main/C%2B%2B%20Templates%20The%20Complete%20Guide%2C%202nd%20Edition%20[BooxRack].pdf
  // ussually we copy pass by const &, but
  // clang tidy catches use after move
  // TODO(ask): C++ seperation of definition and implemetnation between .hpp and .cpp files allows me to mock the
  // implentation by providing a different .cpp file.
  //            But how would a downstream user be abel to mock function with template?
  //            altough i can just mock the hid_open_path
  template <typename T>
  static Device open(T device_info) {
    hid_device* handle = hid_open_path(device_info.path().data());
    if (handle == nullptr) {
      HIDAPIString err(hid_error(nullptr));
      throw std::runtime_error(err.toString());
    }

    return Device(handle, std::forward<T>(device_info));
  };

  Device(Device const& other) = delete;           // copy constructor
  Device(Device&& other) noexcept;                // move constructor
  Device& operator=(Device const& rhs) = delete;  // copy operator
  Device& operator=(Device&& rhs) noexcept;       // move operator

  ~Device();  // destructor

  bool isValid() const;

  DeviceInfo& deviceInfo();

  // - read max_length
  // - read untile timeout is reached
  // - timeout of 0, will read max_length and exit imidiatly
  // note: We dont' support block from wait C hipapi, as it may result in
  // deadlock and not something an api should get into even by mistake
  // return: on success the returned buffer will have the capacity of max_length while size will be exactly the amount
  // bytes returned from hid device. Consider using shrink_to_fit() to reduce the buf size
  // on failure empty optional will be retruned
  std::optional<HIDData> read(std::size_t max_length = 100, ReadTimeoutMilli timeout = ReadTimeoutMilli{100});
  void write(HIDData const& buf);
  void write(HIDDataViewConst buf);


  std::optional<Report> receive_feature_report(ReportID report_id, std::size_t length = 100);
  void send_feature_report(Report& report);

 private:
  explicit Device(hid_device* handle, DeviceInfo device_info);

  hid_device* handle_;
  DeviceInfo device_info_;
};

}  // namespace hidapi
