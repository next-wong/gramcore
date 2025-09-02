#ifndef GC_BUILD_CONFIG_H
#define GC_BUILD_CONFIG_H

// Compile-time feature switches
#define GC_FEATURE_WAVE_PAGE 1
#define GC_FEATURE_TELEMETRY 1

// Internal Flash parameter area (at the end of the 64KB Flash, avoiding the program area)
#define GC_SETTINGS_FLASH_ADDR 0x0800FC00u
#define GC_SETTINGS_FLASH_MAX_BYTES 256u

// Sampling and display cadence
#define GC_SAMPLE_RATE_HZ 10
#define GC_KEY_SCAN_INTERVAL_MS 10u
#define GC_UI_REFRESH_INTERVAL_MS 120u
#define GC_TELEMETRY_INTERVAL_MS 100u
#define GC_HEALTH_CHECK_INTERVAL_MS 200u
#define GC_LED_BLINK_INTERVAL_MS 500u

// Sensor fault detection
#define GC_SENSOR_STALE_MS 1500u

// Serial link parameters
#define GC_LINK_BAUDRATE 115200u
#define GC_LINK_RX_RING_SIZE 128u
#define GC_LINK_FRAME_MAX_PAYLOAD 32u

// Waveform history depth (matches the display page)
#define GC_HISTORY_DEPTH 128u

#endif
