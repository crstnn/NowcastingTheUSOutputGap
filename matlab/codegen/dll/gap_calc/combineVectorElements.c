/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: combineVectorElements.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "combineVectorElements.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const boolean_T x_data[]
 *                const int x_size[2]
 *                int y_data[]
 *                int y_size[2]
 * Return Type  : void
 */
void b_combineVectorElements(const boolean_T x_data[], const int x_size[2],
                             int y_data[], int y_size[2])
{
  int b_i;
  int i;
  int k;
  int npages;
  int xpageoffset;
  if (x_size[1] == 0) {
    y_size[0] = 1;
    y_size[1] = 0;
  } else {
    npages = x_size[1];
    y_size[0] = 1;
    y_size[1] = (signed char)x_size[1];
    for (i = 0; i < npages; i++) {
      xpageoffset = i * 6;
      b_i = x_data[xpageoffset];
      for (k = 0; k < 5; k++) {
        b_i += x_data[(xpageoffset + k) + 1];
      }
      y_data[i] = b_i;
    }
  }
}

/*
 * Arguments    : const emxArray_boolean_T *x
 *                emxArray_int32_T *y
 * Return Type  : void
 */
void combineVectorElements(const emxArray_boolean_T *x, emxArray_int32_T *y)
{
  int j;
  int k;
  int vlen;
  int vstride;
  int xoffset;
  vlen = x->size[1];
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    j = y->size[0];
    y->size[0] = x->size[0];
    emxEnsureCapacity_int32_T(y, j);
    xoffset = x->size[0];
    for (j = 0; j < xoffset; j++) {
      y->data[j] = 0;
    }
  } else {
    vstride = x->size[0];
    j = y->size[0];
    y->size[0] = x->size[0];
    emxEnsureCapacity_int32_T(y, j);
    for (j = 0; j < vstride; j++) {
      y->data[j] = x->data[j];
    }
    for (k = 2; k <= vlen; k++) {
      xoffset = (k - 1) * vstride;
      for (j = 0; j < vstride; j++) {
        y->data[j] += x->data[xoffset + j];
      }
    }
  }
}

/*
 * File trailer for combineVectorElements.c
 *
 * [EOF]
 */
