/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * olsvar.c
 *
 * Code generation for function 'olsvar'
 *
 */

/* Include files */
#include "olsvar.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "inv.h"
#include "mldivide.h"
#include "rt_nonfinite.h"

/* Function Declarations */
static void binary_expand_op_7(emxArray_real_T *in1, const emxArray_real_T *in2,
                               int in3, int in4, const emxArray_real_T *in5,
                               const emxArray_real_T *in6);

/* Function Definitions */
static void binary_expand_op_7(emxArray_real_T *in1, const emxArray_real_T *in2,
                               int in3, int in4, const emxArray_real_T *in5,
                               const emxArray_real_T *in6)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  const double *in5_data;
  const double *in6_data;
  double *b_in2_data;
  double *in1_data;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in6_data = in6->data;
  in5_data = in5->data;
  in2_data = in2->data;
  stride_1_0 = in5->size[0];
  loop_ub = in5->size[1];
  stride_0_0 = in1->size[0];
  in1->size[0] = stride_1_0;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < stride_1_0; i++) {
    in1_data[i] = 0.0;
  }
  for (i = 0; i < loop_ub; i++) {
    double d;
    d = in6_data[i];
    for (i1 = 0; i1 < stride_1_0; i1++) {
      in1_data[i1] += in5_data[i1 + in5->size[0] * i] * d;
    }
  }
  emxInit_real_T(&b_in2, 1);
  if (in1->size[0] == 1) {
    loop_ub = (in4 - in3) + 1;
  } else {
    loop_ub = in1->size[0];
  }
  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in4 - in3 != 0);
  stride_1_0 = (in1->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[in3 + i * stride_0_0] - in1_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in2_data[i];
  }
  emxFree_real_T(&b_in2);
}

