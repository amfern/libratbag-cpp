#include "hidapi/usage.hpp"

#include "gtest/gtest.h"

// TODO: now that i have HidReport an HidReportInternal, i endup doing duplicate
// tests, should i be doing duplicated tests? ans : yes, but have more nuanced
// tests in the internal implementation
TEST(UsageTest, CanInitialize) {
  hidapi::Usage usage(hidapi::UsagePage::SimulationControlsPage, 3);

  ASSERT_EQ(usage.page(), hidapi::UsagePage::SimulationControlsPage);
  ASSERT_EQ(usage.usage_id(), 3);
}
