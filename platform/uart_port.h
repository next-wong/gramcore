#ifndef GC_UART_PORT_H
#define GC_UART_PORT_H

#include <stdbool.h>
#include <stdint.h>

// USART2: PA2 transmit, PA3 receive
void uart_port_init(uint32_t baudrate);
void uart_port_write(const uint8_t* data, uint32_t length);
bool uart_port_read(uint8_t* out_byte);

#endif
