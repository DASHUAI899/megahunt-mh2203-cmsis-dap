#include "usb_app.h"
#include "tusb.h"
#include "DAP_config.h"
#include "DAP.h"
#include "cdc_uart.h"

#if DAP_PACKET_SIZE != CFG_TUD_HID_EP_BUFSIZE || DAP_PACKET_COUNT != 1
#error HID transport requires one 64-byte DAP packet
#endif

static uint8_t response[DAP_PACKET_SIZE];
static bool pending;

uint16_t tud_hid_get_report_cb(uint8_t instance, uint8_t id, hid_report_type_t type,
                               uint8_t *data, uint16_t length) {
  if (instance || id || type != HID_REPORT_TYPE_INPUT) return 0;
  if (length > sizeof(response)) length = sizeof(response);
  memcpy(data, response, length);
  return length;
}

void tud_hid_set_report_cb(uint8_t instance, uint8_t id, hid_report_type_t type,
                           const uint8_t *data, uint16_t length) {
  if (instance || id || type != HID_REPORT_TYPE_OUTPUT ||
      length != DAP_PACKET_SIZE || pending) return;
  memset(response, 0, sizeof(response));
  DAP_ExecuteCommand(data, response);
  // TinyUSB copies the response into its IN buffer before rearming OUT.
  pending = !tud_hid_report(0, response, sizeof(response));
}

void tud_mount_cb(void) {
  pending = false;
}

int main(void) {
  if (!usb_board_init()) while (1) {}
  DAP_Setup();
  cdc_uart_init();
  if (!usb_device_start()) while (1) {}

  while (1) {
    tud_task();
    if (pending && tud_mounted() && tud_hid_report(0, response, sizeof(response))) {
      pending = false;
    }
    cdc_uart_task();
  }
}
