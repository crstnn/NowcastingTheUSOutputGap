/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * diff.c
 *
 * Code generation for function 'diff'
 *
 */

/* Include files */
#include "diff.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void diff(const emxArray_real_T *x, emxArray_real_T *y)
{
  const double *x_data;
  double *y_data;
  int dimSize;
  int m;
  x_data = x->data;
  dimSize = x->size[0];
  if (x->size[0] <= 1) {
    y->size[0] = 0;
  } else {
    double work_data;
    int i;
    i = y->size[0];
    y->size[0] = x->size[0] - 1;
    emxEnsureCapacity_real_T(y, i);
    y_data = y->data;
    work_data = x_data[0];
    for (m = 2; m <= dimSize; m++) {
      double tmp2;
      tmp2 = work_data;
      work_data = x_data[m - 1];
      y_data[m - 2] = work_data - tmp2;
    }
  }
}

/* End of code generation (diff.c) */
