#include "serial_link.h"

#include <stddef.h>
#include <string.h>

#include "build_config.h"
#include "protocol.h"
#include "uart_port.h"

static GcLinkHooks g_hooks;
static GcFrameParser g_parser;
static uint8_t g_tx_seq = 0;

static void send_frame(uint8_t type, const uint8_t* payload, uint8_t length) {
  uint8_t buffer[GC_FRAME_OVERHEAD + GC_LINK_FRAME_MAX_PAYLOAD];
  const uint32_t size =
      protocol_encode(buffer, sizeof(buffer), type, g_tx_seq++, payload, length);
  if (size > 0u) {
    uart_port_write(buffer, size);
  }
}

static void send_response(uint8_t command, uint8_t status, const uint8_t* data,
                          uint8_t data_length) {
  uint8_t payload[GC_LINK_FRAME_MAX_PAYLOAD];
  if ((uint32_t)data_length + 2u > sizeof(payload)) {
    data_length = (uint8_t)(sizeof(payload) - 2u);
  }
  payload[0] = command;
  payload[1] = status;
  if (data_length > 0u && data != NULL) {
    memcpy(&payload[2], data, data_length);
  }
  send_frame(GC_MSG_RESPONSE, payload, (uint8_t)(data_length + 2u));
}

static void handle_command(const GcFrame* frame) {
  switch (frame->type) {
    case GC_MSG_CMD_TARE:
      if (g_hooks.cmd_tare != NULL) {
        g_hooks.cmd_tare();
      }
      send_response(frame->type, GC_STATUS_OK, NULL, 0);
      break;

    case GC_MSG_CMD_STREAM: {
      if (frame->length < 1u) {
        send_response(frame->type, GC_STATUS_BAD_ARG, NULL, 0);
        break;
      }
      const uint8_t enable = frame->payload[0] != 0u ? 1u : 0u;
      if (g_hooks.cmd_stream != NULL) {
        g_hooks.cmd_stream(enable);
      }
      send_response(frame->type, GC_STATUS_OK, NULL, 0);
      break;
    }

    case GC_MSG_CMD_PROFILE: {
      if (frame->length < 1u || frame->payload[0] >= 3u) {
        send_response(frame->type, GC_STATUS_BAD_ARG, NULL, 0);
        break;
      }
      if (g_hooks.cmd_profile != NULL) {
        g_hooks.cmd_profile(frame->payload[0]);
      }
      send_response(frame->type, GC_STATUS_OK, NULL, 0);
      break;
    }

    case GC_MSG_CMD_GET_SETTINGS: {
      uint8_t data[24];
      uint8_t length = 0;
      uint8_t status = GC_STATUS_OK;
      if (g_hooks.cmd_get_settings != NULL) {
        status = g_hooks.cmd_get_settings(data, &length);
      } else {
        status = GC_STATUS_BAD_ARG;
      }
      send_response(frame->type, status, data, length);
      break;
    }

    case GC_MSG_CMD_SET_SCALE: {
      if (frame->length < 4u) {
        send_response(frame->type, GC_STATUS_BAD_ARG, NULL, 0);
        break;
      }
      const uint32_t mg_per_count_q16 = protocol_get_u32(frame->payload);
      uint8_t status = GC_STATUS_BAD_ARG;
      if (g_hooks.cmd_set_scale != NULL) {
        status = g_hooks.cmd_set_scale(mg_per_count_q16);
      }
      send_response(frame->type, status, NULL, 0);
      break;
    }

    default:
      send_response(frame->type, GC_STATUS_BAD_ARG, NULL, 0);
      break;
  }
}

void link_init(const GcLinkHooks* hooks) {
  memset(&g_hooks, 0, sizeof(g_hooks));
  if (hooks != NULL) {
    g_hooks = *hooks;
  }
  protocol_parser_init(&g_parser);
  g_tx_seq = 0;
}

void link_poll(void) {
  uint8_t byte = 0;
  GcFrame frame;
  while (uart_port_read(&byte)) {
    if (protocol_parse_byte(&g_parser, byte, &frame)) {
      handle_command(&frame);
    }
  }
}

void link_send_telemetry(const GcMeasurement* measurement,
                         const ScaleSettings* settings, bool hold) {
  if (measurement == NULL || settings == NULL) {
    return;
  }

  uint8_t flags = 0;
  if (measurement->stable) {
    flags |= 0x01u;
  }
  if (measurement->auto_zero) {
    flags |= 0x02u;
  }
  if (measurement->user_tare) {
    flags |= 0x04u;
  }
  if (hold) {
    flags |= 0x08u;
  }
  if (measurement->sensor_bad) {
    flags |= 0x10u;
  }
  if (measurement->primed) {
    flags |= 0x20u;
  }

  uint8_t payload[GC_LINK_FRAME_MAX_PAYLOAD];
  payload[0] = flags;
  payload[1] = settings->filter_profile;
  protocol_put_i32(&payload[2], measurement->mass_mg);
  protocol_put_i32(&payload[6], measurement->raw);
  protocol_put_i32(&payload[10], measurement->filtered_raw);
  protocol_put_i32(&payload[14], measurement->creep_delta);
  protocol_put_i32(&payload[18], measurement->gross_raw);
  protocol_put_i32(&payload[22], measurement->zero_offset);
  protocol_put_u16(&payload[26], (uint16_t)measurement->sample_rate_hz);
  protocol_put_u32(&payload[28], measurement->sample_count);

  send_frame(GC_MSG_TELEMETRY, payload, (uint8_t)sizeof(payload));
}
