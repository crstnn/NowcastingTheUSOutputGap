/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * getdata2.h
 *
 * Code generation for function 'getdata2'
 *
 */

#ifndef GETDATA2_H
#define GETDATA2_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
double getdata2(const emxArray_real_T *GDPC1, emxArray_real_T *FEDFUNDS,
                emxArray_real_T *UMCSENT, emxArray_real_T *U2RATE,
                emxArray_real_T *CPIAUCSL, emxArray_real_T *INDPRO,
                emxArray_real_T *HOUST, emxArray_real_T *SP500,
                emxArray_real_T *BAA, emxArray_real_T *AAA,
                emxArray_real_T *DGS10, emxArray_real_T *DGS1,
                emxArray_real_T *y_mf, emxArray_real_T *rawdata);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (getdata2.h) */
