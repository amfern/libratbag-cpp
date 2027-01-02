#include "hidapi/detail/usage_page_internal.hpp"

#include <span>
#include <utility>
#include <vector>

namespace hidapi {

// TODO: use std::variant here, because this variable type depends on UsagePage value
// TODO: usage meaning is also an enum that changes based on the UsagePage enum
using UsageID = uint16_t;
using UsagePage = hidapi::detail::UsagePageInternal;

class Usage {
 public:
  Usage(UsagePage page, UsageID usage_id);

  UsagePage page() const;
  UsageID usage_id() const;

  bool operator==(Usage const&) const = default;

 private:
  UsagePage page_;
  UsageID usage_id_;
};

using UsageList = std::vector<hidapi::Usage>;
using UsageListView = std::span<hidapi::Usage const>;

}  // namespace hidapi

namespace std {

template <>
struct formatter<hidapi::Usage> : formatter<string_view> {
  auto format(hidapi::Usage const& usage, auto& ctx) const {
    return format_to(ctx.out(), "Usage(page: {}, usage: {:#06x})", usage.page(), usage.usage_id());
  }
};
}  // namespace std
