/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * BN_state_space.c
 *
 * Code generation for function 'BN_state_space'
 *
 */

/* Include files */
#include "BN_state_space.h"
#include "Bayes_MF_BN.h"
#include "eye.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "mldivide.h"
#include "repmat.h"
#include "rt_nonfinite.h"

/* Function Declarations */
static void minus(emxArray_real_T *in1, const emxArray_real_T *in2);

/* Function Definitions */
static void minus(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in1;
  const double *in2_data;
  double *b_in1_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_0;
  int stride_1_1;
  in2_data = in2->data;
  in1_data = in1->data;
  emxInit_real_T(&b_in1, 2);
  if (in2->size[0] == 1) {
    loop_ub = in1->size[0];
  } else {
    loop_ub = in2->size[0];
  }
  stride_0_0 = b_in1->size[0] * b_in1->size[1];
  b_in1->size[0] = loop_ub;
  if (in2->size[1] == 1) {
    b_loop_ub = in1->size[1];
  } else {
    b_loop_ub = in2->size[1];
  }
  b_in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in1, stride_0_0);
  b_in1_data = b_in1->data;
  stride_0_0 = (in1->size[0] != 1);
  stride_0_1 = (in1->size[1] != 1);
  stride_1_0 = (in2->size[0] != 1);
  stride_1_1 = (in2->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in1_data[i1 + b_in1->size[0] * i] =
          in1_data[i1 * stride_0_0 + in1->size[0] * (i * stride_0_1)] -
          in2_data[i1 * stride_1_0 + in2->size[0] * (i * stride_1_1)];
    }
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in1_data[i1 + b_in1->size[0] * i];
    }
  }
  emxFree_real_T(&b_in1);
}

