#include "hidapi/usage.hpp"

namespace hidapi {

HIDUsagePage HIDUsage::page() const { return page_; }

HIDUsageID HIDUsage::usage_id() const { return usage_id_; }

HIDUsage::HIDUsage(HIDUsagePage page, HIDUsageID usage_id)
    : page_(page),
      usage_id_(usage_id) {}

}  // namespace hidapi
