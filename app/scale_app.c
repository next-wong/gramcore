#include "scale_app.h"

#include <stdbool.h>
#include <stdint.h>

#include "board.h"
#include "build_config.h"
#include "defaults.h"
#include "key_matrix.h"
#include "loadcell.h"
#include "oled_panel.h"
#include "power_manager.h"
#include "protocol.h"
#include "serial_link.h"
#include "settings.h"
#include "timebase.h"
#include "uart_port.h"
#include "ui.h"
#include "weight_engine.h"

static ScaleSettings g_settings;
static GcWeightEngine g_engine;
static GcUiState g_ui;

