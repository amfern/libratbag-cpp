#include "hidapi/detail/hid_usage_page_internal.hpp"

#include <utility>
#include <vector>

namespace hidapi {

// TODO: use std::variant here, because this variable type depends on HIDUsagePage value
// TODO: usage meaning is also an enum that changes based on the UsagePage enum
using HIDUsageId = uint16_t;
using HIDUsagePage = hidapi::detail::HIDUsagePageInternal;

class HIDUsage {
 public:
  HIDUsage(HIDUsagePage page, HIDUsage usage);

  HIDUsagePage page() const;
  HIDUsage usage() const;

  bool operator==(HIDUsage const&) const = default;

 private:
  HIDUsagePage page_;
  HIDUsage usage_;
};

using HIDUsageList = std::vector<hidapi::HIDUsage>;

}  // namespace hidapi

namespace std {

template <>
struct formatter<hidapi::HIDUsage> : formatter<string_view> {
  auto format(hidapi::HIDUsage const& usage, auto& ctx) const {
    return format_to(ctx.out(), "HIDUsagePageUsage(page: {}, usage: {:#06x})", usage.page(), usage.usage());
  }
};
}  // namespace std
