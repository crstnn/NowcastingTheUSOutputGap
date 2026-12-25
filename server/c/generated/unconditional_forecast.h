/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * unconditional_forecast.h
 *
 * Code generation for function 'unconditional_forecast'
 *
 */

#ifndef UNCONDITIONAL_FORECAST_H
#define UNCONDITIONAL_FORECAST_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void unconditional_forecast(const emxArray_real_T *phi,
                            const double init_data[], const int init_size[2],
                            double forecasts_data[], int forecasts_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (unconditional_forecast.h) */
