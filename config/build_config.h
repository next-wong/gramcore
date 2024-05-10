#ifndef GC_BUILD_CONFIG_H
#define GC_BUILD_CONFIG_H

// Compile-time feature switches
#define GC_FEATURE_WAVE_PAGE 1
#define GC_FEATURE_TELEMETRY 1

// Internal Flash parameter area (at the end of the 64KB Flash, avoiding the program area)
#define GC_SETTINGS_FLASH_ADDR 0x0800FC00u
#define GC_SETTINGS_FLASH_MAX_BYTES 256u

