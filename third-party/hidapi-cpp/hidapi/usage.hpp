#include "hidapi/detail/hid_usage_page_internal.hpp"

#include <span>
#include <utility>
#include <vector>

namespace hidapi {

// TODO: use std::variant here, because this variable type depends on HIDUsagePage value
// TODO: usage meaning is also an enum that changes based on the UsagePage enum
using HIDUsageID = uint16_t;
using HIDUsagePage = hidapi::detail::HIDUsagePageInternal;

class HIDUsage {
 public:
  HIDUsage(HIDUsagePage page, HIDUsageID usage_id);

  HIDUsagePage page() const;
  HIDUsageID usage_id() const;

  bool operator==(HIDUsage const&) const = default;

 private:
  HIDUsagePage page_;
  HIDUsageID usage_id_;
};

using HIDUsageList = std::vector<hidapi::HIDUsage>;
using HIDUsageListView = std::span<hidapi::HIDUsage const>;

}  // namespace hidapi

namespace std {

template <>
struct formatter<hidapi::HIDUsage> : formatter<string_view> {
  auto format(hidapi::HIDUsage const& usage, auto& ctx) const {
    return format_to(ctx.out(), "HIDUsage(page: {}, usage: {:#06x})", usage.page(), usage.usage_id());
  }
};
}  // namespace std
