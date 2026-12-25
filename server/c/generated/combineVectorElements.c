/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * combineVectorElements.c
 *
 * Code generation for function 'combineVectorElements'
 *
 */

/* Include files */
#include "combineVectorElements.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void b_combineVectorElements(const bool x_data[], const int x_size[2],
                             int y_data[], int y_size[2])
{
  int b_i;
  int k;
  if (x_size[1] == 0) {
    y_size[0] = 1;
    y_size[1] = 0;
  } else {
    int i;
    i = x_size[1];
    y_size[0] = 1;
    y_size[1] = x_size[1];
    for (b_i = 0; b_i < i; b_i++) {
      int i1;
      int xpageoffset;
      xpageoffset = b_i * 6;
      i1 = x_data[xpageoffset];
      for (k = 0; k < 5; k++) {
        i1 += x_data[(xpageoffset + k) + 1];
      }
      y_data[b_i] = i1;
    }
  }
}

void combineVectorElements(const emxArray_boolean_T *x, emxArray_int32_T *y)
{
  int b_j;
  int j;
  int vlen;
  int *y_data;
  const bool *x_data;
  x_data = x->data;
  vlen = x->size[1];
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    int xoffset;
    xoffset = y->size[0];
    y->size[0] = x->size[0];
    emxEnsureCapacity_int32_T(y, xoffset);
    y_data = y->data;
    xoffset = x->size[0];
    for (j = 0; j < xoffset; j++) {
      y_data[j] = 0;
    }
  } else {
    int vstride;
    int xoffset;
    vstride = x->size[0];
    xoffset = y->size[0];
    y->size[0] = x->size[0];
    emxEnsureCapacity_int32_T(y, xoffset);
    y_data = y->data;
    for (j = 0; j < vstride; j++) {
      y_data[j] = x_data[j];
    }
    for (j = 2; j <= vlen; j++) {
      xoffset = (j - 1) * vstride;
      for (b_j = 0; b_j < vstride; b_j++) {
        y_data[b_j] += x_data[xoffset + b_j];
      }
    }
  }
}

/* End of code generation (combineVectorElements.c) */
