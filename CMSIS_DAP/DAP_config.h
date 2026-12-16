/*
 * CMSIS-DAP hardware configuration for MH22xx.
 * The MH22xx GPIO block is register-compatible with STM32F103.
 */
#ifndef __DAP_CONFIG_H__
#define __DAP_CONFIG_H__

#include <string.h>
#include "cmsis_compiler.h"
#include "device.h"

#define CPU_CLOCK               216000000U
#define IO_PORT_WRITE_CYCLES    2U

#define DAP_SWD                 1
#define DAP_JTAG                0
#define DAP_JTAG_DEV_CNT        0U
#define DAP_DEFAULT_PORT        1U
#define DAP_DEFAULT_SWJ_CLOCK   1000000U
#define DAP_PACKET_SIZE         64U
#define DAP_PACKET_COUNT        1U

#define SWO_UART                0
#define SWO_UART_DRIVER         0
#define SWO_UART_MAX_BAUDRATE   0U
#define SWO_MANCHESTER          0
#define SWO_BUFFER_SIZE         0U
#define SWO_STREAM              0
#define TIMESTAMP_CLOCK         CPU_CLOCK

#define DAP_UART                0
#define DAP_UART_DRIVER         0
#define DAP_UART_RX_BUFFER_SIZE 0U
#define DAP_UART_TX_BUFFER_SIZE 0U
#define DAP_UART_USB_COM_PORT   0

#define TARGET_FIXED            0

/* Target connector defaults. Change only these definitions for another PCB. */
#define DAP_GPIO                GPIOB
#define DAP_GPIO_CLOCK          RCC_APB2_GPIOB
#define DAP_SWCLK_PIN           GPIO_PIN_13
#define DAP_SWDIO_PIN           GPIO_PIN_14
#define DAP_nRESET_PIN          GPIO_PIN_12

/* PB12 is connected to target nRESET and drives it as an open-drain output. */
#define DAP_nRESET_CONNECTED    1

__STATIC_INLINE uint8_t DAP_CopyString(char *dst, const char *src) {
  uint8_t n = (uint8_t)strlen(src) + 1U;
  memcpy(dst, src, n);
  return n;
}

#define DAP_VENDOR_NAME "Megahunt"
#define DAP_PRODUCT_NAME "Megahunt DAP LINK"

__STATIC_INLINE uint8_t DAP_GetVendorString(char *str) {
  return DAP_CopyString(str, DAP_VENDOR_NAME);
}
__STATIC_INLINE uint8_t DAP_GetProductString(char *str) {
  return DAP_CopyString(str, DAP_PRODUCT_NAME);
}
__STATIC_INLINE uint8_t DAP_GetSerNumString(char *str) {
  static const char hex[] = "0123456789ABCDEF";
  uint32_t id[3];
  uint32_t i, j;
  id[0] = *(volatile uint32_t *)0x1FFFF7E8U;
  id[1] = *(volatile uint32_t *)0x1FFFF7ECU;
  id[2] = *(volatile uint32_t *)0x1FFFF7F0U;
  for (i = 0U; i < 3U; i++) {
    for (j = 0U; j < 8U; j++) {
      *str++ = hex[(id[i] >> (28U - j * 4U)) & 0x0FU];
    }
  }
  *str = '\0';
  return 25U;
}
__STATIC_INLINE uint8_t DAP_GetTargetDeviceVendorString(char *str) { (void)str; return 0U; }
__STATIC_INLINE uint8_t DAP_GetTargetDeviceNameString(char *str)   { (void)str; return 0U; }
__STATIC_INLINE uint8_t DAP_GetTargetBoardVendorString(char *str)  { (void)str; return 0U; }
__STATIC_INLINE uint8_t DAP_GetTargetBoardNameString(char *str)    { (void)str; return 0U; }
__STATIC_INLINE uint8_t DAP_GetProductFirmwareVersionString(char *str) {
  return DAP_CopyString(str, "2.2.4");
}

/* CRH pin configuration helpers: PB12..PB14 are all in CRH. */
__STATIC_FORCEINLINE void DAP_PinMode(uint32_t pin, uint32_t mode) {
  uint32_t pos = 0U;
  uint32_t mask = pin;
  while ((mask >>= 1U) != 0U) { pos++; }
  pos = (pos - 8U) * 4U;
  DAP_GPIO->crh = (DAP_GPIO->crh & ~(0x0FU << pos)) | (mode << pos);
}

