/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: unconditional_forecast.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef UNCONDITIONAL_FORECAST_H
#define UNCONDITIONAL_FORECAST_H

/* Include Files */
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
                            emxArray_real_T *forecasts);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for unconditional_forecast.h
 *
 * [EOF]
 */
