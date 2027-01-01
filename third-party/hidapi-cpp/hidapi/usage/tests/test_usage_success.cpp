#include "hidapi/usage.hpp"

#include "gtest/gtest.h"


// TODO: now that i have HidReport an HidReportInternal, i endup doing duplicate
// tests, should i be doing duplicated tests? ans : yes, but have more nuanced
// tests in the internal implementation
TEST(UsageTest, CanInitialize) {
  hidapi::HIDUsagePageUsage usage(hidapi::HIDUsagePage::SimulationControlsPage, 3);

  ASSERT_EQ(usage.page(), hidapi::HIDUsagePage::SimulationControlsPage);
  ASSERT_EQ(usage.usage(), 3);
}