double b_olsvar(const emxArray_real_T *y, emxArray_real_T *A,
                emxArray_real_T *U, emxArray_real_T *invXX, emxArray_real_T *X)
{
  emxArray_real_T *b_X;
  emxArray_real_T *b_y;
  emxArray_real_T *c_X;
  const double *y_data;
  double SIGMA;
  double b_U;
  double *A_data;
  double *U_data;
  double *X_data;
  int b_i;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int loop_ub;
  X_data = X->data;
  y_data = y->data;
  /* Benjamin Wong */
  /* RBNZ */
  /* Nov 2014 */
  /*  edited in Feb 2020 to remove constant */
  /*  This estimates an OLS reduced form VAR without a constant */
  /*  */
  /* INPUTS */
  /* y  Data(TxN) */
  /* p  lags */
  /* OUTPUTS */
  /* A      VAR Coefficients */
  /* SIGMA  Reduced form variance covariance matrix */
  /* U      Time Series of Residuals */
  /* length of Time Series */
  if (y->size[0] < 5) {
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
  emxInit_real_T(&b_X, 2);
  for (b_i = 0; b_i < 4; b_i++) {
    int d_loop_ub;
    int result;
    signed char sizes_idx_1;
    bool b;
    bool empty_non_axis_sizes;
    loop_ub = (y->size[0] - b_i) - 1;
    if (4 - b_i > loop_ub) {
      b_loop_ub = 0;
      loop_ub = 0;
    } else {
      b_loop_ub = 3 - b_i;
    }
    b = ((X->size[0] != 0) && (X->size[1] != 0));
    if (b) {
      result = X->size[0];
    } else {
      result = loop_ub - b_loop_ub;
      if (result == 0) {
        result = X->size[0];
        if (X->size[0] < 0) {
          result = 0;
        }
      }
    }
    empty_non_axis_sizes = (result == 0);
    if (empty_non_axis_sizes || b) {
      d_loop_ub = X->size[1];
    } else {
      d_loop_ub = 0;
    }
    if (empty_non_axis_sizes || (loop_ub - b_loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    c_loop_ub = loop_ub - b_loop_ub;
    loop_ub = b_y->size[0];
    b_y->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(b_y, loop_ub);
    U_data = b_y->data;
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      U_data[i3] = y_data[b_loop_ub + i3];
    }
    loop_ub = b_X->size[0] * b_X->size[1];
    b_X->size[0] = result;
    c_loop_ub = d_loop_ub + sizes_idx_1;
    b_X->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(b_X, loop_ub);
    A_data = b_X->data;
    for (i2 = 0; i2 < d_loop_ub; i2++) {
      for (i4 = 0; i4 < result; i4++) {
        A_data[i4 + b_X->size[0] * i2] = X_data[i4 + result * i2];
      }
    }
    loop_ub = sizes_idx_1;
    for (i3 = 0; i3 < loop_ub; i3++) {
      for (i2 = 0; i2 < result; i2++) {
        A_data[i2 + b_X->size[0] * d_loop_ub] = U_data[i2];
      }
    }
    loop_ub = X->size[0] * X->size[1];
    X->size[0] = b_X->size[0];
    X->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(X, loop_ub);
    X_data = X->data;
    loop_ub = b_X->size[0] * b_X->size[1];
    for (i3 = 0; i3 < loop_ub; i3++) {
      X_data[i3] = A_data[i3];
    }
  }
  emxFree_real_T(&b_X);
  emxFree_real_T(&b_y);
  /* Get OLS coefficients */
  c_loop_ub = X->size[1];
  b_loop_ub = X->size[0];
  loop_ub = A->size[0];
  A->size[0] = X->size[1];
  emxEnsureCapacity_real_T(A, loop_ub);
  A_data = A->data;
  emxInit_real_T(&c_X, 2);
  loop_ub = c_X->size[0] * c_X->size[1];
  c_X->size[0] = X->size[1];
  c_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(c_X, loop_ub);
  U_data = c_X->data;
  for (i2 = 0; i2 < c_loop_ub; i2++) {
    b_U = 0.0;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_U += X_data[i3 + X->size[0] * i2] * y_data[i + i3];
    }
    A_data[i2] = b_U;
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      b_U = 0.0;
      for (i4 = 0; i4 < b_loop_ub; i4++) {
        b_U += X_data[i4 + X->size[0] * i3] * X_data[i4 + X->size[0] * i2];
      }
      U_data[i3 + c_X->size[0] * i2] = b_U;
    }
  }
  mldivide(c_X, A);
  A_data = A->data;
  /* Get OLS residuals */
  if (i1 - i == X->size[0]) {
    loop_ub = U->size[0];
    U->size[0] = X->size[0];
    emxEnsureCapacity_real_T(U, loop_ub);
    U_data = U->data;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_U = 0.0;
      for (i4 = 0; i4 < c_loop_ub; i4++) {
        b_U += X_data[i3 + X->size[0] * i4] * A_data[i4];
      }
      U_data[i3] = y_data[i + i3] - b_U;
    }
  } else {
    binary_expand_op_7(U, y, i, i1 - 1, X, A);
    U_data = U->data;
  }
  /* Get OLS variance covariance matrix */
  /* dof is Total Sample-lags-Number of Regressors */
  loop_ub = U->size[0];
  b_U = 0.0;
  for (i3 = 0; i3 < loop_ub; i3++) {
    b_U += U_data[i3] * U_data[i3];
  }
  SIGMA = b_U / (((double)y->size[0] - 4.0) - (double)A->size[0]);
  c_loop_ub = X->size[1];
  b_loop_ub = X->size[0];
  loop_ub = c_X->size[0] * c_X->size[1];
  c_X->size[0] = X->size[1];
  c_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(c_X, loop_ub);
  U_data = c_X->data;
  for (i3 = 0; i3 < c_loop_ub; i3++) {
    for (i4 = 0; i4 < c_loop_ub; i4++) {
      b_U = 0.0;
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        b_U += X_data[i2 + X->size[0] * i4] * X_data[i2 + X->size[0] * i3];
      }
      U_data[i4 + c_X->size[0] * i3] = b_U;
    }
  }
  inv(c_X, invXX);
  emxFree_real_T(&c_X);
  return SIGMA;
}

