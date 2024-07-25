#include "uart_port.h"

#include "ch32v10x.h"
#include "build_config.h"

#define GC_UART_RING_MASK (GC_LINK_RX_RING_SIZE - 1u)

typedef char gc_uart_ring_size_check[
    ((GC_LINK_RX_RING_SIZE & GC_UART_RING_MASK) == 0u &&
     GC_LINK_RX_RING_SIZE <= 256u)
        ? 1
        : -1];

static volatile uint8_t g_rx_ring[GC_LINK_RX_RING_SIZE];
static volatile uint8_t g_rx_head = 0;
static volatile uint8_t g_rx_tail = 0;

void uart_port_init(uint32_t baudrate) {
  RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

  GPIO_InitTypeDef gpio;
  gpio.GPIO_Pin = GPIO_Pin_2;
  gpio.GPIO_Speed = GPIO_Speed_50MHz;
  gpio.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_Init(GPIOA, &gpio);

  gpio.GPIO_Pin = GPIO_Pin_3;
  gpio.GPIO_Mode = GPIO_Mode_IN_FLOATING;
  GPIO_Init(GPIOA, &gpio);

  USART_InitTypeDef usart;
  usart.USART_BaudRate = baudrate;
  usart.USART_WordLength = USART_WordLength_8b;
  usart.USART_StopBits = USART_StopBits_1;
  usart.USART_Parity = USART_Parity_No;
  usart.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
  usart.USART_Mode = USART_Mode_Tx | USART_Mode_Rx;
  USART_Init(USART2, &usart);

  USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

  NVIC_InitTypeDef nvic;
  nvic.NVIC_IRQChannel = USART2_IRQn;
  nvic.NVIC_IRQChannelPreemptionPriority = 2;
  nvic.NVIC_IRQChannelSubPriority = 1;
  nvic.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&nvic);

  USART_Cmd(USART2, ENABLE);
}

void uart_port_write(const uint8_t* data, uint32_t length) {
  for (uint32_t i = 0; i < length; ++i) {
    USART_SendData(USART2, data[i]);
    while (USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET) {
    }
  }
  while (USART_GetFlagStatus(USART2, USART_FLAG_TC) == RESET) {
  }
}

bool uart_port_read(uint8_t* out_byte) {
  if (out_byte == 0) {
    return false;
  }
  const uint8_t tail = g_rx_tail;
  if (tail == g_rx_head) {
    return false;
  }
  *out_byte = g_rx_ring[tail];
  g_rx_tail = (uint8_t)((tail + 1u) & GC_UART_RING_MASK);
  return true;
}

void USART2_IRQHandler(void) __attribute__((interrupt("WCH-Interrupt-fast")));
void USART2_IRQHandler(void) {
  if (USART_GetITStatus(USART2, USART_IT_RXNE) != RESET) {
    const uint8_t byte = (uint8_t)USART_ReceiveData(USART2);
    const uint8_t head = g_rx_head;
    const uint8_t next = (uint8_t)((head + 1u) & GC_UART_RING_MASK);
    if (next != g_rx_tail) {
      g_rx_ring[head] = byte;
      g_rx_head = next;
    }
  }
  if (USART_GetFlagStatus(USART2, USART_FLAG_ORE) != RESET) {
    (void)USART_ReceiveData(USART2);
  }
}
