/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: _coder_gap_calc_api.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef _CODER_GAP_CALC_API_H
#define _CODER_GAP_CALC_API_H

/* Include Files */
#include "emlrt.h"
#include "tmwtypes.h"
#include <string.h>

/* Type Definitions */
#ifndef struct_emxArray_real_T
#define struct_emxArray_real_T
struct emxArray_real_T {
  real_T *data;
  int32_T *size;
  int32_T allocatedSize;
  int32_T numDimensions;
  boolean_T canFreeData;
};
#endif /* struct_emxArray_real_T */
#ifndef typedef_emxArray_real_T
#define typedef_emxArray_real_T
typedef struct emxArray_real_T emxArray_real_T;
#endif /* typedef_emxArray_real_T */

/* Variable Declarations */
extern emlrtCTX emlrtRootTLSGlobal;
extern emlrtContext emlrtContextGlobal;

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void gap_calc(emxArray_real_T *GDPC1, emxArray_real_T *FEDFUNDS,
              emxArray_real_T *UMCSENT, emxArray_real_T *U2RATE,
              emxArray_real_T *CPIAUCSL, emxArray_real_T *INDPRO,
              emxArray_real_T *HOUST, emxArray_real_T *SP500,
              emxArray_real_T *BAA, emxArray_real_T *AAA,
              emxArray_real_T *DGS10, emxArray_real_T *DGS1,
              emxArray_real_T *ret_val);

void gap_calc_api(const mxArray *const prhs[12], const mxArray **plhs);

void gap_calc_atexit(void);

void gap_calc_initialize(void);

void gap_calc_terminate(void);

void gap_calc_xil_shutdown(void);

void gap_calc_xil_terminate(void);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for _coder_gap_calc_api.h
 *
 * [EOF]
 */
