#ifndef GC_DEFAULTS_H
#define GC_DEFAULTS_H

// Default calibration: milligrams per 1 ADC count (Q16 fixed-point)
#define GC_DEFAULT_MG_PER_COUNT_Q16 38826u

// Default creep model parameters (Q16 fixed-point)
#define GC_DEFAULT_CREEP_K1_Q16 4u
#define GC_DEFAULT_CREEP_K2_Q16 7u
#define GC_DEFAULT_CREEP_ALPHA1_Q16 5695u
#define GC_DEFAULT_CREEP_ALPHA2_Q16 261u

// Filter presets (Q16 smoothing coefficients)
#define GC_FILTER_ALPHA_FAST_Q16 32768u
#define GC_FILTER_ALPHA_NORMAL_Q16 8192u
#define GC_FILTER_ALPHA_SLOW_Q16 2048u

// Jump detection: temporarily speed up response when deviation from the current smoothed value exceeds this many counts
#define GC_FILTER_JUMP_COUNTS 240
#define GC_FILTER_JUMP_ALPHA_Q16 16384u

// Stability detection
#define GC_FILTER_STABLE_TOL_COUNTS 6
#define GC_FILTER_STABLE_SAMPLE_COUNT 12

// Automatic zero tracking (small drift under no load)
#define GC_ZERO_TRACK_BAND_COUNTS 60
#define GC_ZERO_TRACK_HOLD_SAMPLES 16
#define GC_ZERO_TRACK_ALPHA_SHIFT 6

// Number of samples ignored during power-on warm-up
#define GC_WARMUP_SAMPLES 3u

// Default UI and link state
#define GC_DEFAULT_FILTER_PROFILE 1u
#define GC_DEFAULT_STREAM_ENABLED 0u

// Auto power-off and power key
#define GC_AUTO_OFF_MS 300000u
#define GC_POWER_KEY_HOLD_MS 1500u

// Weight display and calibration range
#define GC_MASS_DISPLAY_LIMIT_MG 99999900

#endif
