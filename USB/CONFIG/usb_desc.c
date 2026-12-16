#include "usb_desc.h"

/* VID/PID 0xC251/0xF001 is the Arm CMSIS-DAP example allocation. */
const uint8_t CMSIS_DAP_DeviceDescriptor[CMSIS_DAP_SIZ_DEVICE_DESC] = {
  0x12, USB_DEVICE_DESCRIPTOR_TYPE, 0x00, 0x02,
  0xEF, 0x02, 0x01, 0x40,
  0x51, 0xC2, 0x01, 0xF0, 0x24, 0x02,
  1, 2, 3, 1
};

const uint8_t CMSIS_DAP_ConfigDescriptor[CMSIS_DAP_SIZ_CONFIG_DESC] = {
  0x09, USB_CONFIGURATION_DESCRIPTOR_TYPE, CMSIS_DAP_SIZ_CONFIG_DESC, 0x00,
  0x03, 0x01, 0x00, 0x80, 0x32,

  /* HID uses separate FSDEV registers for IN and OUT. */
  0x09, USB_INTERFACE_DESCRIPTOR_TYPE, 0x00, 0x00, 0x02,
  0x03, 0x00, 0x00, 0x04,
  0x09, HID_DESCRIPTOR_TYPE, 0x11, 0x01, 0x00, 0x01,
  0x22, CMSIS_DAP_SIZ_REPORT_DESC, 0x00,
  0x07, USB_ENDPOINT_DESCRIPTOR_TYPE, 0x81, 0x03, 0x40, 0x00, 0x01,
  0x07, USB_ENDPOINT_DESCRIPTOR_TYPE, 0x05, 0x03, 0x40, 0x00, 0x01,

  /* Interfaces 1 and 2: CDC ACM function. */
  0x08, 0x0B, 0x01, 0x02, 0x02, 0x02, 0x01, 0x02,

  /* CDC communication interface. */
  0x09, USB_INTERFACE_DESCRIPTOR_TYPE, 0x01, 0x00, 0x01,
  0x02, 0x02, 0x01, 0x00,
  0x05, 0x24, 0x00, 0x10, 0x01,
  0x05, 0x24, 0x01, 0x00, 0x02,
  0x04, 0x24, 0x02, 0x02,
  0x05, 0x24, 0x06, 0x01, 0x02,
  0x07, USB_ENDPOINT_DESCRIPTOR_TYPE, 0x82, 0x03, 0x08, 0x00, 0x10,

  /* CDC data interface. */
  0x09, USB_INTERFACE_DESCRIPTOR_TYPE, 0x02, 0x00, 0x02,
  0x0A, 0x00, 0x00, 0x00,
  0x07, USB_ENDPOINT_DESCRIPTOR_TYPE, 0x03, 0x02, 0x40, 0x00, 0x00,
  0x07, USB_ENDPOINT_DESCRIPTOR_TYPE, 0x84, 0x02, 0x40, 0x00, 0x00
};

const uint8_t CMSIS_DAP_ReportDescriptor[CMSIS_DAP_SIZ_REPORT_DESC] = {
  0x06, 0x00, 0xFF, 0x09, 0x01, 0xA1, 0x01,
  0x15, 0x00, 0x26, 0xFF, 0x00, 0x75, 0x08,
  0x95, 0x40, 0x09, 0x01, 0x81, 0x02,
  0x95, 0x40, 0x09, 0x02, 0x91, 0x02, 0xC0
};

#include "tusb.h"
#include "DAP_config.h"

uint8_t const *tud_descriptor_device_cb(void) {
  return CMSIS_DAP_DeviceDescriptor;
}

uint8_t const *tud_descriptor_configuration_cb(uint8_t index) {
  return index == 0 ? CMSIS_DAP_ConfigDescriptor : NULL;
}

uint8_t const *tud_hid_descriptor_report_cb(uint8_t instance) {
  return instance == 0 ? CMSIS_DAP_ReportDescriptor : NULL;
}

uint16_t const *tud_descriptor_string_cb(uint8_t index, uint16_t langid) {
  static uint16_t desc[32];
  char serial[25];
  const char *text;
  (void)langid;
  switch (index) {
    case 0:
      desc[0] = (TUSB_DESC_STRING << 8) | 4;
      desc[1] = 0x0409;
      return desc;
    case 1: text = DAP_VENDOR_NAME; break;
    case 2: text = DAP_PRODUCT_NAME " CMSIS-DAP"; break;
    case 3:
      DAP_GetSerNumString(serial);
      text = serial;
      break;
    case 4: text = "CMSIS-DAP"; break;
    default: return NULL;
  }
  size_t len = strlen(text);
  if (len >= TU_ARRAY_SIZE(desc)) return NULL;
  desc[0] = (TUSB_DESC_STRING << 8) | (2 * len + 2);
  for (size_t i = 0; i < len; ++i) desc[i + 1] = (uint8_t)text[i];
  return desc;
}
