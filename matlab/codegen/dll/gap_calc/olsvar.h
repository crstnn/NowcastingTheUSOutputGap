/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: olsvar.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef OLSVAR_H
#define OLSVAR_H

/* Include Files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_olsvar(const emxArray_real_T *y, emxArray_real_T *A, double *SIGMA,
              emxArray_real_T *U, emxArray_real_T *invXX, emxArray_real_T *X);

void olsvar(const emxArray_real_T *y, emxArray_real_T *A, double *SIGMA,
            emxArray_real_T *U, emxArray_real_T *invXX, emxArray_real_T *X);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for olsvar.h
 *
 * [EOF]
 */
