/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * conditional_forecast.h
 *
 * Code generation for function 'conditional_forecast'
 *
 */

#ifndef CONDITIONAL_FORECAST_H
#define CONDITIONAL_FORECAST_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void conditional_forecast(const emxArray_real_T *phi, const double init_data[],
                          const int init_size[2], const double ehat_data[],
                          const int ehat_size[2], double forecasts_data[],
                          int forecasts_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (conditional_forecast.h) */
