/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: BN_state_space.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "BN_state_space.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "mldivide.h"
#include "mtimes.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Benjamin Wong
 *  Monash University
 *  Calculates BN decomposition using Morley (2002)
 *
 * y              data
 * y_mean         vector of mean for the variables (as we work with demened)
 * p              lags
 * target_var     position of the target variable to do the decomposition
 * A_post         The VAR coefficients
 *
 *  stack all the high frequency variables first, then low frequency ones
 *  later
 *
 *  OUTPUT
 * Scenario_gap
 *
 * Arguments    : emxArray_real_T *y
 *                const double y_mean_data[]
 *                const int y_mean_size[2]
 *                const emxArray_real_T *A_post
 *                double target_var
 *                emxArray_real_T *Scenario_gap
 * Return Type  : void
 */
void BN_state_space(emxArray_real_T *y, const double y_mean_data[],
                    const int y_mean_size[2], const emxArray_real_T *A_post,
                    double target_var, emxArray_real_T *Scenario_gap)
{
  emxArray_real_T *BN_cycle;
  emxArray_real_T *F;
  emxArray_real_T *X;
  emxArray_real_T *b;
  emxArray_real_T *b_BN_cycle;
  emxArray_real_T *b_F;
  emxArray_real_T *b_X;
  emxArray_real_T *c_BN_cycle;
  emxArray_real_T *varargin_2;
  int N;
  int i;
  int i1;
  int i2;
  int i3;
  int ibmat;
  int input_sizes_idx_0;
  int loop_ub;
  int ncols;
  int ntilerows;
  int outsize_idx_0;
  int result;
  signed char b_input_sizes_idx_0;
  unsigned char sizes_idx_1;
  boolean_T empty_non_axis_sizes;
  emxInit_real_T(&b, 2);
  /*  */
  N = y->size[1];
  /* demean */
  i = b->size[0] * b->size[1];
  b->size[0] = y->size[0];
  b->size[1] = y_mean_size[1];
  emxEnsureCapacity_real_T(b, i);
  ncols = y_mean_size[1];
  ntilerows = y->size[0];
  for (outsize_idx_0 = 0; outsize_idx_0 < ncols; outsize_idx_0++) {
    ibmat = outsize_idx_0 * ntilerows;
    for (input_sizes_idx_0 = 0; input_sizes_idx_0 < ntilerows;
         input_sizes_idx_0++) {
      b->data[ibmat + input_sizes_idx_0] = y_mean_data[outsize_idx_0];
    }
  }
  loop_ub = y->size[0] * y->size[1];
  for (i = 0; i < loop_ub; i++) {
    y->data[i] -= b->data[i];
  }
  /* backcast data */
  if (N != 0) {
    result = N;
  } else if ((y->size[0] != 0) && (y->size[1] != 0)) {
    result = y->size[1];
  } else {
    result = 0;
    if (y->size[1] > 0) {
      result = y->size[1];
    }
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (N != 0)) {
    b_input_sizes_idx_0 = 4;
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || ((y->size[0] != 0) && (y->size[1] != 0))) {
    outsize_idx_0 = y->size[0];
  } else {
    outsize_idx_0 = 0;
  }
  emxInit_real_T(&BN_cycle, 2);
  i = b_input_sizes_idx_0 + outsize_idx_0;
  i1 = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = i;
  BN_cycle->size[1] = result;
  emxEnsureCapacity_real_T(BN_cycle, i1);
  for (i1 = 0; i1 < result; i1++) {
    loop_ub = b_input_sizes_idx_0;
    for (i2 = 0; i2 < loop_ub; i2++) {
      BN_cycle->data[i2 + BN_cycle->size[0] * i1] = 0.0;
    }
  }
  for (i1 = 0; i1 < result; i1++) {
    for (i2 = 0; i2 < outsize_idx_0; i2++) {
      BN_cycle->data[(i2 + b_input_sizes_idx_0) + BN_cycle->size[0] * i1] =
          y->data[i2 + outsize_idx_0 * i1];
    }
  }
  i1 = b->size[0] * b->size[1];
  b->size[0] = i;
  b->size[1] = result;
  emxEnsureCapacity_real_T(b, i1);
  for (i = 0; i < result; i++) {
    loop_ub = b_input_sizes_idx_0;
    for (i1 = 0; i1 < loop_ub; i1++) {
      b->data[i1 + b->size[0] * i] = 0.0;
    }
  }
  for (i = 0; i < result; i++) {
    for (i1 = 0; i1 < outsize_idx_0; i1++) {
      b->data[(i1 + b_input_sizes_idx_0) + b->size[0] * i] =
          y->data[i1 + outsize_idx_0 * i];
    }
  }
  i = y->size[0] * y->size[1];
  y->size[0] = b->size[0];
  y->size[1] = b->size[1];
  emxEnsureCapacity_real_T(y, i);
  loop_ub = b->size[0] * b->size[1];
  for (i = 0; i < loop_ub; i++) {
    y->data[i] = b->data[i];
  }
  emxFree_real_T(&b);
  /* Create Data Matrices */
  if (5 > BN_cycle->size[0]) {
    i = 0;
    i1 = 0;
  } else {
    i = 4;
    i1 = y->size[0];
  }
  emxInit_real_T(&X, 2);
  /* Cut Away first p lags (the backcasted stuff) */
  X->size[0] = 0;
  X->size[1] = 0;
  loop_ub = BN_cycle->size[1];
  emxInit_real_T(&b_BN_cycle, 2);
  for (ibmat = 0; ibmat < 4; ibmat++) {
    i2 = (BN_cycle->size[0] - ibmat) - 2;
    if (4 - ibmat > i2 + 1) {
      outsize_idx_0 = -1;
      i2 = -1;
    } else {
      outsize_idx_0 = 2 - ibmat;
    }
    if ((X->size[0] != 0) && (X->size[1] != 0)) {
      result = X->size[0];
    } else {
      input_sizes_idx_0 = i2 - outsize_idx_0;
      if ((input_sizes_idx_0 != 0) && (BN_cycle->size[1] != 0)) {
        result = input_sizes_idx_0;
      } else {
        result = X->size[0];
        if (input_sizes_idx_0 > X->size[0]) {
          result = input_sizes_idx_0;
        }
      }
    }
    empty_non_axis_sizes = (result == 0);
    if (empty_non_axis_sizes || ((X->size[0] != 0) && (X->size[1] != 0))) {
      ntilerows = X->size[1];
    } else {
      ntilerows = 0;
    }
    if (empty_non_axis_sizes ||
        ((i2 - outsize_idx_0 != 0) && (BN_cycle->size[1] != 0))) {
      sizes_idx_1 = (unsigned char)BN_cycle->size[1];
    } else {
      sizes_idx_1 = 0U;
    }
    input_sizes_idx_0 = b_BN_cycle->size[0] * b_BN_cycle->size[1];
    b_BN_cycle->size[0] = i2 - outsize_idx_0;
    b_BN_cycle->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_BN_cycle, input_sizes_idx_0);
    for (input_sizes_idx_0 = 0; input_sizes_idx_0 < loop_ub;
         input_sizes_idx_0++) {
      ncols = i2 - outsize_idx_0;
      for (i3 = 0; i3 < ncols; i3++) {
        b_BN_cycle->data[i3 + b_BN_cycle->size[0] * input_sizes_idx_0] =
            BN_cycle->data[((outsize_idx_0 + i3) +
                            BN_cycle->size[0] * input_sizes_idx_0) +
                           1];
      }
    }
    for (i2 = 0; i2 < ntilerows; i2++) {
      for (outsize_idx_0 = 0; outsize_idx_0 < result; outsize_idx_0++) {
        X->data[outsize_idx_0 + X->size[0] * i2] =
            X->data[outsize_idx_0 + result * i2];
      }
    }
    i2 = X->size[0] * X->size[1];
    X->size[0] = result;
    X->size[1] = ntilerows + sizes_idx_1;
    emxEnsureCapacity_real_T(X, i2);
    ncols = sizes_idx_1;
    for (i2 = 0; i2 < ncols; i2++) {
      for (outsize_idx_0 = 0; outsize_idx_0 < result; outsize_idx_0++) {
        X->data[outsize_idx_0 + X->size[0] * (i2 + ntilerows)] =
            b_BN_cycle->data[outsize_idx_0 + result * i2];
      }
    }
  }
  /*  BN Decomposition Starts here */
  /* Add current period in to incoporate current information set to do BN
   * decomposition */
  if (2 > X->size[0]) {
    i2 = -1;
    outsize_idx_0 = -1;
  } else {
    i2 = 0;
    outsize_idx_0 = X->size[0] - 1;
  }
  emxInit_real_T(&varargin_2, 2);
  input_sizes_idx_0 = X->size[1] - N;
  if (1 > input_sizes_idx_0) {
    loop_ub = 0;
  } else {
    loop_ub = input_sizes_idx_0;
  }
  i1 = (i1 - i) - 1;
  ntilerows = y->size[1];
  input_sizes_idx_0 = varargin_2->size[0] * varargin_2->size[1];
  varargin_2->size[0] = 1;
  varargin_2->size[1] = y->size[1] + loop_ub;
  emxEnsureCapacity_real_T(varargin_2, input_sizes_idx_0);
  for (input_sizes_idx_0 = 0; input_sizes_idx_0 < ntilerows;
       input_sizes_idx_0++) {
    varargin_2->data[input_sizes_idx_0] =
        y->data[(i + i1) + y->size[0] * input_sizes_idx_0];
  }
  for (i = 0; i < loop_ub; i++) {
    varargin_2->data[i + y->size[1]] =
        X->data[(X->size[0] + X->size[0] * i) - 1];
  }
  loop_ub = outsize_idx_0 - i2;
  if ((loop_ub != 0) && (X->size[1] != 0)) {
    result = X->size[1];
  } else if (varargin_2->size[1] != 0) {
    result = varargin_2->size[1];
  } else if (X->size[1] > 0) {
    result = X->size[1];
  } else {
    result = 0;
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || ((loop_ub != 0) && (X->size[1] != 0))) {
    input_sizes_idx_0 = outsize_idx_0 - i2;
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || (varargin_2->size[1] != 0)) {
    outsize_idx_0 = 1;
  } else {
    outsize_idx_0 = 0;
  }
  ncols = N * 3;
  i = b_BN_cycle->size[0] * b_BN_cycle->size[1];
  b_BN_cycle->size[0] = ncols;
  b_BN_cycle->size[1] = ncols;
  emxEnsureCapacity_real_T(b_BN_cycle, i);
  ntilerows = ncols * ncols;
  for (i = 0; i < ntilerows; i++) {
    b_BN_cycle->data[i] = 0.0;
  }
  if (ncols > 0) {
    for (ntilerows = 0; ntilerows < ncols; ntilerows++) {
      b_BN_cycle->data[ntilerows + b_BN_cycle->size[0] * ntilerows] = 1.0;
    }
  }
  if ((b_BN_cycle->size[0] != 0) && (b_BN_cycle->size[1] != 0)) {
    ibmat = b_BN_cycle->size[0];
  } else if ((N * 3 != 0) && (N != 0)) {
    ibmat = ncols;
  } else {
    ibmat = b_BN_cycle->size[0];
    if (N * 3 > b_BN_cycle->size[0]) {
      ibmat = ncols;
    }
  }
  empty_non_axis_sizes = (ibmat == 0);
  if (empty_non_axis_sizes ||
      ((b_BN_cycle->size[0] != 0) && (b_BN_cycle->size[1] != 0))) {
    sizes_idx_1 = (unsigned char)b_BN_cycle->size[1];
  } else {
    sizes_idx_1 = 0U;
  }
  if (empty_non_axis_sizes || ((N * 3 != 0) && (N != 0))) {
    b_input_sizes_idx_0 = (signed char)N;
  } else {
    b_input_sizes_idx_0 = 0;
  }
  i = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = ibmat;
  BN_cycle->size[1] = sizes_idx_1 + b_input_sizes_idx_0;
  emxEnsureCapacity_real_T(BN_cycle, i);
  ntilerows = sizes_idx_1;
  for (i = 0; i < ntilerows; i++) {
    for (i1 = 0; i1 < ibmat; i1++) {
      BN_cycle->data[i1 + BN_cycle->size[0] * i] =
          b_BN_cycle->data[i1 + ibmat * i];
    }
  }
  ntilerows = b_input_sizes_idx_0;
  for (i = 0; i < ntilerows; i++) {
    for (i1 = 0; i1 < ibmat; i1++) {
      BN_cycle->data[i1 + BN_cycle->size[0] * (i + sizes_idx_1)] = 0.0;
    }
  }
  i = b_BN_cycle->size[0] * b_BN_cycle->size[1];
  b_BN_cycle->size[0] = A_post->size[1];
  b_BN_cycle->size[1] = A_post->size[0];
  emxEnsureCapacity_real_T(b_BN_cycle, i);
  ntilerows = A_post->size[0];
  for (i = 0; i < ntilerows; i++) {
    ncols = A_post->size[1];
    for (i1 = 0; i1 < ncols; i1++) {
      b_BN_cycle->data[i1 + b_BN_cycle->size[0] * i] =
          A_post->data[i + A_post->size[0] * i1];
    }
  }
  if ((b_BN_cycle->size[0] != 0) && (b_BN_cycle->size[1] != 0)) {
    ibmat = b_BN_cycle->size[1];
  } else if ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0)) {
    ibmat = BN_cycle->size[1];
  } else {
    ibmat = b_BN_cycle->size[1];
    if (BN_cycle->size[1] > b_BN_cycle->size[1]) {
      ibmat = BN_cycle->size[1];
    }
  }
  empty_non_axis_sizes = (ibmat == 0);
  if (empty_non_axis_sizes ||
      ((b_BN_cycle->size[0] != 0) && (b_BN_cycle->size[1] != 0))) {
    ncols = b_BN_cycle->size[0];
  } else {
    ncols = 0;
  }
  if (empty_non_axis_sizes ||
      ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0))) {
    sizes_idx_1 = (unsigned char)BN_cycle->size[0];
  } else {
    sizes_idx_1 = 0U;
  }
  emxInit_real_T(&F, 2);
  ntilerows = sizes_idx_1;
  i = F->size[0] * F->size[1];
  F->size[0] = ncols + sizes_idx_1;
  F->size[1] = ibmat;
  emxEnsureCapacity_real_T(F, i);
  for (i = 0; i < ibmat; i++) {
    for (i1 = 0; i1 < ncols; i1++) {
      F->data[i1 + F->size[0] * i] = b_BN_cycle->data[i1 + ncols * i];
    }
  }
  for (i = 0; i < ibmat; i++) {
    for (i1 = 0; i1 < ntilerows; i1++) {
      F->data[(i1 + ncols) + F->size[0] * i] =
          BN_cycle->data[i1 + sizes_idx_1 * i];
    }
  }
  ncols = N << 2;
  i = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = ncols;
  BN_cycle->size[1] = ncols;
  emxEnsureCapacity_real_T(BN_cycle, i);
  ntilerows = ncols * ncols;
  for (i = 0; i < ntilerows; i++) {
    BN_cycle->data[i] = 0.0;
  }
  if (ncols > 0) {
    for (ntilerows = 0; ntilerows < ncols; ntilerows++) {
      BN_cycle->data[ntilerows + BN_cycle->size[0] * ntilerows] = 1.0;
    }
  }
  i = b_BN_cycle->size[0] * b_BN_cycle->size[1];
  b_BN_cycle->size[0] = ncols;
  b_BN_cycle->size[1] = ncols;
  emxEnsureCapacity_real_T(b_BN_cycle, i);
  ntilerows = ncols * ncols;
  for (i = 0; i < ntilerows; i++) {
    b_BN_cycle->data[i] = 0.0;
  }
  if (ncols > 0) {
    for (ntilerows = 0; ntilerows < ncols; ntilerows++) {
      b_BN_cycle->data[ntilerows + b_BN_cycle->size[0] * ntilerows] = 1.0;
    }
  }
  emxInit_real_T(&c_BN_cycle, 2);
  i = c_BN_cycle->size[0] * c_BN_cycle->size[1];
  c_BN_cycle->size[0] = BN_cycle->size[0];
  c_BN_cycle->size[1] = BN_cycle->size[1];
  emxEnsureCapacity_real_T(c_BN_cycle, i);
  ntilerows = BN_cycle->size[0] * BN_cycle->size[1];
  for (i = 0; i < ntilerows; i++) {
    c_BN_cycle->data[i] = BN_cycle->data[i] - F->data[i];
  }
  emxInit_real_T(&b_F, 2);
  i = b_F->size[0] * b_F->size[1];
  b_F->size[0] = F->size[0];
  b_F->size[1] = F->size[1];
  emxEnsureCapacity_real_T(b_F, i);
  ntilerows = F->size[0] * F->size[1];
  for (i = 0; i < ntilerows; i++) {
    b_F->data[i] = -F->data[i];
  }
  emxInit_real_T(&b_X, 2);
  ntilerows = X->size[1];
  i = b_X->size[0] * b_X->size[1];
  b_X->size[0] = loop_ub;
  b_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(b_X, i);
  for (i = 0; i < ntilerows; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_X->data[i1 + b_X->size[0] * i] =
          X->data[((i2 + i1) + X->size[0] * i) + 1];
    }
  }
  i = X->size[0] * X->size[1];
  X->size[0] = input_sizes_idx_0 + outsize_idx_0;
  X->size[1] = result;
  emxEnsureCapacity_real_T(X, i);
  for (i = 0; i < result; i++) {
    for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
      X->data[i1 + X->size[0] * i] = b_X->data[i1 + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&b_X);
  for (i = 0; i < result; i++) {
    for (i1 = 0; i1 < outsize_idx_0; i1++) {
      X->data[input_sizes_idx_0 + X->size[0] * i] =
          varargin_2->data[outsize_idx_0 * i];
    }
  }
  emxFree_real_T(&varargin_2);
  mldivide(c_BN_cycle, b_BN_cycle, BN_cycle);
  d_mtimes(b_F, BN_cycle, F);
  c_mtimes(F, X, BN_cycle);
  if (1 > N) {
    loop_ub = 0;
  } else {
    loop_ub = N;
  }
  ncols = BN_cycle->size[1] - 1;
  i = b_BN_cycle->size[0] * b_BN_cycle->size[1];
  b_BN_cycle->size[0] = BN_cycle->size[1];
  b_BN_cycle->size[1] = loop_ub;
  emxEnsureCapacity_real_T(b_BN_cycle, i);
  emxFree_real_T(&b_F);
  emxFree_real_T(&c_BN_cycle);
  emxFree_real_T(&F);
  emxFree_real_T(&X);
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 <= ncols; i1++) {
      b_BN_cycle->data[i1 + b_BN_cycle->size[0] * i] =
          BN_cycle->data[i + BN_cycle->size[0] * i1];
    }
  }
  i = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = b_BN_cycle->size[0];
  BN_cycle->size[1] = b_BN_cycle->size[1];
  emxEnsureCapacity_real_T(BN_cycle, i);
  loop_ub = b_BN_cycle->size[0] * b_BN_cycle->size[1];
  for (i = 0; i < loop_ub; i++) {
    BN_cycle->data[i] = b_BN_cycle->data[i];
  }
  emxFree_real_T(&b_BN_cycle);
  loop_ub = BN_cycle->size[0];
  i = Scenario_gap->size[0];
  Scenario_gap->size[0] = BN_cycle->size[0];
  emxEnsureCapacity_real_T(Scenario_gap, i);
  for (i = 0; i < loop_ub; i++) {
    Scenario_gap->data[i] =
        BN_cycle->data[i + BN_cycle->size[0] * ((int)target_var - 1)];
  }
  emxFree_real_T(&BN_cycle);
}

/*
 * File trailer for BN_state_space.c
 *
 * [EOF]
 */
