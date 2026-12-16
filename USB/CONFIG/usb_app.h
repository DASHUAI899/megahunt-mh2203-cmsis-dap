#ifndef USB_APP_H
#define USB_APP_H

#include <stdbool.h>

bool usb_board_init(void);
bool usb_device_start(void);
void usb_board_tick(void);

#endif
