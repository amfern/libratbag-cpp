#include "hidapi/usage.hpp"

namespace hidapi {

UsagePage Usage::page() const { return page_; }

UsageID Usage::usage_id() const { return usage_id_; }

Usage::Usage(UsagePage page, UsageID usage_id)
    : page_(page),
      usage_id_(usage_id) {}

}  // namespace hidapi