__STATIC_INLINE void PORT_JTAG_SETUP(void) { }
__STATIC_INLINE void PORT_SWD_SETUP(void) {
  DAP_GPIO->bsrr = DAP_SWCLK_PIN | DAP_SWDIO_PIN | DAP_nRESET_PIN;
  DAP_PinMode(DAP_SWCLK_PIN,  0x03U); /* 50 MHz push-pull output */
  DAP_PinMode(DAP_SWDIO_PIN,  0x03U);
#if (DAP_nRESET_CONNECTED != 0)
  DAP_PinMode(DAP_nRESET_PIN, 0x07U); /* 50 MHz open-drain output */
#else
  DAP_PinMode(DAP_nRESET_PIN, 0x08U); /* unused: input pull-up */
#endif
}
__STATIC_INLINE void PORT_OFF(void) {
  DAP_GPIO->bsrr = DAP_SWCLK_PIN | DAP_SWDIO_PIN | DAP_nRESET_PIN;
  DAP_PinMode(DAP_SWCLK_PIN,  0x04U); /* floating input */
  DAP_PinMode(DAP_SWDIO_PIN,  0x04U);
  DAP_PinMode(DAP_nRESET_PIN, 0x08U); /* input pull-up */
}

__STATIC_FORCEINLINE uint32_t PIN_SWCLK_TCK_IN(void) { return (DAP_GPIO->idr & DAP_SWCLK_PIN) ? 1U : 0U; }
__STATIC_FORCEINLINE void PIN_SWCLK_TCK_SET(void) { DAP_GPIO->bsrr = DAP_SWCLK_PIN; }
__STATIC_FORCEINLINE void PIN_SWCLK_TCK_CLR(void) { DAP_GPIO->brr  = DAP_SWCLK_PIN; }
__STATIC_FORCEINLINE uint32_t PIN_SWDIO_TMS_IN(void) { return (DAP_GPIO->idr & DAP_SWDIO_PIN) ? 1U : 0U; }
__STATIC_FORCEINLINE void PIN_SWDIO_TMS_SET(void) { DAP_GPIO->bsrr = DAP_SWDIO_PIN; }
__STATIC_FORCEINLINE void PIN_SWDIO_TMS_CLR(void) { DAP_GPIO->brr  = DAP_SWDIO_PIN; }
__STATIC_FORCEINLINE uint32_t PIN_SWDIO_IN(void) { return (DAP_GPIO->idr & DAP_SWDIO_PIN) ? 1U : 0U; }
__STATIC_FORCEINLINE void PIN_SWDIO_OUT(uint32_t bit) {
  if ((bit & 1U) != 0U) DAP_GPIO->bsrr = DAP_SWDIO_PIN;
  else                   DAP_GPIO->brr  = DAP_SWDIO_PIN;
}
__STATIC_FORCEINLINE void PIN_SWDIO_OUT_ENABLE(void)  { DAP_PinMode(DAP_SWDIO_PIN, 0x03U); }
__STATIC_FORCEINLINE void PIN_SWDIO_OUT_DISABLE(void) {
  DAP_GPIO->bsrr = DAP_SWDIO_PIN;
  DAP_PinMode(DAP_SWDIO_PIN, 0x08U); /* input pull-up */
}

__STATIC_FORCEINLINE uint32_t PIN_TDI_IN(void) { return 0U; }
__STATIC_FORCEINLINE void PIN_TDI_OUT(uint32_t bit) { (void)bit; }
__STATIC_FORCEINLINE uint32_t PIN_TDO_IN(void) { return 0U; }
__STATIC_FORCEINLINE uint32_t PIN_nTRST_IN(void) { return 1U; }
__STATIC_FORCEINLINE void PIN_nTRST_OUT(uint32_t bit) { (void)bit; }
__STATIC_FORCEINLINE uint32_t PIN_nRESET_IN(void) {
#if (DAP_nRESET_CONNECTED != 0)
  return (DAP_GPIO->idr & DAP_nRESET_PIN) ? 1U : 0U;
#else
  return 1U;
#endif
}
__STATIC_FORCEINLINE void PIN_nRESET_OUT(uint32_t bit) {
#if (DAP_nRESET_CONNECTED != 0)
  if (bit) DAP_GPIO->bsrr = DAP_nRESET_PIN;
  else     DAP_GPIO->brr  = DAP_nRESET_PIN;
#else
  (void)bit;
#endif
}

__STATIC_INLINE void LED_CONNECTED_OUT(uint32_t bit) { (void)bit; }
__STATIC_INLINE void LED_RUNNING_OUT(uint32_t bit)   { (void)bit; }
__STATIC_INLINE uint32_t TIMESTAMP_GET(void) { return DWT->CYCCNT; }

__STATIC_INLINE void DAP_SETUP(void) {
  rcc_apb2_clock_enable(DAP_GPIO_CLOCK);
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
  DWT->CYCCNT = 0U;
  DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
  PORT_OFF();
}
__STATIC_INLINE uint8_t RESET_TARGET(void) { return 0U; }

#endif
