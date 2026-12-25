/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * conditional_forecast.c
 *
 * Code generation for function 'conditional_forecast'
 *
 */

/* Include files */
#include "conditional_forecast.h"
#include "eye.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Declarations */
static void binary_expand_op_11(double in1_data[], const int in1_size[2],
                                int in2, const emxArray_real_T *in3, int in4,
                                const double in5_data[], const int in5_size[2]);

/* Function Definitions */
static void binary_expand_op_11(double in1_data[], const int in1_size[2],
                                int in2, const emxArray_real_T *in3, int in4,
                                const double in5_data[], const int in5_size[2])
{
  const double *in3_data;
  int i;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  in3_data = in3->data;
  stride_0_1 = (in4 != 0);
  stride_1_1 = (in5_size[1] != 1);
  loop_ub = in1_size[1];
  for (i = 0; i < loop_ub; i++) {
    in1_data[in2 + 6 * i] =
        in3_data[i * stride_0_1] + in5_data[in2 + 6 * (i * stride_1_1)];
  }
}

void conditional_forecast(const emxArray_real_T *phi, const double init_data[],
                          const int init_size[2], const double ehat_data[],
                          const int ehat_size[2], double forecasts_data[],
                          int forecasts_size[2])
{
  emxArray_real_T *F;
  emxArray_real_T *X;
  emxArray_real_T *result;
  emxArray_real_T *temp_forecast;
  emxArray_real_T *varargin_1;
  double tmp_data[244];
  const double *phi_data;
  double varargin_1_tmp;
  double *F_data;
  double *X_data;
  double *temp_forecast_data;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int input_sizes_idx_1;
  int jj;
  int loop_ub;
  int sizes_idx_0;
  int sizes_idx_1;
  signed char input_sizes_idx_0;
  bool b;
  bool empty_non_axis_sizes;
  phi_data = phi->data;
  /*  Calculates conditional of VAR by iterating */
  /*  phi       VAR coefficients (without constant) */
  /*  X         Initial conditions */
  /*  hor       The number of step ahead forecast */
  /*  ehat      the solved sequence of reduced form shock (you need to do */
  /*            Wagganor-Zha to get this solved sequence */
  /*  stack X where the column is each variable, the first lag in first row,
   * second */
  /*  lag second row etc */
  forecasts_size[0] = 6;
  loop_ub = phi->size[1];
  forecasts_size[1] = phi->size[1];
  emxInit_real_T(&result, 2);
  varargin_1_tmp = (double)phi->size[1] *
                   ((double)phi->size[0] / (double)phi->size[1] - 1.0);
  emxInit_real_T(&varargin_1, 2);
  eye(varargin_1_tmp, varargin_1);
  X_data = varargin_1->data;
  b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
  if (b) {
    sizes_idx_0 = varargin_1->size[0];
  } else if (((int)varargin_1_tmp != 0) && (phi->size[1] != 0)) {
    sizes_idx_0 = (int)varargin_1_tmp;
  } else {
    sizes_idx_0 = varargin_1->size[0];
    if ((int)varargin_1_tmp > varargin_1->size[0]) {
      sizes_idx_0 = (int)varargin_1_tmp;
    }
  }
  empty_non_axis_sizes = (sizes_idx_0 == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_1 = varargin_1->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      (((int)varargin_1_tmp != 0) && (phi->size[1] != 0))) {
    sizes_idx_1 = phi->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  b_loop_ub = result->size[0] * result->size[1];
  result->size[0] = sizes_idx_0;
  i = input_sizes_idx_1 + sizes_idx_1;
  result->size[1] = i;
  emxEnsureCapacity_real_T(result, b_loop_ub);
  temp_forecast_data = result->data;
  for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      temp_forecast_data[i2 + result->size[0] * i1] =
          X_data[i2 + sizes_idx_0 * i1];
    }
  }
  for (i1 = 0; i1 < sizes_idx_1; i1++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      temp_forecast_data[i2 + result->size[0] * (i1 + input_sizes_idx_1)] = 0.0;
    }
  }
  b_loop_ub = varargin_1->size[0] * varargin_1->size[1];
  varargin_1->size[0] = phi->size[1];
  sizes_idx_0 = phi->size[0];
  varargin_1->size[1] = phi->size[0];
  emxEnsureCapacity_real_T(varargin_1, b_loop_ub);
  X_data = varargin_1->data;
  for (i1 = 0; i1 < sizes_idx_0; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      X_data[i2 + varargin_1->size[0] * i1] = phi_data[i1 + phi->size[0] * i2];
    }
  }
  b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
  if (b) {
    sizes_idx_1 = phi->size[0];
  } else if ((result->size[0] != 0) && (result->size[1] != 0)) {
    sizes_idx_1 = i;
  } else {
    sizes_idx_1 = phi->size[0];
    if (result->size[1] > phi->size[0]) {
      sizes_idx_1 = i;
    }
  }
  empty_non_axis_sizes = (sizes_idx_1 == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_0 = (signed char)varargin_1->size[0];
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes ||
      ((result->size[0] != 0) && (result->size[1] != 0))) {
    sizes_idx_0 = result->size[0];
  } else {
    sizes_idx_0 = 0;
  }
  input_sizes_idx_1 = input_sizes_idx_0;
  emxInit_real_T(&F, 2);
  i = input_sizes_idx_0 + sizes_idx_0;
  b_loop_ub = F->size[0] * F->size[1];
  F->size[0] = i;
  F->size[1] = sizes_idx_1;
  emxEnsureCapacity_real_T(F, b_loop_ub);
  F_data = F->data;
  for (i2 = 0; i2 < sizes_idx_1; i2++) {
    b_loop_ub = input_sizes_idx_0;
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      F_data[i1 + F->size[0] * i2] = X_data[i1 + input_sizes_idx_1 * i2];
    }
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      F_data[(i1 + input_sizes_idx_0) + F->size[0] * i2] =
          temp_forecast_data[i1 + sizes_idx_0 * i2];
    }
  }
  emxFree_real_T(&varargin_1);
  emxFree_real_T(&result);
  b_loop_ub = init_size[1];
  for (i1 = 0; i1 < 4; i1++) {
    for (i2 = 0; i2 < b_loop_ub; i2++) {
      tmp_data[i2 + b_loop_ub * i1] = init_data[i1 + 4 * i2];
    }
  }
  emxInit_real_T(&X, 1);
  sizes_idx_0 = b_loop_ub << 2;
  b_loop_ub = X->size[0];
  X->size[0] = sizes_idx_0;
  emxEnsureCapacity_real_T(X, b_loop_ub);
  X_data = X->data;
  for (i1 = 0; i1 < sizes_idx_0; i1++) {
    X_data[i1] = tmp_data[i1];
  }
  sizes_idx_1 = F->size[1];
  emxInit_real_T(&temp_forecast, 1);
  for (jj = 0; jj < 6; jj++) {
    b_loop_ub = temp_forecast->size[0];
    temp_forecast->size[0] = i;
    emxEnsureCapacity_real_T(temp_forecast, b_loop_ub);
    temp_forecast_data = temp_forecast->data;
    for (i1 = 0; i1 < i; i1++) {
      temp_forecast_data[i1] = 0.0;
    }
    for (i1 = 0; i1 < sizes_idx_1; i1++) {
      for (i2 = 0; i2 < i; i2++) {
        temp_forecast_data[i2] += F_data[i2 + F->size[0] * i1] * X_data[i1];
      }
    }
    if (loop_ub == ehat_size[1]) {
      b_loop_ub = forecasts_size[1];
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        sizes_idx_0 = jj + 6 * i1;
        forecasts_data[sizes_idx_0] =
            temp_forecast_data[i1] + ehat_data[sizes_idx_0];
      }
    } else {
      binary_expand_op_11(forecasts_data, forecasts_size, jj, temp_forecast,
                          loop_ub - 1, ehat_data, ehat_size);
    }
    /* adding constant adn shocks   */
    b_loop_ub = X->size[0] - phi->size[1];
    if (b_loop_ub < 1) {
      b_loop_ub = 0;
    }
    input_sizes_idx_1 = forecasts_size[1] + b_loop_ub;
    sizes_idx_0 = temp_forecast->size[0];
    temp_forecast->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(temp_forecast, sizes_idx_0);
    temp_forecast_data = temp_forecast->data;
    sizes_idx_0 = forecasts_size[1];
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      temp_forecast_data[i1] = forecasts_data[jj + 6 * i1];
    }
    for (i1 = 0; i1 < b_loop_ub; i1++) {
      temp_forecast_data[i1 + forecasts_size[1]] = X_data[i1];
    }
    b_loop_ub = X->size[0];
    X->size[0] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(X, b_loop_ub);
    X_data = X->data;
    for (i1 = 0; i1 < input_sizes_idx_1; i1++) {
      X_data[i1] = temp_forecast_data[i1];
    }
  }
  emxFree_real_T(&temp_forecast);
  emxFree_real_T(&X);
  emxFree_real_T(&F);
}

/* End of code generation (conditional_forecast.c) */
