#include "hidapi/usage.hpp"

namespace hidapi {

HIDUsagePage HIDUsagePageUsage::page() const {
  return page_;
}

HIDUsage HIDUsagePageUsage::usage() const {
  return usage_;
}

HIDUsagePageUsage::HIDUsagePageUsage(HIDUsagePage page, HIDUsage usage)
    : page_(page),
      usage_(usage) {}

}  // namespace hidapi
