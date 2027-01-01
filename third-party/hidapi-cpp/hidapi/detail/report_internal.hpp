#pragma once

#include <span>
#include <vector>

namespace hidapi::detail {

using HIDData = std::vector<std::byte>;
using HIDDataView = std::span<std::byte>;
using HIDDataViewConst = std::span<const std::byte>;
using ReportID = std::byte;

// if based class was empty type, inhereting it would have saved data, but here
// it's not the case
class ReportInternal : private HIDData {
 public:
  template <std::same_as<std::byte>... Ts>
  ReportInternal(ReportID report, Ts... report_data)
      : HIDData{report, report_data...} {}

  // This will resize the vector and preallocte empty values
  // We assume the buffers are small and OS+compiler can handle zeroing out in
  // the cache line even before reaching the memory
  ReportInternal(ReportID report, std::size_t report_data_size);

  ReportInternal(ReportID report, HIDData const& data);

  bool operator==(ReportInternal const& rhs) const = default;
  std::strong_ordering operator<=>(ReportInternal const& rhs) const = default;

  // lifetime management
  bool isValid() const;

  // members
  ReportID reportID() const;
  void setReport(ReportID report_id);

  HIDDataView reportData();

  // get underlying Data
  // HIDData& data();

  // expose vector operations
  using HIDData::data;
  using HIDData::size;
};

}  // namespace hidapi::detail
