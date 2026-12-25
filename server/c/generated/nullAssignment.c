/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * nullAssignment.c
 *
 * Code generation for function 'nullAssignment'
 *
 */

/* Include files */
#include "nullAssignment.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void b_nullAssignment(emxArray_real_T *x)
{
  double *x_data;
  int i;
  int nrows;
  x_data = x->data;
  nrows = x->size[0];
  for (i = 0; i <= nrows - 2; i++) {
    x_data[i] = x_data[i + 1];
  }
  nrows = x->size[0];
  if (x->size[0] - 1 < 1) {
    x->size[0] = 0;
  } else {
    x->size[0]--;
  }
  emxEnsureCapacity_real_T(x, nrows);
}

void nullAssignment(emxArray_real_T *x)
{
  emxArray_boolean_T *b;
  double *x_data;
  int i;
  int j;
  int k;
  int ncolx;
  int nrows;
  int nrowx;
  bool *b_data;
  x_data = x->data;
  nrowx = x->size[0];
  ncolx = x->size[1];
  emxInit_boolean_T(&b, 2);
  i = b->size[0] * b->size[1];
  b->size[0] = 1;
  b->size[1] = nrowx;
  emxEnsureCapacity_boolean_T(b, i);
  b_data = b->data;
  for (k = 0; k < nrowx; k++) {
    b_data[k] = false;
  }
  b_data[0] = true;
  b_data[1] = true;
  b_data[2] = true;
  i = 0;
  for (k = 0; k < nrowx; k++) {
    i += b_data[k];
  }
  nrows = x->size[0] - i;
  i = 0;
  for (k = 0; k < nrowx; k++) {
    if ((k + 1 > b->size[1]) || !b_data[k]) {
      for (j = 0; j < ncolx; j++) {
        x_data[i + x->size[0] * j] = x_data[k + x->size[0] * j];
      }
      i++;
    }
  }
  emxFree_boolean_T(&b);
  if (nrows < 1) {
    nrows = 0;
  }
  for (k = 0; k < ncolx; k++) {
    for (j = 0; j < nrows; j++) {
      x_data[j + nrows * k] = x_data[j + x->size[0] * k];
    }
  }
  i = x->size[0] * x->size[1];
  x->size[0] = nrows;
  emxEnsureCapacity_real_T(x, i);
}

/* End of code generation (nullAssignment.c) */
