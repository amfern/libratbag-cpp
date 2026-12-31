#include "hidapi/hidapi.h"

#include <stdlib.h>

// TODO: why am i able to overwrite the symbol? shouldn't it complain?
// there was no redifinition error.
//            I wasn't able to overwrite with linker --wrap, it seems like all
//            "hid_enumerate" symbol was resolved and stripped in
//            bazel-bin/hidapi-cpp/libhidapi.so
struct hid_device_info HID_API_EXPORT* hid_enumerate(unsigned short vendor_id, unsigned short product_id) {
  struct hid_device_info* first = malloc(sizeof *first);
  struct hid_device_info* second = malloc(sizeof *second);
  struct hid_device_info* third = malloc(sizeof *third);
  first->path = "/mock/path";
  first->vendor_id = 0x1234;
  first->product_id = 0x4321;
  first->serial_number = L"serial number";
  first->release_number = 1;
  first->manufacturer_string = L"mock manufacturer";
  first->product_string = L"mock product";
  first->usage_page = 2;
  first->usage = 3;
  first->interface_number = 4;
  first->next = second;
  first->bus_type = HID_API_BUS_SPI;

  second->path = "/mock/path2";
  second->vendor_id = 0xabcd;
  second->product_id = 0xbcda;
  second->serial_number = L"serial number second";
  second->release_number = 1;
  second->manufacturer_string = L"mock manufacturer second";
  second->product_string = L"mock product second";
  second->usage_page = 2;
  second->usage = 3;
  second->interface_number = 4;
  second->next = third;
  second->bus_type = HID_API_BUS_USB;

  third->path = "/mock/path";
  third->vendor_id = 0x1234;
  third->product_id = 0x4321;
  third->serial_number = L"serial number";
  third->release_number = 1;
  third->manufacturer_string = L"mock manufacturer";
  third->product_string = L"mock product";
  third->usage_page = 5;
  third->usage = 4;
  third->interface_number = 4;
  third->next = NULL;
  third->bus_type = HID_API_BUS_SPI;

  return first;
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

HID_API_EXPORT hid_device* HID_API_CALL hid_open_path(char const* path) { return NULL; }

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

HID_API_EXPORT const wchar_t* HID_API_CALL hid_error(hid_device* dev) { return L"Success"; }

void HID_API_EXPORT hid_close(hid_device* dev) {}
