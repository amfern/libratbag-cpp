#include "hidapi/detail/hid_usage_page_internal.hpp"

#include <utility>
#include <vector>

namespace hidapi {

// TODO: use std::variant here, because this variable type depends on HIDUsagePage value
// TODO: usage meaning is also an enum that changes based on the UsagePage enum
using HIDUsage = uint16_t;
using HIDUsagePage = hidapi::detail::HIDUsagePageInternal;

class HIDUsagePageUsage {
 public:
  HIDUsagePageUsage(HIDUsagePage page, HIDUsage usage);

  HIDUsagePage page() const;
  HIDUsage usage() const;

  bool operator==(HIDUsagePageUsage const&) const = default;

 private:
  HIDUsagePage page_;
  HIDUsage usage_;
};

using HIDUsagePageUsageList = std::vector<hidapi::HIDUsagePageUsage>;

}  // namespace hidapi

namespace std {

template <>
struct formatter<hidapi::HIDUsagePageUsage> : formatter<string_view> {
  auto format(hidapi::HIDUsagePageUsage const& usage, auto& ctx) const {
    return format_to(
        ctx.out(),
        "HIDUsagePageUsage(page: {:#06x}, usage: {:#06x})",
        std::to_underlying(usage.page()),
        usage.usage()
    );
  }
};
}  // namespace std