void BN_state_space(emxArray_real_T *y, const double y_mean_data[],
                    const int y_mean_size[2], const emxArray_real_T *A_post,
                    double target_var, emxArray_real_T *Scenario_gap)
{
  emxArray_real_T *X;
  emxArray_real_T *b_X;
  emxArray_real_T *b_result;
  emxArray_real_T *b_y;
  emxArray_real_T *c_result;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *varargin_2;
  const double *A_post_data;
  double BN_cycle_tmp;
  double *Scenario_gap_data;
  double *X_data;
  double *b_X_data;
  double *b_y_data;
  double *varargin_2_data;
  double *y_data;
  int N;
  int b_i;
  int b_input_sizes_idx_0;
  int b_loop_ub;
  int b_sizes_idx_0;
  int c_loop_ub;
  int d_loop_ub;
  int i;
  int i1;
  int input_sizes_idx_1;
  int loop_ub;
  int result;
  int result_size_idx_0;
  int sizes_idx_0;
  int sizes_idx_1;
  signed char input_sizes_idx_0;
  bool b_empty_non_axis_sizes;
  bool empty_non_axis_sizes;
  A_post_data = A_post->data;
  y_data = y->data;
  /*  Benjamin Wong */
  /*  Monash University */
  /*  Calculates BN decomposition using Morley (2002) */
  /*  */
  /* y              data */
  /* y_mean         vector of mean for the variables (as we work with demened)
   */
  /* p              lags */
  /* target_var     position of the target variable to do the decomposition */
  /* A_post         The VAR coefficients */
  /*  */
  /*  stack all the high frequency variables first, then low frequency ones */
  /*  later */
  /*  */
  /*  OUTPUT */
  /* Scenario_gap       */
  /*  */
  N = y->size[1];
  /* demean */
  emxInit_real_T(&r, 2);
  b_repmat(y_mean_data, y_mean_size, y->size[0], r);
  Scenario_gap_data = r->data;
  if ((y->size[0] == r->size[0]) && (y->size[1] == r->size[1])) {
    loop_ub = y->size[0] * y->size[1];
    for (i = 0; i < loop_ub; i++) {
      y_data[i] -= Scenario_gap_data[i];
    }
  } else {
    minus(y, r);
    y_data = y->data;
  }
  emxFree_real_T(&r);
  /* backcast data */
  if (N != 0) {
    sizes_idx_0 = N;
  } else if ((y->size[0] != 0) && (y->size[1] != 0)) {
    sizes_idx_0 = y->size[1];
  } else {
    sizes_idx_0 = 0;
    if (y->size[1] > 0) {
      sizes_idx_0 = y->size[1];
    }
  }
  empty_non_axis_sizes = (sizes_idx_0 == 0);
  if (empty_non_axis_sizes || (N != 0)) {
    input_sizes_idx_0 = 4;
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || ((y->size[0] != 0) && (y->size[1] != 0))) {
    b_sizes_idx_0 = y->size[0];
  } else {
    b_sizes_idx_0 = 0;
  }
  result_size_idx_0 = input_sizes_idx_0 + b_sizes_idx_0;
  emxInit_real_T(&r1, 2);
  loop_ub = r1->size[0] * r1->size[1];
  r1->size[0] = result_size_idx_0;
  r1->size[1] = sizes_idx_0;
  emxEnsureCapacity_real_T(r1, loop_ub);
  Scenario_gap_data = r1->data;
  for (i1 = 0; i1 < sizes_idx_0; i1++) {
    loop_ub = input_sizes_idx_0;
    for (i = 0; i < loop_ub; i++) {
      Scenario_gap_data[i + r1->size[0] * i1] = 0.0;
    }
    for (i = 0; i < b_sizes_idx_0; i++) {
      Scenario_gap_data[(i + input_sizes_idx_0) + r1->size[0] * i1] =
          y_data[i + b_sizes_idx_0 * i1];
    }
  }
  loop_ub = y->size[0] * y->size[1];
  y->size[0] = result_size_idx_0;
  b_loop_ub = r1->size[1];
  y->size[1] = r1->size[1];
  emxEnsureCapacity_real_T(y, loop_ub);
  y_data = y->data;
  loop_ub = r1->size[0] * r1->size[1];
  for (i = 0; i < loop_ub; i++) {
    y_data[i] = Scenario_gap_data[i];
  }
  emxFree_real_T(&r1);
  /* Create Data Matrices */
  if (result_size_idx_0 < 5) {
    b_sizes_idx_0 = 0;
    b_input_sizes_idx_0 = 0;
  } else {
    b_sizes_idx_0 = 4;
    b_input_sizes_idx_0 = result_size_idx_0;
  }
  /* Cut Away first p lags (the backcasted stuff) */
  emxInit_real_T(&X, 2);
  X_data = X->data;
  X->size[0] = 0;
  X->size[1] = 0;
  emxInit_real_T(&b_y, 2);
  emxInit_real_T(&b_X, 2);
  for (b_i = 0; b_i < 4; b_i++) {
    sizes_idx_0 = (result_size_idx_0 - b_i) - 1;
    if (4 - b_i > sizes_idx_0) {
      c_loop_ub = 0;
      sizes_idx_0 = 0;
    } else {
      c_loop_ub = 3 - b_i;
    }
    empty_non_axis_sizes = ((X->size[0] != 0) && (X->size[1] != 0));
    if (empty_non_axis_sizes) {
      result = X->size[0];
    } else {
      loop_ub = sizes_idx_0 - c_loop_ub;
      if ((loop_ub != 0) && (y->size[1] != 0)) {
        result = loop_ub;
      } else {
        result = X->size[0];
        if (loop_ub > X->size[0]) {
          result = loop_ub;
        }
      }
    }
    b_empty_non_axis_sizes = (result == 0);
    if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
      d_loop_ub = X->size[1];
    } else {
      d_loop_ub = 0;
    }
    if (b_empty_non_axis_sizes ||
        ((sizes_idx_0 - c_loop_ub != 0) && (y->size[1] != 0))) {
      sizes_idx_1 = b_loop_ub;
    } else {
      sizes_idx_1 = 0;
    }
    input_sizes_idx_1 = sizes_idx_0 - c_loop_ub;
    loop_ub = b_y->size[0] * b_y->size[1];
    b_y->size[0] = input_sizes_idx_1;
    b_y->size[1] = b_loop_ub;
    emxEnsureCapacity_real_T(b_y, loop_ub);
    b_y_data = b_y->data;
    for (i = 0; i < b_loop_ub; i++) {
      for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
        b_y_data[i1 + b_y->size[0] * i] =
            y_data[(c_loop_ub + i1) + y->size[0] * i];
      }
    }
    loop_ub = b_X->size[0] * b_X->size[1];
    b_X->size[0] = result;
    sizes_idx_0 = d_loop_ub + sizes_idx_1;
    b_X->size[1] = sizes_idx_0;
    emxEnsureCapacity_real_T(b_X, loop_ub);
    b_X_data = b_X->data;
    for (i = 0; i < d_loop_ub; i++) {
      for (i1 = 0; i1 < result; i1++) {
        b_X_data[i1 + b_X->size[0] * i] = X_data[i1 + result * i];
      }
    }
    for (i = 0; i < sizes_idx_1; i++) {
      for (i1 = 0; i1 < result; i1++) {
        b_X_data[i1 + b_X->size[0] * (i + d_loop_ub)] =
            b_y_data[i1 + result * i];
      }
    }
    loop_ub = X->size[0] * X->size[1];
    X->size[0] = b_X->size[0];
    X->size[1] = sizes_idx_0;
    emxEnsureCapacity_real_T(X, loop_ub);
    X_data = X->data;
    loop_ub = b_X->size[0] * b_X->size[1];
    for (i = 0; i < loop_ub; i++) {
      X_data[i] = b_X_data[i];
    }
  }
  /*  BN Decomposition Starts here */
  /* Add current period in to incoporate current information set to do BN
   * decomposition */
  if (X->size[0] < 2) {
    result = 0;
    c_loop_ub = 0;
  } else {
    result = 1;
    c_loop_ub = X->size[0];
  }
  input_sizes_idx_1 = X->size[1] - N;
  if (input_sizes_idx_1 < 1) {
    input_sizes_idx_1 = 0;
  }
  sizes_idx_0 = (b_input_sizes_idx_0 - b_sizes_idx_0) - 1;
  emxInit_real_T(&varargin_2, 2);
  loop_ub = varargin_2->size[0] * varargin_2->size[1];
  varargin_2->size[0] = 1;
  result_size_idx_0 = y->size[1] + input_sizes_idx_1;
  varargin_2->size[1] = result_size_idx_0;
  emxEnsureCapacity_real_T(varargin_2, loop_ub);
  varargin_2_data = varargin_2->data;
  for (i = 0; i < b_loop_ub; i++) {
    varargin_2_data[i] = y_data[(b_sizes_idx_0 + sizes_idx_0) + y->size[0] * i];
  }
  for (i = 0; i < input_sizes_idx_1; i++) {
    varargin_2_data[i + y->size[1]] = X_data[(X->size[0] + X->size[0] * i) - 1];
  }
  d_loop_ub = c_loop_ub - result;
  empty_non_axis_sizes = ((d_loop_ub != 0) && (X->size[1] != 0));
  if (empty_non_axis_sizes) {
    result_size_idx_0 = X->size[1];
  } else if (varargin_2->size[1] == 0) {
    result_size_idx_0 = X->size[1];
  }
  b_empty_non_axis_sizes = (result_size_idx_0 == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    b_input_sizes_idx_0 = c_loop_ub - result;
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes || (varargin_2->size[1] != 0)) {
    b_sizes_idx_0 = 1;
  } else {
    b_sizes_idx_0 = 0;
  }
  emxInit_real_T(&y, 2);
  eye((double)N * 3.0, b_X);
  b_X_data = b_X->data;
  empty_non_axis_sizes = ((b_X->size[0] != 0) && (b_X->size[1] != 0));
  if (empty_non_axis_sizes) {
    sizes_idx_0 = b_X->size[0];
  } else if ((N * 3 != 0) && (N != 0)) {
    sizes_idx_0 = N * 3;
  } else {
    sizes_idx_0 = b_X->size[0];
    if (N * 3 > b_X->size[0]) {
      sizes_idx_0 = N * 3;
    }
  }
  b_empty_non_axis_sizes = (sizes_idx_0 == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes_idx_1 = b_X->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (b_empty_non_axis_sizes || ((N * 3 != 0) && (N != 0))) {
    sizes_idx_1 = N;
  } else {
    sizes_idx_1 = 0;
  }
  loop_ub = y->size[0] * y->size[1];
  y->size[0] = sizes_idx_0;
  c_loop_ub = input_sizes_idx_1 + sizes_idx_1;
  y->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(y, loop_ub);
  y_data = y->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      y_data[i1 + y->size[0] * i] = b_X_data[i1 + sizes_idx_0 * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      y_data[i1 + y->size[0] * (i + input_sizes_idx_1)] = 0.0;
    }
  }
  emxInit_real_T(&b_result, 2);
  sizes_idx_0 = A_post->size[1];
  loop_ub = b_X->size[0] * b_X->size[1];
  b_X->size[0] = A_post->size[1];
  input_sizes_idx_1 = A_post->size[0];
  b_X->size[1] = A_post->size[0];
  emxEnsureCapacity_real_T(b_X, loop_ub);
  b_X_data = b_X->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      b_X_data[i1 + b_X->size[0] * i] = A_post_data[i + A_post->size[0] * i1];
    }
  }
  empty_non_axis_sizes = ((b_X->size[0] != 0) && (b_X->size[1] != 0));
  if (empty_non_axis_sizes) {
    input_sizes_idx_1 = A_post->size[0];
  } else if ((y->size[0] != 0) && (y->size[1] != 0)) {
    input_sizes_idx_1 = c_loop_ub;
  } else {
    input_sizes_idx_1 = A_post->size[0];
    if (y->size[1] > A_post->size[0]) {
      input_sizes_idx_1 = c_loop_ub;
    }
  }
  b_empty_non_axis_sizes = (input_sizes_idx_1 == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes_idx_0 = (signed char)b_X->size[0];
  } else {
    input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes || ((y->size[0] != 0) && (y->size[1] != 0))) {
    sizes_idx_0 = y->size[0];
  } else {
    sizes_idx_0 = 0;
  }
  loop_ub = b_result->size[0] * b_result->size[1];
  b_result->size[0] = input_sizes_idx_0 + sizes_idx_0;
  b_result->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(b_result, loop_ub);
  Scenario_gap_data = b_result->data;
  for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
    loop_ub = input_sizes_idx_0;
    for (i = 0; i < loop_ub; i++) {
      Scenario_gap_data[i + b_result->size[0] * i1] =
          b_X_data[i + input_sizes_idx_0 * i1];
    }
    for (i = 0; i < sizes_idx_0; i++) {
      Scenario_gap_data[(i + input_sizes_idx_0) + b_result->size[0] * i1] =
          y_data[i + sizes_idx_0 * i1];
    }
  }
  BN_cycle_tmp = (double)N * 4.0;
  eye(BN_cycle_tmp, y);
  y_data = y->data;
  eye(BN_cycle_tmp, b_X);
  if ((y->size[0] == b_result->size[0]) && (y->size[1] == b_result->size[1])) {
    loop_ub = b_y->size[0] * b_y->size[1];
    b_y->size[0] = y->size[0];
    b_y->size[1] = y->size[1];
    emxEnsureCapacity_real_T(b_y, loop_ub);
    b_y_data = b_y->data;
    loop_ub = y->size[0] * y->size[1];
    for (i = 0; i < loop_ub; i++) {
      b_y_data[i] = y_data[i] - Scenario_gap_data[i];
    }
    b_mldivide(b_y, b_X);
    b_X_data = b_X->data;
  } else {
    binary_expand_op_3(y, b_result, b_X);
    b_X_data = b_X->data;
  }
  c_loop_ub = b_result->size[0];
  loop_ub = b_y->size[0] * b_y->size[1];
  b_y->size[0] = b_result->size[0];
  sizes_idx_0 = b_result->size[1];
  b_y->size[1] = b_result->size[1];
  emxEnsureCapacity_real_T(b_y, loop_ub);
  b_y_data = b_y->data;
  loop_ub = b_result->size[0] * b_result->size[1];
  for (i = 0; i < loop_ub; i++) {
    b_y_data[i] = -Scenario_gap_data[i];
  }
  loop_ub = X->size[1];
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < d_loop_ub; i1++) {
      X_data[i1 + d_loop_ub * i] = X_data[(result + i1) + X->size[0] * i];
    }
  }
  loop_ub = X->size[0] * X->size[1];
  X->size[0] = d_loop_ub;
  emxEnsureCapacity_real_T(X, loop_ub);
  X_data = X->data;
  emxInit_real_T(&c_result, 2);
  loop_ub = c_result->size[0] * c_result->size[1];
  c_result->size[0] = b_result->size[0];
  input_sizes_idx_1 = b_X->size[1];
  c_result->size[1] = b_X->size[1];
  emxEnsureCapacity_real_T(c_result, loop_ub);
  Scenario_gap_data = c_result->data;
  for (i = 0; i < c_loop_ub; i++) {
    for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
      BN_cycle_tmp = 0.0;
      for (b_i = 0; b_i < sizes_idx_0; b_i++) {
        BN_cycle_tmp += b_y_data[i + b_y->size[0] * b_i] *
                        b_X_data[b_i + b_X->size[0] * i1];
      }
      Scenario_gap_data[i + c_result->size[0] * i1] = BN_cycle_tmp;
    }
  }
  loop_ub = b_X->size[0] * b_X->size[1];
  b_X->size[0] = result_size_idx_0;
  sizes_idx_0 = b_input_sizes_idx_0 + b_sizes_idx_0;
  b_X->size[1] = sizes_idx_0;
  emxEnsureCapacity_real_T(b_X, loop_ub);
  b_X_data = b_X->data;
  for (i = 0; i < b_input_sizes_idx_0; i++) {
    for (i1 = 0; i1 < result_size_idx_0; i1++) {
      b_X_data[i1 + b_X->size[0] * i] = X_data[i + b_input_sizes_idx_0 * i1];
    }
  }
  emxFree_real_T(&X);
  for (i = 0; i < b_sizes_idx_0; i++) {
    for (i1 = 0; i1 < result_size_idx_0; i1++) {
      b_X_data[i1 + b_X->size[0] * b_input_sizes_idx_0] =
          varargin_2_data[b_sizes_idx_0 * i1];
    }
  }
  emxFree_real_T(&varargin_2);
  loop_ub = y->size[0] * y->size[1];
  y->size[0] = b_result->size[0];
  emxFree_real_T(&b_result);
  y->size[1] = sizes_idx_0;
  emxEnsureCapacity_real_T(y, loop_ub);
  y_data = y->data;
  for (b_i = 0; b_i < sizes_idx_0; b_i++) {
    for (i = 0; i < c_loop_ub; i++) {
      y_data[i + y->size[0] * b_i] = 0.0;
    }
    for (i = 0; i < input_sizes_idx_1; i++) {
      BN_cycle_tmp = b_X_data[i + b_X->size[0] * b_i];
      for (i1 = 0; i1 < c_loop_ub; i1++) {
        y_data[i1 + y->size[0] * b_i] +=
            Scenario_gap_data[i1 + c_result->size[0] * i] * BN_cycle_tmp;
      }
    }
  }
  emxFree_real_T(&c_result);
  emxFree_real_T(&b_X);
  loop_ub = b_y->size[0] * b_y->size[1];
  b_y->size[0] = sizes_idx_0;
  b_y->size[1] = N;
  emxEnsureCapacity_real_T(b_y, loop_ub);
  b_y_data = b_y->data;
  for (i = 0; i < N; i++) {
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      b_y_data[i1 + b_y->size[0] * i] = y_data[i + y->size[0] * i1];
    }
  }
  loop_ub = y->size[0] * y->size[1];
  y->size[0] = sizes_idx_0;
  y->size[1] = N;
  emxEnsureCapacity_real_T(y, loop_ub);
  y_data = y->data;
  loop_ub = b_y->size[0] * b_y->size[1];
  for (i = 0; i < loop_ub; i++) {
    y_data[i] = b_y_data[i];
  }
  emxFree_real_T(&b_y);
  loop_ub = Scenario_gap->size[0];
  Scenario_gap->size[0] = sizes_idx_0;
  emxEnsureCapacity_real_T(Scenario_gap, loop_ub);
  Scenario_gap_data = Scenario_gap->data;
  for (i = 0; i < sizes_idx_0; i++) {
    Scenario_gap_data[i] = y_data[i + y->size[0] * ((int)target_var - 1)];
  }
  emxFree_real_T(&y);
}

/* End of code generation (BN_state_space.c) */
