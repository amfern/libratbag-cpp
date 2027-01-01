#pragma once

#include "hidapi/detail/report_internal.hpp"

#include <sys/types.h>

#include <cstddef>
#include <cstdint>
#include <format>
#include <ranges>
#include <span>
#include <vector>

namespace hidapi {

// Reexport the following types from detail?
using hidapi::detail::HIDData;
using hidapi::detail::HIDDataView;
using hidapi::detail::HIDDataViewConst;
using hidapi::detail::ReportID;

class Report : private hidapi::detail::ReportInternal {
  // TODO: using friend means by classes are badley design, does it apply for
  // this case aswell?
  //       Where i want to limit the a access to raw data buffer only to my
  //       internal API?
  // ans:  sometimes it is ncessary, and can make the API looks simple to the
  // external users, and as long as it's hidden from the user
  friend class Device;

 public:
  // forward the constructors from base class
  using hidapi::detail::ReportInternal::ReportInternal;

  bool operator==(Report const& rhs) const = default;
  std::strong_ordering operator<=>(Report const& rhs) const = default;

  using hidapi::detail::ReportInternal::reportID;
  using hidapi::detail::ReportInternal::reportData;
  using hidapi::detail::ReportInternal::setReport;
};

}  // namespace hidapi

namespace std {

template <>
struct formatter<hidapi::ReportID> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator format(hidapi::ReportID& report_id, FormatContext& ctx) const {
    return format_to(ctx.out(), "{:#04x}", static_cast<unsigned char>(report_id));
  }
};

template <>
struct formatter<hidapi::HIDData> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator format(hidapi::HIDData& report_data, FormatContext& ctx) const {
    return format_to(ctx.out(), "{::#04x}", report_data | std::views::transform([](std::byte b) {
                                              return std::to_integer<unsigned char>(b);
                                            }));
  }
};

template <>
struct formatter<hidapi::Report> : formatter<string_view> {
  template <class FormatContext>
  typename FormatContext::iterator format(hidapi::Report& report, FormatContext& ctx) const {
    return format_to(ctx.out(), "Report(reportID: {}, reportData: {})", report.reportID(), report.reportData());
  }
};

}  // namespace std
