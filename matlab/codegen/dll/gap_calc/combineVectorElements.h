/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: combineVectorElements.h
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

#ifndef COMBINEVECTORELEMENTS_H
#define COMBINEVECTORELEMENTS_H

/* Include Files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void b_combineVectorElements(const boolean_T x_data[], const int x_size[2],
                             int y_data[], int y_size[2]);

void combineVectorElements(const emxArray_boolean_T *x, emxArray_int32_T *y);

#ifdef __cplusplus
}
#endif

#endif
/*
 * File trailer for combineVectorElements.h
 *
 * [EOF]
 */
