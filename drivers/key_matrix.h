#ifndef GC_KEY_MATRIX_H
#define GC_KEY_MATRIX_H

#include <stdint.h>

// 4x4 matrix key bit definitions, matching the keypad layout
typedef enum {
  GC_KEY_1 = 1u << 0,
  GC_KEY_2 = 1u << 1,
  GC_KEY_3 = 1u << 2,
  GC_KEY_SET = 1u << 3,

  GC_KEY_4 = 1u << 4,
  GC_KEY_5 = 1u << 5,
  GC_KEY_6 = 1u << 6,
  GC_KEY_MODE = 1u << 7,

  GC_KEY_7 = 1u << 8,
  GC_KEY_8 = 1u << 9,
  GC_KEY_9 = 1u << 10,
  GC_KEY_OK = 1u << 11,

  GC_KEY_SIGN = 1u << 12,
  GC_KEY_0 = 1u << 13,
  GC_KEY_DOT = 1u << 14,
  GC_KEY_CLEAR = 1u << 15
} GcKey;

void key_matrix_init(void);

// Call about every 10ms; returns keys newly pressed since the previous call
uint16_t key_matrix_poll(void);

// Keys currently held stable
uint16_t key_matrix_held(void);

#endif
