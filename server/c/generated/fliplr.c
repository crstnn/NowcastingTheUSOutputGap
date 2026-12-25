/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * fliplr.c
 *
 * Code generation for function 'fliplr'
 *
 */

/* Include files */
#include "fliplr.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void fliplr(emxArray_real_T *x)
{
  double *x_data;
  int b_i;
  int b_j1;
  int i;
  int m;
  x_data = x->data;
  m = x->size[0];
  i = x->size[1] >> 1;
  for (b_j1 = 0; b_j1 < i; b_j1++) {
    int j2;
    j2 = (x->size[1] - b_j1) - 1;
    for (b_i = 0; b_i < m; b_i++) {
      double xtmp;
      xtmp = x_data[b_i + x->size[0] * b_j1];
      x_data[b_i + x->size[0] * b_j1] = x_data[b_i + x->size[0] * j2];
      x_data[b_i + x->size[0] * j2] = xtmp;
    }
  }
}

/* End of code generation (fliplr.c) */
