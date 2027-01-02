#include "hidapi/detail/report_internal.hpp"

#include <cassert>
#include <cstddef>

namespace hidapi::detail {

ReportInternal::ReportInternal(ReportID report, std::size_t report_data_size)
    : HIDData(report_data_size + 1) {
  setReport(report);
}

ReportInternal::ReportInternal(ReportID report, HIDData const& data)
    : ReportInternal{report, data.size()} {
  std::ranges::copy(data, begin() + 1);
}

bool ReportInternal::isValid() const { return !empty(); }

ReportID ReportInternal::reportID() const {
  assert("called on moved-from object" && isValid());
  return front();
};

void ReportInternal::setReport(ReportID report_id) {
  assert("called on moved-from object" && isValid());
  front() = report_id;
};

HIDDataView ReportInternal::reportData() {
  assert("called on moved-from object" && isValid());
  // return everything except the first byte which is the report
  return {this->begin() + 1, this->end()};
};

// HIDData& ReportInternal::data() {
//   assert("called on moved-from object" && isValid());
//   return *this;
// };

}  // namespace hidapi::detail
