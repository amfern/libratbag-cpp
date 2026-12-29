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

  template <typename ListCallback, typename SendCallback>
  requires std::invocable<ListCallback, std::ostream&> &&
      std::invocable<SendCallback, hidapi::DeviceID, std::optional<hidapi::HIDPath>, hidapi::HIDBuffer, std::ostream&>
  class CLI {
   public:
    CLI(ListCallback list_callback, SendCallback send_callback)
        : list_callback_(list_callback),
          send_callback_(send_callback),
          program_("hid"),
          list_command_("list"),
          send_command_("send") {

      // TODO(ask): i am calling those function, but what if they allocate memoery with new? that would be bad.
      //            Do i need to read the documentation to check if a new memoery is allocated?
      //            I which there where some kind of mechanisem in C++ to let me know an new will be called by this
      //            function
      list_command_.add_description("List all HID devices");

      send_command_.add_description("Send command to hid device");
      send_command_.add_argument("-v", "--vid").required().scan<'i', hidapi::VendorID>().help("vid to probe");
      send_command_.add_argument("-p", "--pid").required().scan<'i', hidapi::ProductID>().help("pid to probe");
      send_command_.add_argument("-d", "--path").help("filter out device by the path ");
      send_command_.add_argument("buff")
          .nargs(argparse::nargs_pattern::at_least_one)
          .scan<'i', std::uint8_t>()
          .help("bytes to be sent");

      program_.add_subparser(list_command_);
      program_.add_subparser(send_command_);
    }

   void parse_and_exec(int argc, char *argv[]) {
      program_.parse_args(argc, argv);

      if (program_.is_subcommand_used(list_command_)) {
        list_callback_(std::cout);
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

        send_callback_(device_id, path, buf, std::cout);
      }
    }

    void print_help() { std::println(stderr, "{}", program_); }

  private:
    ListCallback list_callback_;
    SendCallback send_callback_;
    ArgumentParser program_;
    ArgumentParser list_command_;
    ArgumentParser send_command_;
  };

}  // namespace hidapi::cli

int main(int argc, char *argv[]) {
  using hidapi::cli::Commands;
  hidapi::cli::CLI cli(Commands::list_all_hid_devices, Commands::send_buffer_to_hid_device);

  try {
    cli.parse_and_exec(argc, argv);
  } catch (std::exception const& err) {
    std::println(stderr, "Error: {}", err.what());
    cli.print_help();
    return 1;
  }

  return 0;
}
