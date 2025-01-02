#include "creep_model.h"

#include <stddef.h>

void creep_model_configure(GcCreepModel* model, uint32_t k1_q16, uint32_t k2_q16,
                           uint32_t alpha1_q16, uint32_t alpha2_q16) {
  if (model == NULL) {
    return;
  }
  model->k1_q16 = k1_q16;
  model->k2_q16 = k2_q16;
  model->alpha1_q16 = alpha1_q16;
