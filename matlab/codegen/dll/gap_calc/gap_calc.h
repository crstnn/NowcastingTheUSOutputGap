/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: gap_calc.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef GAP_CALC_H
#define GAP_CALC_H

/* Include Files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
extern void
gap_calc(const emxArray_real_T *GDPC1, const emxArray_real_T *FEDFUNDS,
         const emxArray_real_T *UMCSENT, const emxArray_real_T *U2RATE,
         const emxArray_real_T *CPIAUCSL, const emxArray_real_T *INDPRO,
         const emxArray_real_T *HOUST, const emxArray_real_T *SP500,
         const emxArray_real_T *BAA, const emxArray_real_T *AAA,
         const emxArray_real_T *DGS10, const emxArray_real_T *DGS1,
         emxArray_real_T *ret_val);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for gap_calc.h
 *
 * [EOF]
 */
