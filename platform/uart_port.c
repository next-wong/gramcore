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

