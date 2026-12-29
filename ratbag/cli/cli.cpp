#include "ratbag/lib/libratbag.hpp"

// #include <format>
#include <iostream>

// using ratbag::lib::Device;
using hidapi::HIDDeviceInfo;


static constexpr hidapi::VendorID G502_VID = 0x046d;
static constexpr hidapi::ProductID G502_PID = 0xc332;


// constexpr auto REPORT_ID_SHORT = hidapi::ReportID{0x01};
// constexpr auto REPORT_ID_LONG = hidapi::ReportID{0x10};

// constexpr auto SHORT_MESSAGE_LENGTH = 7;
// constexpr auto LONG_MESSAGE_LENGTH = 20;

#define SHORT_MESSAGE_LENGTH			7
#define LONG_MESSAGE_LENGTH			20

#define CMD_FEATURE_SET_GET_COUNT			0x00


struct _hidpp20_message {
	uint8_t report_id;
	uint8_t device_idx;
	uint8_t sub_id;
	uint8_t address;
	uint8_t parameters[LONG_MESSAGE_LENGTH - 4U];
} __attribute__((packed));

union hidpp20_message {
	struct _hidpp20_message msg;
	uint8_t data[LONG_MESSAGE_LENGTH];
};

int main() {
  // auto deviceInfos = HIDDeviceInfo::enumerate_hid_devices();
  // std::println("List of HID devices");

  // for (auto& info : deviceInfos) {
  //   std::println("Available: {}.", info);
  // }

  hidapi::HIDDeviceInfoList deviceInfos = HIDDeviceInfo::enumerate_hid_devices({G502_VID, G502_PID});

  // // open he hidreport with vendor extension
  // auto vendor_device_info = std::ranges::find(deviceInfos, hidapi::HIDUsagePage::VendorDefinedStart, &HIDDeviceInfo::usage_page);
  // if (vendor_device_info == deviceInfos.end()) {
  //   std::println("no g502 vendor info found, quiting");
  //   exit(0);
  // }
  
  auto vendor_device_info = std::move(deviceInfos[5]);
  
  // hidapi::ReportID report_id;
  // std::size_t msg_len;
  
  // if (vendor_device_info.usage()) {
  //   report_id = REPORT_ID_SHORT;
  //   msg_len = SHORT_MESSAGE_LENGTH;
  // } else {
  //   report_id = REPORT_ID_LONG;
  //   msg_len = LONG_MESSAGE_LENGTH;
  // }
  auto device = hidapi::HIDDevice::open(std::move(vendor_device_info));
  // auto read_res = device.receive_feature_report(report_id, msg_len);
  // read_res.value();

  // // hidpp20_onboard_profiles_get_profiles_desc
  // uint8_t feature_index;
  // union hidpp20_message msg = {
  //     .msg.report_id = REPORT_ID_SHORT,
  //     .msg.device_idx = device->index,
  //     .msg.address = CMD_ONBOARD_PROFILES_GET_PROFILES_DESCR,
  // };

  //   feature_index = hidpp_root_get_feature_idx(device,
  //   					   HIDPP_PAGE_ONBOARD_PROFILES);


  // hidpp20_feature_set_get_count

  // for logitech hidpp20 protocol
  // https://github.com/libratbag/libratbag/blob/f77322f9c8fa3d6ef27685628a5bed8080954ac9/src/hidpp20.c#L122
  // read hid report hidpp20_request_command_allow_error
  // https://github.com/libratbag/libratbag/blob/f77322f9c8fa3d6ef27685628a5bed8080954ac9/src/hidpp20.c#L1856
  // get profile description
  //
  // It seems like the SHORT reports is based of
  // https://github.com/libratbag/libratbag/blob/f77322f9c8fa3d6ef27685628a5bed8080954ac9/src/hidpp-generic.c#L295

  return 0;
}