double olsvar(const emxArray_real_T *y, emxArray_real_T *A, emxArray_real_T *U,
              emxArray_real_T *invXX, emxArray_real_T *X)
{
  emxArray_real_T *b_X;
  emxArray_real_T *b_y;
  emxArray_real_T *c_X;
  const double *y_data;
  double SIGMA;
  double b_U;
  double *A_data;
  double *U_data;
  double *X_data;
  int b_i;
  int b_loop_ub;
  int c_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int loop_ub;
  X_data = X->data;
  y_data = y->data;
  /* Benjamin Wong */
  /* RBNZ */
  /* Nov 2014 */
  /*  edited in Feb 2020 to remove constant */
  /*  This estimates an OLS reduced form VAR without a constant */
  /*  */
  /* INPUTS */
  /* y  Data(TxN) */
  /* p  lags */
  /* OUTPUTS */
  /* A      VAR Coefficients */
  /* SIGMA  Reduced form variance covariance matrix */
  /* U      Time Series of Residuals */
  /* length of Time Series */
  if (y->size[0] < 13) {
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
  emxInit_real_T(&b_X, 2);
  for (b_i = 0; b_i < 12; b_i++) {
    int d_loop_ub;
    int result;
    signed char sizes_idx_1;
    bool b;
    bool empty_non_axis_sizes;
    loop_ub = (y->size[0] - b_i) - 1;
    if (12 - b_i > loop_ub) {
      b_loop_ub = 0;
      loop_ub = 0;
    } else {
      b_loop_ub = 11 - b_i;
    }
    b = ((X->size[0] != 0) && (X->size[1] != 0));
    if (b) {
      result = X->size[0];
    } else {
      result = loop_ub - b_loop_ub;
      if (result == 0) {
        result = X->size[0];
        if (X->size[0] < 0) {
          result = 0;
        }
      }
    }
    empty_non_axis_sizes = (result == 0);
    if (empty_non_axis_sizes || b) {
      d_loop_ub = X->size[1];
    } else {
      d_loop_ub = 0;
    }
    if (empty_non_axis_sizes || (loop_ub - b_loop_ub != 0)) {
      sizes_idx_1 = 1;
    } else {
      sizes_idx_1 = 0;
    }
    c_loop_ub = loop_ub - b_loop_ub;
    loop_ub = b_y->size[0];
    b_y->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(b_y, loop_ub);
    U_data = b_y->data;
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      U_data[i3] = y_data[b_loop_ub + i3];
    }
    loop_ub = b_X->size[0] * b_X->size[1];
    b_X->size[0] = result;
    c_loop_ub = d_loop_ub + sizes_idx_1;
    b_X->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(b_X, loop_ub);
    A_data = b_X->data;
    for (i2 = 0; i2 < d_loop_ub; i2++) {
      for (i4 = 0; i4 < result; i4++) {
        A_data[i4 + b_X->size[0] * i2] = X_data[i4 + result * i2];
      }
    }
    loop_ub = sizes_idx_1;
    for (i3 = 0; i3 < loop_ub; i3++) {
      for (i2 = 0; i2 < result; i2++) {
        A_data[i2 + b_X->size[0] * d_loop_ub] = U_data[i2];
      }
    }
    loop_ub = X->size[0] * X->size[1];
    X->size[0] = b_X->size[0];
    X->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(X, loop_ub);
    X_data = X->data;
    loop_ub = b_X->size[0] * b_X->size[1];
    for (i3 = 0; i3 < loop_ub; i3++) {
      X_data[i3] = A_data[i3];
    }
  }
  emxFree_real_T(&b_X);
  emxFree_real_T(&b_y);
  /* Get OLS coefficients */
  c_loop_ub = X->size[1];
  b_loop_ub = X->size[0];
  loop_ub = A->size[0];
  A->size[0] = X->size[1];
  emxEnsureCapacity_real_T(A, loop_ub);
  A_data = A->data;
  emxInit_real_T(&c_X, 2);
  loop_ub = c_X->size[0] * c_X->size[1];
  c_X->size[0] = X->size[1];
  c_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(c_X, loop_ub);
  U_data = c_X->data;
  for (i2 = 0; i2 < c_loop_ub; i2++) {
    b_U = 0.0;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_U += X_data[i3 + X->size[0] * i2] * y_data[i + i3];
    }
    A_data[i2] = b_U;
    for (i3 = 0; i3 < c_loop_ub; i3++) {
      b_U = 0.0;
      for (i4 = 0; i4 < b_loop_ub; i4++) {
        b_U += X_data[i4 + X->size[0] * i3] * X_data[i4 + X->size[0] * i2];
      }
      U_data[i3 + c_X->size[0] * i2] = b_U;
    }
  }
  mldivide(c_X, A);
  A_data = A->data;
  /* Get OLS residuals */
  if (i1 - i == X->size[0]) {
    loop_ub = U->size[0];
    U->size[0] = X->size[0];
    emxEnsureCapacity_real_T(U, loop_ub);
    U_data = U->data;
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      b_U = 0.0;
      for (i4 = 0; i4 < c_loop_ub; i4++) {
        b_U += X_data[i3 + X->size[0] * i4] * A_data[i4];
      }
      U_data[i3] = y_data[i + i3] - b_U;
    }
  } else {
    binary_expand_op_7(U, y, i, i1 - 1, X, A);
    U_data = U->data;
  }
  /* Get OLS variance covariance matrix */
  /* dof is Total Sample-lags-Number of Regressors */
  loop_ub = U->size[0];
  b_U = 0.0;
  for (i3 = 0; i3 < loop_ub; i3++) {
    b_U += U_data[i3] * U_data[i3];
  }
  SIGMA = b_U / (((double)y->size[0] - 12.0) - (double)A->size[0]);
  c_loop_ub = X->size[1];
  b_loop_ub = X->size[0];
  loop_ub = c_X->size[0] * c_X->size[1];
  c_X->size[0] = X->size[1];
  c_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(c_X, loop_ub);
  U_data = c_X->data;
  for (i3 = 0; i3 < c_loop_ub; i3++) {
    for (i4 = 0; i4 < c_loop_ub; i4++) {
      b_U = 0.0;
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        b_U += X_data[i2 + X->size[0] * i4] * X_data[i2 + X->size[0] * i3];
      }
      U_data[i4 + c_X->size[0] * i3] = b_U;
    }
  }
  inv(c_X, invXX);
  emxFree_real_T(&c_X);
  return SIGMA;
}

/* End of code generation (olsvar.c) */
