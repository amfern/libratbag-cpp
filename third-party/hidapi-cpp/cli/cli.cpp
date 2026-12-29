#include "hidapi/device_info.hpp"
#include "hidapi/hid_report.hpp"
#include "hidapi/hidapi.hpp"

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string_view>
#include <utility>
#include <vector>

#include "argparse/argparse.hpp"

using hidapi::HIDDeviceInfo;

// enum class InputArgPos : std::size_t {
//   Exec = 0,
//   Command = 1,
//   VID = 2,
//   PID = 3,
//   BUFF = 4,
// };


void list_all_hid_devices() {
  auto deviceInfos = HIDDeviceInfo::enumerate_hid_devices();
  for (auto& info : deviceInfos) {
    std::println("{}.", info);
  }
}

int main(int argc, char *argv[]) {
  argparse::ArgumentParser program("hid");

  argparse::ArgumentParser list_command("list");
  list_command.add_description("List all HID devices");

  argparse::ArgumentParser send_command("send");
  send_command.add_description("Send command to hid device");
  send_command.add_argument("-v", "--vid")
    .required()
    .scan<'i', hidapi::VendorID>()
    .help("vid to probe");
  send_command.add_argument("-p", "--pid")
    .required()
    .scan<'i', hidapi::ProductID>()
    .help("pid to probe");
  send_command.add_argument("buff")
    .nargs(argparse::nargs_pattern::at_least_one)
    .scan<'i', std::uint8_t>()
    .help("bytes to be sent");

  program.add_subparser(list_command);
  program.add_subparser(send_command);

  try {
    program.parse_args(argc, argv);
  } catch (const std::exception& err) {
    std::println(stderr, "Error: {}", err.what());
    std::println(stderr, "{}", program);
    return 1;
  }

  if (program.is_subcommand_used(list_command)) {
    list_all_hid_devices();
  } else if (program.is_subcommand_used(send_command)) {
    auto vid = send_command.get<hidapi::VendorID>("vid");
    auto pid = send_command.get<hidapi::ProductID>("pid");
    //hidapi::HIDBuffer
    auto buf = send_command.get<std::vector<std::uint8_t>>("buff")
      | std::views::transform([](std::uint8_t b) { return static_cast<std::byte>(b); })
      | std::ranges::to<hidapi::HIDBuffer>(); // TODO(ask): i really don't like that to cast to hidbuffer, which is std::vector<std::byte>, i have to copy all elements to new std::vector

    // TODO(ask): can cast std::vector<std::uint8_t> to std::vector<std::byte>, without copying?
    //            they are both same size. so it should work? what cast should i use?
    
    std::println("send was used {:#x} {:#x}: {}", vid, pid, buf);

  } else {
    std::cerr << program;
  }

  return 0;
}


// int main(int argc, char *argv[]) {
//   if (argc < 1) {
//     // print_usage();
//     exit(1);
//   }

//   std::vector<std::string_view> args(argv, argv + argc);

//   // std::string_view command(argv[1], std::strlen(argv[1]));
//   auto &command = args[std::to_underlying(InputArgPos::Command)];

//   if (command == "list") {
//     // list_all_hid_devices();
//   } else if (command == "send") {
//     // Expected input: 0xAA 0xBB 0xCC 0xDD
//     hidapi::VendorID deviceVID = std::stoi(args[InputArgPos::VID], nullptr, 16);
//     hidapi::ProductID devicePID = std::stoi(args[InputArgPos::PID], nullptr, 16);
//     std::vector<std::byte> buff = std::span{args}.subspan(InputArgPos::BUFF) | std::ranges::transform([](auto value) {
//       // validate the input string is not larger than a byte of 8bit
//       return std::byte{std::stoi(value, nullptr, 16)};
//     });
//     // auto res = send_and_receive_response(deviceVID, devicePID, buff);
    
//   }
// }
