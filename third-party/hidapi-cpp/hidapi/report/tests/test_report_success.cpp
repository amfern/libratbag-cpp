#include "hidapi/report.hpp"

#include "gtest/gtest.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <ranges>

// TODO: now that i have Report an ReportInternal, i endup doing duplicate
// tests, should i be doing duplicated tests? ans : yes, but have more nuanced
// tests in the internal implementation
TEST(ReportTest, CanInitialize) {
  hidapi::Report report(hidapi::ReportID{0x77}, std::size_t{16});
  auto data = report.reportData();
  data[0] = {0};
  data[1] = {1};
  data[2] = {2};
  data[3] = {3};
  data[4] = {4};
  data[5] = {5};
  data[6] = {6};

  ASSERT_EQ(report.reportID(), std::byte{0x77});
  assert(data[6] == std::byte{6});
}

TEST(ReportTest, CanInitiazlieAnyNumberOfbytes) {
  hidapi::Report report(
      hidapi::ReportID{0x77},
      std::byte{0},
      std::byte{1},
      std::byte{2},
      std::byte{3},
      std::byte{4},
      std::byte{5},
      std::byte{6},
      std::byte{7},
      std::byte{8},
      std::byte{9},
      std::byte{10},
      std::byte{11},
      std::byte{12},
      std::byte{13},
      std::byte{14},
      std::byte{15}
  );
}

TEST(ReportTest, CanFormatPrint) {
  hidapi::Report report(
      hidapi::ReportID{0x77},
      std::byte{0},
      std::byte{1},
      std::byte{2},
      std::byte{3},
      std::byte{4},
      std::byte{5},
      std::byte{6}
  );

  EXPECT_EQ(
      std::format("{}", report),
      "Report(reportID: 0x77, reportData: [0x00, 0x01, "
      "0x02, 0x03, 0x04, 0x05, 0x06])"
  );
}

// We test move and copy constructable, even if we didn't overwrite them
// it's about specifying what it suppose to do, i cannot tell if move would work
// correctlly.
TEST(ReportInternalTest, CanMove) {
  hidapi::Report report(hidapi::ReportID{0x77}, std::byte{12});
  auto newReport = hidapi::Report(std::move(report));

  ASSERT_EQ(newReport.reportID(), std::byte{0x77});
  ASSERT_EQ(newReport.reportData().front(), std::byte{12});

  report = std::move(newReport);
  ASSERT_EQ(report.reportID(), std::byte{0x77});
  ASSERT_EQ(report.reportData().front(), std::byte{12});

  ASSERT_DEATH(newReport.reportID(), ".*called on moved-from object");
  ASSERT_DEATH(newReport.setReport(std::byte{0x77}), ".*called on moved-from object");
  ASSERT_DEATH(newReport.reportData(), ".*called on moved-from object");
}

TEST(ReportInternalTest, CanMoveAndGoOutOfScope) {
  hidapi::Report report(hidapi::ReportID{0x77}, std::byte{12});
  {
    auto newReport(std::move(report));
  }
}

TEST(ReportInternalTest, CanCopy) {
  static_assert(std::copy_constructible<hidapi::Report>);
  static_assert(std::is_copy_assignable_v<hidapi::Report>);
}
