/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: olsvar.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "olsvar.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "inv.h"
#include "mldivide.h"
#include "mtimes.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * This estimates an OLS reduced form VAR without a constant
 *
 * INPUTS
 * y  Data(TxN)
 * p  lags
 *
 * Arguments    : const emxArray_real_T *y
 *                emxArray_real_T *A
 *                double *SIGMA
 *                emxArray_real_T *U
 *                emxArray_real_T *invXX
 *                emxArray_real_T *X
 * Return Type  : void
 */
void b_olsvar(const emxArray_real_T *y, emxArray_real_T *A, double *SIGMA,
              emxArray_real_T *U, emxArray_real_T *invXX, emxArray_real_T *X)
{
  emxArray_real_T *b_y;
  emxArray_real_T *r;
  double b_U;
  int aoffset;
  int b_i;
  int i;
  int i1;
  int i2;
  int k;
  int loop_ub;
  int result;
  signed char sizes_idx_1;
  boolean_T empty_non_axis_sizes;
  /* Benjamin Wong */
  /* RBNZ */
  /* Nov 2014 */
  /*  edited in Feb 2020 to remove constant */
  /* OUTPUTS */
  /* A      VAR Coefficients */
  /* SIGMA  Reduced form variance covariance matrix */
  /* U      Time Series of Residuals */
  /* length of Time Series */
  if (5 > y->size[0]) {
    i = 0;
    i1 = 0;
  } else {
    i = 4;
    i1 = y->size[0];
  }
  /* Cut Away first p lags */
  X->size[0] = 0;
  X->size[1] = 0;
  emxInit_real_T(&b_y, 1);
  for (b_i = 0; b_i < 4; b_i++) {
    i2 = (y->size[0] - b_i) - 1;
    if (4 - b_i > i2) {
      k = 0;
      i2 = 0;
    } else {
      k = 3 - b_i;
    }
    if ((X->size[0] != 0) && (X->size[1] != 0)) {
      result = X->size[0];
    } else {
      result = i2 - k;
      if (result == 0) {
        result = X->size[0];
        if (0 > X->size[0]) {
          result = 0;
        }
      }
    }
    empty_non_axis_sizes = (result == 0);
    if (empty_non_axis_sizes || ((X->size[0] != 0) && (X->size[1] != 0))) {
      loop_ub = X->size[1];
    } else {
      loop_ub = 0;
    }
    if (empty_non_axis_sizes || (i2 - k != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    aoffset = b_y->size[0];
    b_y->size[0] = i2 - k;
    emxEnsureCapacity_real_T(b_y, aoffset);
    aoffset = i2 - k;
    for (i2 = 0; i2 < aoffset; i2++) {
      b_y->data[i2] = y->data[k + i2];
    }
    for (i2 = 0; i2 < loop_ub; i2++) {
      for (k = 0; k < result; k++) {
        X->data[k + X->size[0] * i2] = X->data[k + result * i2];
      }
    }
    i2 = X->size[0] * X->size[1];
    X->size[0] = result;
    X->size[1] = loop_ub + sizes_idx_1;
    emxEnsureCapacity_real_T(X, i2);
    aoffset = sizes_idx_1;
    for (i2 = 0; i2 < aoffset; i2++) {
      for (k = 0; k < result; k++) {
        X->data[k + X->size[0] * loop_ub] = b_y->data[k];
      }
    }
  }
  emxFree_real_T(&b_y);
  /* Get OLS coefficients */
  result = X->size[1] - 1;
  loop_ub = X->size[0];
  i2 = A->size[0];
  A->size[0] = X->size[1];
  emxEnsureCapacity_real_T(A, i2);
  for (b_i = 0; b_i <= result; b_i++) {
    A->data[b_i] = 0.0;
  }
  for (k = 0; k < loop_ub; k++) {
    for (b_i = 0; b_i <= result; b_i++) {
      A->data[b_i] += X->data[b_i * X->size[0] + k] * y->data[i + k];
    }
  }
  emxInit_real_T(&r, 2);
  mtimes(X, X, r);
  b_mldivide(r, A);
  /* Get OLS residuals */
  result = X->size[0] - 1;
  loop_ub = X->size[1];
  i2 = U->size[0];
  U->size[0] = X->size[0];
  emxEnsureCapacity_real_T(U, i2);
  for (b_i = 0; b_i <= result; b_i++) {
    U->data[b_i] = 0.0;
  }
  for (k = 0; k < loop_ub; k++) {
    aoffset = k * X->size[0];
    for (b_i = 0; b_i <= result; b_i++) {
      U->data[b_i] += X->data[aoffset + b_i] * A->data[k];
    }
  }
  loop_ub = i1 - i;
  i1 = U->size[0];
  U->size[0] = loop_ub;
  emxEnsureCapacity_real_T(U, i1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    U->data[i1] = y->data[i + i1] - U->data[i1];
  }
  /* Get OLS variance covariance matrix */
  /* dof is Total Sample-lags-Number of Regressors */
  b_U = 0.0;
  loop_ub = U->size[0];
  for (i = 0; i < loop_ub; i++) {
    b_U += U->data[i] * U->data[i];
  }
  *SIGMA = b_U / (((double)y->size[0] - 4.0) - (double)A->size[0]);
  mtimes(X, X, r);
  inv(r, invXX);
  emxFree_real_T(&r);
}

/*
 * This estimates an OLS reduced form VAR without a constant
 *
 * INPUTS
 * y  Data(TxN)
 * p  lags
 *
 * Arguments    : const emxArray_real_T *y
 *                emxArray_real_T *A
 *                double *SIGMA
 *                emxArray_real_T *U
 *                emxArray_real_T *invXX
 *                emxArray_real_T *X
 * Return Type  : void
 */
void olsvar(const emxArray_real_T *y, emxArray_real_T *A, double *SIGMA,
            emxArray_real_T *U, emxArray_real_T *invXX, emxArray_real_T *X)
{
  emxArray_real_T *b_y;
  emxArray_real_T *r;
  double b_U;
  int aoffset;
  int b_i;
  int i;
  int i1;
  int i2;
  int k;
  int loop_ub;
  int result;
  signed char sizes_idx_1;
  boolean_T empty_non_axis_sizes;
  /* Benjamin Wong */
  /* RBNZ */
  /* Nov 2014 */
  /*  edited in Feb 2020 to remove constant */
  /* OUTPUTS */
  /* A      VAR Coefficients */
  /* SIGMA  Reduced form variance covariance matrix */
  /* U      Time Series of Residuals */
  /* length of Time Series */
  if (13 > y->size[0]) {
    i = 0;
    i1 = 0;
  } else {
    i = 12;
    i1 = y->size[0];
  }
  /* Cut Away first p lags */
  X->size[0] = 0;
  X->size[1] = 0;
  emxInit_real_T(&b_y, 1);
  for (b_i = 0; b_i < 12; b_i++) {
    i2 = (y->size[0] - b_i) - 1;
    if (12 - b_i > i2) {
      k = 0;
      i2 = 0;
    } else {
      k = 11 - b_i;
    }
    if ((X->size[0] != 0) && (X->size[1] != 0)) {
      result = X->size[0];
    } else {
      result = i2 - k;
      if (result == 0) {
        result = X->size[0];
        if (0 > X->size[0]) {
          result = 0;
        }
      }
    }
    empty_non_axis_sizes = (result == 0);
    if (empty_non_axis_sizes || ((X->size[0] != 0) && (X->size[1] != 0))) {
      loop_ub = X->size[1];
    } else {
      loop_ub = 0;
    }
    if (empty_non_axis_sizes || (i2 - k != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    aoffset = b_y->size[0];
    b_y->size[0] = i2 - k;
    emxEnsureCapacity_real_T(b_y, aoffset);
    aoffset = i2 - k;
    for (i2 = 0; i2 < aoffset; i2++) {
      b_y->data[i2] = y->data[k + i2];
    }
    for (i2 = 0; i2 < loop_ub; i2++) {
      for (k = 0; k < result; k++) {
        X->data[k + X->size[0] * i2] = X->data[k + result * i2];
      }
    }
    i2 = X->size[0] * X->size[1];
    X->size[0] = result;
    X->size[1] = loop_ub + sizes_idx_1;
    emxEnsureCapacity_real_T(X, i2);
    aoffset = sizes_idx_1;
    for (i2 = 0; i2 < aoffset; i2++) {
      for (k = 0; k < result; k++) {
        X->data[k + X->size[0] * loop_ub] = b_y->data[k];
      }
    }
  }
  emxFree_real_T(&b_y);
  /* Get OLS coefficients */
  result = X->size[1] - 1;
  loop_ub = X->size[0];
  i2 = A->size[0];
  A->size[0] = X->size[1];
  emxEnsureCapacity_real_T(A, i2);
  for (b_i = 0; b_i <= result; b_i++) {
    A->data[b_i] = 0.0;
  }
  for (k = 0; k < loop_ub; k++) {
    for (b_i = 0; b_i <= result; b_i++) {
      A->data[b_i] += X->data[b_i * X->size[0] + k] * y->data[i + k];
    }
  }
  emxInit_real_T(&r, 2);
  mtimes(X, X, r);
  b_mldivide(r, A);
  /* Get OLS residuals */
  result = X->size[0] - 1;
  loop_ub = X->size[1];
  i2 = U->size[0];
  U->size[0] = X->size[0];
  emxEnsureCapacity_real_T(U, i2);
  for (b_i = 0; b_i <= result; b_i++) {
    U->data[b_i] = 0.0;
  }
  for (k = 0; k < loop_ub; k++) {
    aoffset = k * X->size[0];
    for (b_i = 0; b_i <= result; b_i++) {
      U->data[b_i] += X->data[aoffset + b_i] * A->data[k];
    }
  }
  loop_ub = i1 - i;
  i1 = U->size[0];
  U->size[0] = loop_ub;
  emxEnsureCapacity_real_T(U, i1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    U->data[i1] = y->data[i + i1] - U->data[i1];
  }
  /* Get OLS variance covariance matrix */
  /* dof is Total Sample-lags-Number of Regressors */
  b_U = 0.0;
  loop_ub = U->size[0];
  for (i = 0; i < loop_ub; i++) {
    b_U += U->data[i] * U->data[i];
  }
  *SIGMA = b_U / (((double)y->size[0] - 12.0) - (double)A->size[0]);
  mtimes(X, X, r);
  inv(r, invXX);
  emxFree_real_T(&r);
}

/*
 * File trailer for olsvar.c
 *
 * [EOF]
 */
