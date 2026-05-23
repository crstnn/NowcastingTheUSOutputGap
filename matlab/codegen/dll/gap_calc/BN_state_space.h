/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: BN_state_space.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef BN_STATE_SPACE_H
#define BN_STATE_SPACE_H

/* Include Files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void BN_state_space(emxArray_real_T *y, const double y_mean_data[],
                    const int y_mean_size[2], const emxArray_real_T *A_post,
                    double target_var, emxArray_real_T *Scenario_gap);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for BN_state_space.h
 *
 * [EOF]
 */
