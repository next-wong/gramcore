#include "serial_link.h"

#include <stddef.h>
#include <string.h>

#include "build_config.h"
#include "protocol.h"
#include "uart_port.h"

static GcLinkHooks g_hooks;
static GcFrameParser g_parser;
static uint8_t g_tx_seq = 0;

