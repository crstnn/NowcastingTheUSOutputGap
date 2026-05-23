/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: nullAssignment.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "nullAssignment.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : emxArray_real_T *x
 * Return Type  : void
 */
void b_nullAssignment(emxArray_real_T *x)
{
  int i;
  int nrows;
  int nrowx;
  nrowx = x->size[0];
  nrows = x->size[0] - 1;
  for (i = 0; i < nrows; i++) {
    x->data[i] = x->data[i + 1];
  }
  i = x->size[0];
  if (1 > nrows) {
    x->size[0] = 0;
  } else {
    x->size[0] = nrowx - 1;
  }
  emxEnsureCapacity_real_T(x, i);
}

/*
 * Arguments    : emxArray_real_T *x
 * Return Type  : void
 */
void nullAssignment(emxArray_real_T *x)
{
  emxArray_boolean_T *b;
  int b_i;
  int i;
  int j;
  int k;
  int ncolx;
  int nrows;
  int nrowx;
  emxInit_boolean_T(&b, 2);
  nrowx = x->size[0];
  ncolx = x->size[1];
  i = b->size[0] * b->size[1];
  b->size[0] = 1;
  b->size[1] = x->size[0];
  emxEnsureCapacity_boolean_T(b, i);
  b_i = x->size[0];
  for (i = 0; i < b_i; i++) {
    b->data[i] = false;
  }
  b->data[0] = true;
  b->data[1] = true;
  b->data[2] = true;
  nrows = 0;
  i = b->size[1];
  for (k = 0; k < i; k++) {
    nrows += b->data[k];
  }
  nrows = x->size[0] - nrows;
  b_i = 0;
  for (k = 0; k < nrowx; k++) {
    if ((k + 1 > b->size[1]) || (!b->data[k])) {
      for (j = 0; j < ncolx; j++) {
        x->data[b_i + x->size[0] * j] = x->data[k + x->size[0] * j];
      }
      b_i++;
    }
  }
  emxFree_boolean_T(&b);
  if (1 > nrows) {
    b_i = 0;
  } else {
    b_i = nrows;
  }
  nrows = x->size[1] - 1;
  for (i = 0; i <= nrows; i++) {
    for (j = 0; j < b_i; j++) {
      x->data[j + b_i * i] = x->data[j + x->size[0] * i];
    }
  }
  i = x->size[0] * x->size[1];
  x->size[0] = b_i;
  x->size[1] = nrows + 1;
  emxEnsureCapacity_real_T(x, i);
}

/*
 * File trailer for nullAssignment.c
 *
 * [EOF]
 */
