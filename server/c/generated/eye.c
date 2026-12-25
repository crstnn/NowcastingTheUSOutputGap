/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * eye.c
 *
 * Code generation for function 'eye'
 *
 */

/* Include files */
#include "eye.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void eye(double varargin_1, emxArray_real_T *b_I)
{
  double t;
  double *I_data;
  int k;
  int loop_ub;
  int m;
  if (varargin_1 < 0.0) {
    t = 0.0;
  } else {
    t = varargin_1;
  }
  m = (int)t;
  loop_ub = b_I->size[0] * b_I->size[1];
  b_I->size[0] = (int)t;
  b_I->size[1] = (int)t;
  emxEnsureCapacity_real_T(b_I, loop_ub);
  I_data = b_I->data;
  loop_ub = (int)t * (int)t;
  for (k = 0; k < loop_ub; k++) {
    I_data[k] = 0.0;
  }
  if ((int)t > 0) {
    for (k = 0; k < m; k++) {
      I_data[k + b_I->size[0] * k] = 1.0;
    }
  }
}

/* End of code generation (eye.c) */
