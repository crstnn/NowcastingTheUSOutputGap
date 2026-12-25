/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * exp.c
 *
 * Code generation for function 'exp'
 *
 */

/* Include files */
#include "exp.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
void b_exp(emxArray_real_T *x)
{
  double *x_data;
  int k;
  int nx;
  x_data = x->data;
  nx = x->size[0];
  for (k = 0; k < nx; k++) {
    x_data[k] = exp(x_data[k]);
  }
}

/* End of code generation (exp.c) */
