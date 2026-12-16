#include "mh22xx.h"
#include "tusb.h"
#include "cdc_uart.h"

#define RX_SIZE 1024U
#define TX_SIZE 512U
static uint8_t rx[RX_SIZE], tx[TX_SIZE];
static uint16_t rx_read;
static volatile uint16_t tx_read, tx_write;

static void configure(uint32_t baud, uint8_t stop, uint8_t parity) {
  const dma_cfg_t dma = {
    .periph_addr = (uint32_t)&USART1->dr,
    .mem_addr = (uint32_t)rx,
    .dir = DMA_DIR_PERIPH_TO_MEM,
    .buffer_size = RX_SIZE,
    .mem_inc = true,
    .periph_size = DMA_DATA_SIZE_BYTE,
    .mem_size = DMA_DATA_SIZE_BYTE,
    .mode = DMA_MODE_CIRCULAR,
    .priority = DMA_PRIO_HIGH,
  };
  usart_cfg_t uart;
  usart_cfg_default(&uart);
  uart.baudrate = (baud >= 1200 && baud <= 3000000) ? baud : 115200;
  uart.stop_bits = stop == 2 ? USART_STOP_BITS_2 : USART_STOP_BITS_1;
  uart.parity = parity == 1 ? USART_PARITY_ODD :
                parity == 2 ? USART_PARITY_EVEN : USART_PARITY_NONE;
  uart.word_len = uart.parity == USART_PARITY_NONE ? USART_WORD_LEN_8B : USART_WORD_LEN_9B;
  uart.mode = USART_MODE_TX_RX;

  NVIC_DisableIRQ(USART1_IRQn);
  usart_dma_disable(USART1, USART_DMA_RX);
  dma_disable(DMA1_CHANNEL5);
  usart_disable(USART1);
  usart_init(USART1, &uart);
  dma_deinit(DMA1_CHANNEL5);
  dma_init(DMA1_CHANNEL5, &dma);
  rx_read = 0;
  dma_enable(DMA1_CHANNEL5);
  usart_dma_enable(USART1, USART_DMA_RX);
  usart_enable(USART1);
  if (tx_read != tx_write) usart_it_enable(USART1, USART_IT_TXE);
  NVIC_EnableIRQ(USART1_IRQn);
}

void tud_cdc_line_coding_cb(uint8_t itf, cdc_line_coding_t const *coding) {
  if (!itf) configure(coding->bit_rate, coding->stop_bits, coding->parity);
}

void cdc_uart_init(void) {
  gpio_cfg_t pin = { .pins = GPIO_PIN_9, .speed = GPIO_SPEED_50MHZ, .mode = GPIO_MODE_AF_PP };
  rcc_apb2_clock_enable(RCC_APB2_GPIOA | RCC_APB2_USART1);
  rcc_ahb_clock_enable(RCC_AHB_DMA1);
  gpio_init(GPIOA, &pin);
  pin.pins = GPIO_PIN_10;
  pin.mode = GPIO_MODE_IN_FLOATING;
  gpio_init(GPIOA, &pin);
  NVIC_SetPriority(USART1_IRQn, 6);
  configure(115200, 0, 0);
}

void USART1_IRQHandler(void) {
  if (usart_it_flag_get(USART1, USART_IT_TXE)) {
    if (tx_read != tx_write) {
      usart_data_send(USART1, tx[tx_read]);
      tx_read = (tx_read + 1U) % TX_SIZE;
    } else {
      usart_it_disable(USART1, USART_IT_TXE);
    }
  }
}

void cdc_uart_task(void) {
  if (!tud_mounted()) return;

  // Leave unread bytes in TinyUSB until the UART FIFO has room.
  uint16_t room = (tx_read + TX_SIZE - tx_write - 1U) % TX_SIZE;
  if (room && tud_cdc_available()) {
    if (room > TX_SIZE - tx_write) room = TX_SIZE - tx_write;
    uint32_t n = tud_cdc_read(tx + tx_write, room);
    tx_write = (tx_write + n) % TX_SIZE;
    usart_it_enable(USART1, USART_IT_TXE);
  }

  uint16_t end = (RX_SIZE - dma_data_counter_get(DMA1_CHANNEL5)) % RX_SIZE;
  if (end != rx_read) {
    uint16_t count = (end > rx_read ? end : RX_SIZE) - rx_read;
    uint32_t n = tud_cdc_write(rx + rx_read, count);
    rx_read = (rx_read + n) % RX_SIZE;
    tud_cdc_write_flush();
  }
}
