#ifndef GC_CREEP_MODEL_H
#define GC_CREEP_MODEL_H

#include <stdbool.h>
#include <stdint.h>

// Dual time-constant creep estimator (Q16 fixed point)
typedef struct {
  uint32_t k1_q16;
  uint32_t k2_q16;
  uint32_t alpha1_q16;
  uint32_t alpha2_q16;
  int32_t lag1;
  int32_t lag2;
  bool primed;
} GcCreepModel;

void creep_model_configure(GcCreepModel* model, uint32_t k1_q16, uint32_t k2_q16,
                           uint32_t alpha1_q16, uint32_t alpha2_q16);

