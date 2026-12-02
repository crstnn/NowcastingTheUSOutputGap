/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * pinv.c
 *
 * Code generation for function 'pinv'
 *
 */

/* Include files */
#include "pinv.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include "xzsvdc.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Declarations */
static void eml_pinv(const emxArray_real_T *A, emxArray_real_T *X);

/* Function Definitions */
static void eml_pinv(const emxArray_real_T *A, emxArray_real_T *X)
{
  emxArray_real_T *U;
  emxArray_real_T *b_A;
  emxArray_real_T *x;
  double s_data[186];
  const double *A_data;
  double *U_data;
  double *X_data;
  double *b_A_data;
  int ar;
  int b_k;
  int exponent;
  int i;
  int ic;
  int k;
  int m;
  int n;
  int vcol;
  A_data = A->data;
  m = A->size[0];
  n = A->size[1];
  vcol = X->size[0] * X->size[1];
  X->size[0] = A->size[1];
  X->size[1] = A->size[0];
  emxEnsureCapacity_real_T(X, vcol);
  X_data = X->data;
  ar = A->size[0] * A->size[1];
  for (k = 0; k < ar; k++) {
    X_data[k] = 0.0;
  }
  emxInit_real_T(&U, 2);
  emxInit_real_T(&x, 2);
  emxInit_real_T(&b_A, 2);
  if ((A->size[0] != 0) && (A->size[1] != 0)) {
    bool p;
    p = true;
    for (k = 0; k < ar; k++) {
      if (!p || (rtIsInf(A_data[k]) || rtIsNaN(A_data[k]))) {
        p = false;
      }
    }
    if (!p) {
      vcol = X->size[0] * X->size[1];
      X->size[0] = A->size[1];
      X->size[1] = A->size[0];
      emxEnsureCapacity_real_T(X, vcol);
      X_data = X->data;
      for (k = 0; k < ar; k++) {
        X_data[k] = rtNaN;
      }
    } else {
      double tol;
      int r;
      vcol = b_A->size[0] * b_A->size[1];
      b_A->size[0] = A->size[0];
      b_A->size[1] = A->size[1];
      emxEnsureCapacity_real_T(b_A, vcol);
      b_A_data = b_A->data;
      vcol = A->size[0] * A->size[1] - 1;
      for (k = 0; k <= vcol; k++) {
        b_A_data[k] = A_data[k];
      }
      ar = xzsvdc(b_A, U, s_data, x);
      b_A_data = x->data;
      U_data = U->data;
      if (ar == 0) {
        tol = 0.0;
      } else {
        bool exitg1;
        tol = fabs(s_data[0]);
        if (rtIsInf(tol) || rtIsNaN(tol)) {
          tol = rtNaN;
        } else if (tol < 4.450147717014403E-308) {
          tol = 5.0E-324;
        } else {
          frexp(tol, &exponent);
          tol = ldexp(1.0, exponent - 53);
        }
        tol *= (double)m;
        vcol = 0;
        exitg1 = false;
        while (!exitg1 && (vcol <= ar - 1)) {
          if (rtIsInf(s_data[vcol]) || rtIsNaN(s_data[vcol])) {
            tol = 1.7976931348623157E+308;
            exitg1 = true;
          } else {
            vcol++;
          }
        }
      }
      r = -1;
      vcol = 0;
      while ((vcol <= n - 1) && (s_data[vcol] > tol)) {
        r++;
        vcol++;
      }
      if (r + 1 > 0) {
        int lastColC;
        vcol = 1;
        for (k = 0; k <= r; k++) {
          tol = 1.0 / s_data[k];
          ar = vcol + n;
          for (b_k = vcol; b_k < ar; b_k++) {
            b_A_data[b_k - 1] *= tol;
          }
          vcol = ar;
        }
        lastColC = A->size[1] * (A->size[0] - 1);
        for (k = 0; n < 0 ? k >= lastColC : k <= lastColC; k += n) {
          ar = k + n;
          for (b_k = k + 1; b_k <= ar; b_k++) {
            X_data[b_k - 1] = 0.0;
          }
        }
        vcol = 0;
        for (k = 0; n < 0 ? k >= lastColC : k <= lastColC; k += n) {
          ar = -1;
          vcol++;
          exponent = vcol + m * r;
          if (m > 0) {
            p = (vcol <= exponent);
          } else {
            p = (vcol >= exponent);
          }
          if ((m != 0) && p) {
            i = k + n;
          }
          for (b_k = vcol; m < 0 ? b_k >= exponent : b_k <= exponent;
               b_k += m) {
            for (ic = k + 1; ic <= i; ic++) {
              X_data[ic - 1] += U_data[b_k - 1] * b_A_data[(ar + ic) - k];
            }
            ar += n;
          }
        }
      }
    }
  }
  emxFree_real_T(&b_A);
  emxFree_real_T(&x);
  emxFree_real_T(&U);
}

void pinv(const emxArray_real_T *A, emxArray_real_T *X)
{
  emxArray_real_T *b_A;
  emxArray_real_T *r;
  const double *A_data;
  double *X_data;
  double *b_A_data;
  int i1;
  int i2;
  A_data = A->data;
  if (A->size[0] < A->size[1]) {
    int b_loop_ub;
    int i;
    int loop_ub;
    emxInit_real_T(&b_A, 2);
    loop_ub = A->size[1];
    i = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[1];
    b_loop_ub = A->size[0];
    b_A->size[1] = A->size[0];
    emxEnsureCapacity_real_T(b_A, i);
    b_A_data = b_A->data;
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        b_A_data[i2 + b_A->size[0] * i1] = A_data[i1 + A->size[0] * i2];
      }
    }
    emxInit_real_T(&r, 2);
    eml_pinv(b_A, r);
    b_A_data = r->data;
    emxFree_real_T(&b_A);
    loop_ub = r->size[1];
    i = X->size[0] * X->size[1];
    X->size[0] = r->size[1];
    b_loop_ub = r->size[0];
    X->size[1] = r->size[0];
    emxEnsureCapacity_real_T(X, i);
    X_data = X->data;
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      for (i2 = 0; i2 < loop_ub; i2++) {
        X_data[i2 + X->size[0] * i1] = b_A_data[i1 + r->size[0] * i2];
      }
    }
    emxFree_real_T(&r);
  } else {
    eml_pinv(A, X);
  }
}

/* End of code generation (pinv.c) */
