#include "hidapi/hid_report.hpp"
#include "hidapi/hidapi.hpp"
#include "cli/commands.hpp"

#include <algorithm>
#include <iostream>
#include <optional>
#include <utility>
#include <vector>

#include "argparse/argparse.hpp"

using hidapi::HIDDeviceInfo;

namespace hidapi::cli {
  using argparse::ArgumentParser;

  template <typename T>
  concept CLICallbackLike = requires(
      T obj,
      hidapi::DeviceID devId,
      std::optional<hidapi::HIDPath> path,
      hidapi::HIDBuffer buf,
      hidapi::HIDReport report,
      std::ostream& oss
  ) {
    { obj.list(oss) } -> std::same_as<void>;

    { obj.send(devId, path, buf, oss) } -> std::same_as<void>;

    { obj.send_feature_report(devId, path, report, oss) } -> std::same_as<void>;
  };

  template <CLICallbackLike T>
  class CLI {
   public:
    CLI(T callbacks)
        : callbacks_(callbacks),
          program_("hid"),
          list_command_("list"),
          send_command_("send"),
          send_report_command_("send-report") {

      // TODO(ask): i am calling those function, but what if they allocate memoery with new? that would be bad.
      //            Do i need to read the documentation to check if a new memoery is allocated?
      //            I which there where some kind of mechanisem in C++ to let me know an new will be called by this
      //            function
      list_command_.add_description("List all HID devices");
      program_.add_subparser(list_command_);

      send_command_.add_description("Send command to hid device");
      send_command_.add_argument("-v", "--vid").required().scan<'i', hidapi::VendorID>().help("vid to probe");
      send_command_.add_argument("-p", "--pid").required().scan<'i', hidapi::ProductID>().help("pid to probe");
      send_command_.add_argument("-d", "--path").help("filter out device by the path ");
      send_command_.add_argument("buff")
          .nargs(argparse::nargs_pattern::at_least_one)
          .scan<'i', std::uint8_t>()
          .help("bytes to be sent");
      program_.add_subparser(send_command_);

      send_report_command_.add_description("Send feature report to hid device");
      send_report_command_.add_argument("-v", "--vid").required().scan<'i', hidapi::VendorID>().help("vid to probe");
      send_report_command_.add_argument("-p", "--pid").required().scan<'i', hidapi::ProductID>().help("pid to probe");
      send_report_command_.add_argument("-i", "--id").required().scan<'i', std::uint8_t>().help("report id to send");
      send_report_command_.add_argument("-d", "--path").help("filter out device by the path ");
      send_report_command_.add_argument("data")
          .nargs(argparse::nargs_pattern::at_least_one)
          .scan<'i', std::uint8_t>()
          .help("bytes to be sent");
      program_.add_subparser(send_report_command_);
    }

   void parse_and_exec(int argc, char *argv[]) {
      program_.parse_args(argc, argv);

      if (program_.is_subcommand_used(list_command_)) {
        callbacks_.list(std::cout);
      } else if (program_.is_subcommand_used(send_command_)) {
        auto vid = send_command_.get<hidapi::VendorID>("--vid");
        auto pid = send_command_.get<hidapi::ProductID>("--pid");
        auto path = send_command_.present<std::string>("--path");
        hidapi::DeviceID device_id(vid, pid);
        auto buf = send_command_.get<std::vector<std::uint8_t>>("buff") |
                   std::views::transform([](std::uint8_t b) { return static_cast<std::byte>(b); }) |
                   std::ranges::to<hidapi::HIDBuffer>();  // TODO(ask): i really don't like that to cast to hidbuffer,
                                                          // which is std::vector<std::byte>, i have to copy all
                                                          // elements to new std::vector

        // TODO(ask): can cast std::vector<std::uint8_t> to std::vector<std::byte>, without copying?
        //            they are both same size. so it should work? what cast should i use?

        callbacks_.send(device_id, path, buf, std::cout);
      } else if (program_.is_subcommand_used(send_report_command_)) {
        auto vid = send_report_command_.get<hidapi::VendorID>("--vid");
        auto pid = send_report_command_.get<hidapi::ProductID>("--pid");
        auto path = send_report_command_.present<std::string>("--path");
        auto report_id = hidapi::ReportID{send_report_command_.get<std::uint8_t>("--id")};
        hidapi::DeviceID device_id(vid, pid);
        auto data = send_report_command_.get<std::vector<std::uint8_t>>("data") |
          std::views::transform([](std::uint8_t b) { return static_cast<std::byte>(b); }) |
          std::ranges::to<std::vector<std::byte>>();

        // TODO(ask): can cast std::vector<std::uint8_t> to std::vector<std::byte>, without copying?
        //            they are both same size. so it should work? what cast should i use?

        hidapi::HIDReport report(report_id, hidapi::ReportData{data});

        callbacks_.send_feature_report(device_id, path, report, std::cout);
      }
    }

    void print_help() { std::println(stderr, "{}", program_); }

  private:
    T callbacks_;
    ArgumentParser program_;
    ArgumentParser list_command_;
    ArgumentParser send_command_;
    ArgumentParser send_report_command_;
  };

}  // namespace hidapi::cli

int main(int argc, char *argv[]) {
  hidapi::cli::Commands callbacks;
  hidapi::cli::CLI cli(callbacks);

  try {
    cli.parse_and_exec(argc, argv);
  } catch (std::exception const& err) {
    std::println(stderr, "Error: {}", err.what());
    cli.print_help();
    return 1;
  }

  return 0;
}

// TODO:
// reference commands
// bazel run //cli -- send --vid 0x046d --pid 0xc332 --path /dev/hidraw1 0x10 0xff 0x00 0x18 0x00 0x00 0x00
// builddir/hidpp20-dump-page 0x0 0x0 /dev/hidraw1
