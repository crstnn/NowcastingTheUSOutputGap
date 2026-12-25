/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * scenario_nowcast.h
 *
 * Code generation for function 'scenario_nowcast'
 *
 */

#ifndef SCENARIO_NOWCAST_H
#define SCENARIO_NOWCAST_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void scenario_nowcast(const emxArray_real_T *y_mf,
                      double Hardcoded_forecast_data[],
                      int Hardcoded_forecast_size[2],
                      const double BVAR_obj_mean_vector_data[],
                      const int BVAR_obj_mean_vector_size[2],
                      const emxArray_real_T *BVAR_obj_A_post,
                      const emxArray_real_T *BVAR_obj_SIGMA,
                      emxArray_real_T *Scenario_gap, double cf_data[],
                      int cf_size[2]);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (scenario_nowcast.h) */
