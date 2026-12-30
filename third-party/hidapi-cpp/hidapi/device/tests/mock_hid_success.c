#include "hidapi/hidapi.h"

#include <stdlib.h>

int HID_API_EXPORT HID_API_CALL hid_write(hid_device* dev, unsigned char const* data, size_t length) { return length; }

int HID_API_EXPORT HID_API_CALL
hid_read_timeout(hid_device* dev, unsigned char* data, size_t length, int milliseconds) {
  size_t mocked_size = 64;
  for (int i = 0; i < mocked_size; i++) {
    data[i] = i;
  }

  return mocked_size;
}

int HID_API_EXPORT HID_API_CALL hid_send_feature_report(hid_device* dev, unsigned char const* data, size_t length) {
  return length;
}

int HID_API_EXPORT HID_API_CALL hid_get_feature_report(hid_device* dev, unsigned char* data, size_t length) {
  for (int i = 1; i < length; i++) {
    data[i] = i - 1;
  }

  return length;
}

HID_API_EXPORT const wchar_t* HID_API_CALL hid_error(hid_device* dev) { return L"Success"; }
