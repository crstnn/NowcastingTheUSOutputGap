/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: var.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "var.h"
#include "blockedSummation.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const emxArray_real_T *x
 * Return Type  : double
 */
double var(const emxArray_real_T *x)
{
  double t;
  double xbar;
  double y;
  int k;
  int n;
  n = x->size[0];
  if (x->size[0] == 0) {
    y = rtNaN;
  } else if (x->size[0] == 1) {
    if ((!rtIsInf(x->data[0])) && (!rtIsNaN(x->data[0]))) {
      y = 0.0;
    } else {
      y = rtNaN;
    }
  } else {
    xbar = blockedSummation(x, x->size[0]) / (double)x->size[0];
    y = 0.0;
    for (k = 0; k < n; k++) {
      t = x->data[k] - xbar;
      y += t * t;
    }
    y /= (double)x->size[0] - 1.0;
  }
  return y;
}

/*
 * File trailer for var.c
 *
 * [EOF]
 */
