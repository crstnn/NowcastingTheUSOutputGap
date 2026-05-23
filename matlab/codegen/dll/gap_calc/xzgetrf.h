/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: xzgetrf.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef XZGETRF_H
#define XZGETRF_H

/* Include Files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void xzgetrf(int m, int n, emxArray_real_T *A, int lda, emxArray_int32_T *ipiv,
             int *info);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for xzgetrf.h
 *
 * [EOF]
 */
