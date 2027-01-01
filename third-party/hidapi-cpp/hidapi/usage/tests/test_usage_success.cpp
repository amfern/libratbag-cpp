#include "hidapi/hid_report.hpp"

#include "gtest/gtest.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <ranges>

// TODO: now that i have HidReport an HidReportInternal, i endup doing duplicate
// tests, should i be doing duplicated tests? ans : yes, but have more nuanced
// tests in the internal implementation
TEST(UsageTest, CanInitialize) {
  hidapi::HIDUsagePageUsage usage(hidapi::HIDUsagePage::SimulationControlsPage, 3);

  ASSERT_EQ(usage.usage_page(), hidapi::HIDUsagePage::SimulationControlsPage);
  ASSERT_EQ(usage.usage(), 3);
}
