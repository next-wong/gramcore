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
  model->alpha2_q16 = alpha2_q16;
}

void creep_model_feed(GcCreepModel* model, int32_t raw) {
  if (model == NULL) {
    return;
  }
  if (!model->primed) {
    model->lag1 = raw;
    model->lag2 = raw;
    model->primed = true;
    return;
  }

  const int32_t diff1 = raw - model->lag1;
  const int32_t diff2 = raw - model->lag2;
  model->lag1 += (int32_t)(((int64_t)diff1 * model->alpha1_q16) >> 16);
  model->lag2 += (int32_t)(((int64_t)diff2 * model->alpha2_q16) >> 16);
}

int32_t creep_model_correction(const GcCreepModel* model, int32_t raw) {
  if (model == NULL || !model->primed) {
    return 0;
  }

  const int64_t term1 =
      ((int64_t)(raw - model->lag1) * (int64_t)model->k1_q16) >> 16;
  const int64_t term2 =
      ((int64_t)(raw - model->lag2) * (int64_t)model->k2_q16) >> 16;
  return (int32_t)(term1 + term2);
}
