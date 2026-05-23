/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: unconditional_forecast.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "unconditional_forecast.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Calculates unconditional of VAR by iterating
 *  phi       VAR coefficients (without constant)
 *  X         Initial conditions
 *  hor       The number of step ahead forecast
 *  stack X where the column is each variable, the first lag in first row,
 * second lag second row etc
 *
 *
 * Arguments    : const emxArray_real_T *phi
 *                const double init_data[]
 *                const int init_size[2]
 *                emxArray_real_T *forecasts
 * Return Type  : void
 */
void unconditional_forecast(const emxArray_real_T *phi,
                            const double init_data[], const int init_size[2],
                            emxArray_real_T *forecasts)
{
  emxArray_int8_T *result;
  emxArray_real_T *F;
  emxArray_real_T *X;
  emxArray_real_T *temp_forecast;
  emxArray_real_T *varargin_1;
  double tmp_data[124];
  double p;
  double t;
  int b_result;
  int inner;
  int input_sizes_idx_1;
  int jj;
  int k;
  int sizes_idx_1;
  boolean_T empty_non_axis_sizes;
  emxInit_int8_T(&result, 2);
  emxInit_real_T(&varargin_1, 2);
  p = (double)phi->size[0] / (double)phi->size[1];
  k = forecasts->size[0] * forecasts->size[1];
  forecasts->size[0] = 6;
  forecasts->size[1] = phi->size[1];
  emxEnsureCapacity_real_T(forecasts, k);
  t = (double)phi->size[1] * (p - 1.0);
  if (t < 0.0) {
    t = 0.0;
  }
  input_sizes_idx_1 = (int)t;
  k = varargin_1->size[0] * varargin_1->size[1];
  varargin_1->size[0] = (int)t;
  varargin_1->size[1] = (int)t;
  emxEnsureCapacity_real_T(varargin_1, k);
  sizes_idx_1 = (int)t * (int)t;
  for (k = 0; k < sizes_idx_1; k++) {
    varargin_1->data[k] = 0.0;
  }
  if ((int)t > 0) {
    for (k = 0; k < input_sizes_idx_1; k++) {
      varargin_1->data[k + varargin_1->size[0] * k] = 1.0;
    }
  }
  if ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0)) {
    b_result = varargin_1->size[0];
  } else if (((int)((double)phi->size[1] * (p - 1.0)) != 0) &&
             (phi->size[1] != 0)) {
    b_result = (int)((double)phi->size[1] * (p - 1.0));
  } else {
    b_result = varargin_1->size[0];
    if ((int)((double)phi->size[1] * (p - 1.0)) > varargin_1->size[0]) {
      b_result = (int)((double)phi->size[1] * (p - 1.0));
    }
  }
  empty_non_axis_sizes = (b_result == 0);
  if (empty_non_axis_sizes ||
      ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0))) {
    input_sizes_idx_1 = varargin_1->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      (((int)((double)phi->size[1] * (p - 1.0)) != 0) && (phi->size[1] != 0))) {
    sizes_idx_1 = phi->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  k = result->size[0] * result->size[1];
  result->size[0] = b_result;
  result->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_int8_T(result, k);
  for (k = 0; k < input_sizes_idx_1; k++) {
    for (inner = 0; inner < b_result; inner++) {
      result->data[inner + result->size[0] * k] =
          (signed char)varargin_1->data[inner + b_result * k];
    }
  }
  for (k = 0; k < sizes_idx_1; k++) {
    for (inner = 0; inner < b_result; inner++) {
      result->data[inner + result->size[0] * (k + input_sizes_idx_1)] = 0;
    }
  }
  k = varargin_1->size[0] * varargin_1->size[1];
  varargin_1->size[0] = phi->size[1];
  varargin_1->size[1] = phi->size[0];
  emxEnsureCapacity_real_T(varargin_1, k);
  sizes_idx_1 = phi->size[0];
  for (k = 0; k < sizes_idx_1; k++) {
    input_sizes_idx_1 = phi->size[1];
    for (inner = 0; inner < input_sizes_idx_1; inner++) {
      varargin_1->data[inner + varargin_1->size[0] * k] =
          phi->data[k + phi->size[0] * inner];
    }
  }
  if ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0)) {
    b_result = varargin_1->size[1];
  } else if ((result->size[0] != 0) && (result->size[1] != 0)) {
    b_result = result->size[1];
  } else {
    b_result = varargin_1->size[1];
    if (result->size[1] > varargin_1->size[1]) {
      b_result = result->size[1];
    }
  }
  empty_non_axis_sizes = (b_result == 0);
  if (empty_non_axis_sizes ||
      ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0))) {
    input_sizes_idx_1 = varargin_1->size[0];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((result->size[0] != 0) && (result->size[1] != 0))) {
    sizes_idx_1 = result->size[0];
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&F, 2);
  k = F->size[0] * F->size[1];
  F->size[0] = input_sizes_idx_1 + sizes_idx_1;
  F->size[1] = b_result;
  emxEnsureCapacity_real_T(F, k);
  for (k = 0; k < b_result; k++) {
    for (inner = 0; inner < input_sizes_idx_1; inner++) {
      F->data[inner + F->size[0] * k] =
          varargin_1->data[inner + input_sizes_idx_1 * k];
    }
  }
  emxFree_real_T(&varargin_1);
  for (k = 0; k < b_result; k++) {
    for (inner = 0; inner < sizes_idx_1; inner++) {
      F->data[(inner + input_sizes_idx_1) + F->size[0] * k] =
          result->data[inner + sizes_idx_1 * k];
    }
  }
  emxFree_int8_T(&result);
  input_sizes_idx_1 = init_size[1];
  sizes_idx_1 = init_size[1];
  for (k = 0; k < 4; k++) {
    for (inner = 0; inner < sizes_idx_1; inner++) {
      tmp_data[inner + input_sizes_idx_1 * k] = init_data[k + 4 * inner];
    }
  }
  emxInit_real_T(&X, 1);
  k = X->size[0];
  sizes_idx_1 = init_size[1] << 2;
  X->size[0] = sizes_idx_1;
  emxEnsureCapacity_real_T(X, k);
  for (k = 0; k < sizes_idx_1; k++) {
    X->data[k] = tmp_data[k];
  }
  b_result = F->size[0] - 1;
  inner = F->size[1];
  emxInit_real_T(&temp_forecast, 1);
  for (jj = 0; jj < 6; jj++) {
    k = temp_forecast->size[0];
    temp_forecast->size[0] = F->size[0];
    emxEnsureCapacity_real_T(temp_forecast, k);
    for (sizes_idx_1 = 0; sizes_idx_1 <= b_result; sizes_idx_1++) {
      temp_forecast->data[sizes_idx_1] = 0.0;
    }
    for (k = 0; k < inner; k++) {
      input_sizes_idx_1 = k * F->size[0];
      for (sizes_idx_1 = 0; sizes_idx_1 <= b_result; sizes_idx_1++) {
        temp_forecast->data[sizes_idx_1] +=
            F->data[input_sizes_idx_1 + sizes_idx_1] * X->data[k];
      }
    }
    sizes_idx_1 = forecasts->size[1];
    for (k = 0; k < sizes_idx_1; k++) {
      forecasts->data[jj + 6 * k] = temp_forecast->data[k];
    }
    k = X->size[0] - phi->size[1];
    if (1 > k) {
      sizes_idx_1 = 0;
    } else {
      sizes_idx_1 = k;
    }
    input_sizes_idx_1 = forecasts->size[1];
    k = temp_forecast->size[0];
    temp_forecast->size[0] = forecasts->size[1] + sizes_idx_1;
    emxEnsureCapacity_real_T(temp_forecast, k);
    for (k = 0; k < input_sizes_idx_1; k++) {
      temp_forecast->data[k] = forecasts->data[jj + 6 * k];
    }
    for (k = 0; k < sizes_idx_1; k++) {
      temp_forecast->data[k + input_sizes_idx_1] = X->data[k];
    }
    k = X->size[0];
    X->size[0] = temp_forecast->size[0];
    emxEnsureCapacity_real_T(X, k);
    sizes_idx_1 = temp_forecast->size[0];
    for (k = 0; k < sizes_idx_1; k++) {
      X->data[k] = temp_forecast->data[k];
    }
  }
  emxFree_real_T(&temp_forecast);
  emxFree_real_T(&X);
  emxFree_real_T(&F);
}

/*
 * File trailer for unconditional_forecast.c
 *
 * [EOF]
 */
