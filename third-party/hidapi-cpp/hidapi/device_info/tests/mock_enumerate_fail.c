#include "hidapi/hidapi.h"

#include <stdlib.h>

struct hid_device_info HID_API_EXPORT* hid_enumerate(unsigned short vendor_id, unsigned short product_id) {
  return NULL;
}

void HID_API_EXPORT hid_free_enumeration(struct hid_device_info* devs) { free(devs); }

// TODO: this test will work on linux only, maybe i should create a special
// variant for the mock in BUILD.bazel.hidapi
struct hid_device_ {
  int device_handle;
  int blocking;
  wchar_t* last_error_str;
  wchar_t* last_read_error_str;
  struct hid_device_info* device_info;
};


int HID_API_EXPORT HID_API_CALL hid_write(hid_device* dev, unsigned char const* data, size_t length) { return length; }

int HID_API_EXPORT HID_API_CALL
hid_read_timeout(hid_device* dev, unsigned char* data, size_t length, int milliseconds) {
  return -1;
}

int HID_API_EXPORT HID_API_CALL hid_send_feature_report(hid_device* dev, unsigned char const* data, size_t length) {
  return -1;
}

int HID_API_EXPORT HID_API_CALL hid_get_feature_report(hid_device* dev, unsigned char* data, size_t length) {
  return -1;
}

HID_API_EXPORT const wchar_t* HID_API_CALL hid_error(hid_device* dev) { return L"Couldn't create udev context"; }

void HID_API_EXPORT hid_close(hid_device* dev) { }

