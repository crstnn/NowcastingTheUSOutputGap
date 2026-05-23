/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: pinv.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "pinv.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include "svd.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : const emxArray_real_T *A
 *                emxArray_real_T *X
 * Return Type  : void
 */
void eml_pinv(const emxArray_real_T *A, emxArray_real_T *X)
{
  emxArray_real_T *U;
  emxArray_real_T *V;
  emxArray_real_T *s;
  double absx;
  int ar;
  int br;
  int cr;
  int i;
  int i1;
  int i2;
  int ib;
  int ic;
  int m;
  int n;
  int nx;
  int r;
  boolean_T p;
  m = A->size[0];
  n = A->size[1];
  i = X->size[0] * X->size[1];
  X->size[0] = A->size[1];
  X->size[1] = A->size[0];
  emxEnsureCapacity_real_T(X, i);
  nx = A->size[0] * A->size[1];
  for (i = 0; i < nx; i++) {
    X->data[i] = 0.0;
  }
  emxInit_real_T(&V, 2);
  emxInit_real_T(&U, 2);
  emxInit_real_T(&s, 1);
  if ((A->size[0] != 0) && (A->size[1] != 0)) {
    nx = A->size[0] * A->size[1];
    p = true;
    for (ar = 0; ar < nx; ar++) {
      if ((!p) || (rtIsInf(A->data[ar]) || rtIsNaN(A->data[ar]))) {
        p = false;
      }
    }
    if (!p) {
      i = X->size[0] * X->size[1];
      X->size[0] = A->size[1];
      X->size[1] = A->size[0];
      emxEnsureCapacity_real_T(X, i);
      nx = A->size[0] * A->size[1];
      for (i = 0; i < nx; i++) {
        X->data[i] = rtNaN;
      }
    } else {
      svd(A, U, s, V);
      absx = fabs(s->data[0]);
      if ((!rtIsInf(absx)) && (!rtIsNaN(absx))) {
        if (absx <= 2.2250738585072014E-308) {
          absx = 4.94065645841247E-324;
        } else {
          frexp(absx, &br);
          absx = ldexp(1.0, br - 53);
        }
      } else {
        absx = rtNaN;
      }
      absx *= (double)A->size[0];
      r = -1;
      ar = 0;
      while ((ar <= n - 1) && (s->data[ar] > absx)) {
        r++;
        ar++;
      }
      if (r + 1 > 0) {
        nx = 1;
        for (br = 0; br <= r; br++) {
          absx = 1.0 / s->data[br];
          i = nx + n;
          i1 = i - 1;
          for (ar = nx; ar <= i1; ar++) {
            V->data[ar - 1] *= absx;
          }
          nx = i;
        }
        nx = A->size[1] * (A->size[0] - 1);
        for (cr = 0; n < 0 ? cr >= nx : cr <= nx; cr += n) {
          i = cr + 1;
          i1 = cr + n;
          for (ic = i; ic <= i1; ic++) {
            X->data[ic - 1] = 0.0;
          }
        }
        br = 0;
        for (cr = 0; n < 0 ? cr >= nx : cr <= nx; cr += n) {
          ar = -1;
          br++;
          i = br + m * r;
          for (ib = br; m < 0 ? ib >= i : ib <= i; ib += m) {
            i1 = cr + 1;
            i2 = cr + n;
            for (ic = i1; ic <= i2; ic++) {
              X->data[ic - 1] += U->data[ib - 1] * V->data[(ar + ic) - cr];
            }
            ar += n;
          }
        }
      }
    }
  }
  emxFree_real_T(&s);
  emxFree_real_T(&U);
  emxFree_real_T(&V);
}

/*
 * File trailer for pinv.c
 *
 * [EOF]
 */
