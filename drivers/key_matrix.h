#ifndef GC_KEY_MATRIX_H
#define GC_KEY_MATRIX_H

#include <stdint.h>

// 4x4 matrix key bit definitions, matching the keypad layout
typedef enum {
  GC_KEY_1 = 1u << 0,
  GC_KEY_2 = 1u << 1,
  GC_KEY_3 = 1u << 2,
  GC_KEY_SET = 1u << 3,

