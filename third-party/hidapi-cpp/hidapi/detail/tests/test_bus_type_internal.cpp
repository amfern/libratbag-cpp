#include "hidapi/detail/bus_type_internal.hpp"

#include "gtest/gtest.h"

TEST(BusTypeToStringTest, CanReturnCorrectStringToEnum) {
  ASSERT_EQ(hidapi::detail::bus_type_to_string(hidapi::detail::BusTypeInternal::USB), "USB");
  ASSERT_EQ(hidapi::detail::bus_type_to_string(hidapi::detail::BusTypeInternal::Bluetooth), "Bluetooth");
  ASSERT_EQ(hidapi::detail::bus_type_to_string(hidapi::detail::BusTypeInternal::I2C), "I2C");
  ASSERT_EQ(hidapi::detail::bus_type_to_string(hidapi::detail::BusTypeInternal::SPI), "SPI");
  ASSERT_EQ(hidapi::detail::bus_type_to_string(hidapi::detail::BusTypeInternal::Unknown), "Unknown");
}

TEST(BusTypeToStringTest, CanFormatString) {
  ASSERT_EQ(std::format("This is {}", hidapi::detail::BusTypeInternal::USB), "This is USB");
}