static int
hidpp20_feature_set_get_count(struct hidpp20_device *device, uint8_t reg)
{
    // TOOD: how is the index set? where is it set from?
	int rc;
	union hidpp20_message msg = {
		.msg.report_id = REPORT_ID_SHORT,
		.msg.device_idx = 0x01,
		.msg.sub_id = reg,
		.msg.address = CMD_FEATURE_SET_GET_COUNT,
	};

	rc = hidpp20_request_command(device, &msg);
	if (rc)
		return rc;

	return msg.msg.parameters[0];
}

static int
hidpp20_request_command(struct hidpp20_device *device, union hidpp20_message *msg)
{
	union hidpp20_message read_buffer;
	int ret;
	uint8_t hidpp_err = 0;
	size_t msg_len;

	/* msg->address is 4 MSB: subcommand, 4 LSB: 4-bit SW identifier so
	 * the device knows who to respond to. kernel uses 0x1 */
	const int DEVICE_SW_ID = 0x8;

	if (msg->msg.address & 0xf) {
		hidpp_log_raw(&device->base, "hidpp20 error: sw address is already set\n");
		return -EINVAL;
	}
	msg->msg.address |= DEVICE_SW_ID;

	/* some mice don't support short reports */
	if (msg->msg.report_id == REPORT_ID_SHORT && !(device->base.supported_report_types & HIDPP_REPORT_SHORT))
		msg->msg.report_id = REPORT_ID_LONG;

	/* sanity check */
	if (msg->msg.report_id == REPORT_ID_LONG && !(device->base.supported_report_types & HIDPP_REPORT_LONG)) {
		hidpp_log_error(&device->base, "hidpp20: trying to use unsupported report type\n");
		return -EINVAL;
	}

	msg_len = msg->msg.report_id == REPORT_ID_SHORT ? SHORT_MESSAGE_LENGTH : LONG_MESSAGE_LENGTH;

	/* Send the message to the Device */
	ret = hidpp_write_command(&device->base, msg->data, msg_len);
	if (ret)
		goto out_err;

	/*
	 * Now read the answers from the device:
	 * loop until we get the actual answer or an error code.
	 */
	do {
		ret = hidpp_read_response(&device->base, read_buffer.data, LONG_MESSAGE_LENGTH);

		/* Wait and retry if the USB timed out */
		if (ret == -ETIMEDOUT) {
			msleep(10);
			ret = hidpp_read_response(&device->base, read_buffer.data, LONG_MESSAGE_LENGTH);
		}

		if (read_buffer.msg.report_id != REPORT_ID_SHORT &&
		    read_buffer.msg.report_id != REPORT_ID_LONG)
			continue;

		/* actual answer */
		if (read_buffer.msg.sub_id == msg->msg.sub_id &&
		    read_buffer.msg.address == msg->msg.address)
			break;

		/* error */
		if ((read_buffer.msg.sub_id == __ERROR_MSG ||
		     read_buffer.msg.sub_id == 0xff) &&
		    read_buffer.msg.address == msg->msg.sub_id &&
		    read_buffer.msg.parameters[0] == msg->msg.address) {
			hidpp_err = read_buffer.msg.parameters[1];
			if (allow_error)
				hidpp_log_debug(&device->base,
						"    HID++ error from the device (%d): %s (%02x)\n",
						read_buffer.msg.device_idx,
						hidpp20_errors[hidpp_err] ? hidpp20_errors[hidpp_err] : "Undocumented error code",
						hidpp_err);
			else
				hidpp_log_error(&device->base,
						"    HID++ error from the device (%d): %s (%02x)\n",
						read_buffer.msg.device_idx,
						hidpp20_errors[hidpp_err] ? hidpp20_errors[hidpp_err] : "Undocumented error code",
						hidpp_err);
			break;
		}
	} while (ret > 0);

	if (ret < 0) {
		hidpp_log_error(&device->base, "    USB error: %s (%d)\n", strerror(-ret), -ret);
		perror("write");
		goto out_err;
	}

	if (!hidpp_err) {
		/* copy the answer for the caller */
		*msg = read_buffer;
	}

	ret = hidpp_err;

out_err:
	return ret;
}
