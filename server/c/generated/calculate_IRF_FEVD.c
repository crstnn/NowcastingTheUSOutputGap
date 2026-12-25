/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * calculate_IRF_FEVD.c
 *
 * Code generation for function 'calculate_IRF_FEVD'
 *
 */

/* Include files */
#include "calculate_IRF_FEVD.h"
#include "eye.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "mpower.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void calculate_IRF_FEVD(const emxArray_real_T *phi, const emxArray_real_T *A0,
                        emxArray_real_T *IRF)
{
  emxArray_real_T *b_bigeye;
  emxArray_real_T *b_result;
  emxArray_real_T *bigeye;
  emxArray_real_T *result;
  emxArray_real_T *varargin_1;
  const double *A0_data;
  const double *phi_data;
  double varargin_1_tmp;
  double *IRF_data;
  double *b_bigeye_data;
  double *bigeye_data;
  double *result_data;
  double *varargin_1_data;
  int b_loop_ub;
  int c;
  int i;
  int i1;
  int i2;
  int i3;
  int input_sizes_idx_1;
  int jj;
  int loop_ub;
  int sizes_idx_0;
  int sizes_idx_1;
  signed char input_sizes_idx_0;
  bool b;
  bool empty_non_axis_sizes;
  A0_data = A0->data;
  phi_data = phi->data;
  /* Benjamin Wong */
  /*  Monash University */
  /*  Edited July 2019 */
  /*  Calculates Impulse Response Function and Forecast variance decomposition
   */
  /*  from a VAR */
  /*  This function should be used in conjuction with olsvar or the BVAR */
  /*  function */
  /*  Inputs */
  /* phi                The VAR Coefficients */
  /* A0                 The impact matrix for identification */
  /* hor                The maximum horizon of the IRF and FEVD */
  /* varagin            Enter 'FEVD' if want to compute variance decomposition
   */
  /*  */
  /*  OUTPUTS */
  /*  IRF               The estimated impulse response function */
  /*  FEVD              The calculated variance decomposition */
  /*  Preliminaries */
  c = phi->size[1] * phi->size[1];
  loop_ub = IRF->size[0] * IRF->size[1];
  IRF->size[0] = c;
  IRF->size[1] = 6;
  emxEnsureCapacity_real_T(IRF, loop_ub);
  IRF_data = IRF->data;
  loop_ub = c * 6;
  for (i = 0; i < loop_ub; i++) {
    IRF_data[i] = rtNaN;
  }
  /* Construct companion matrix */
  emxInit_real_T(&result, 2);
  varargin_1_tmp = (double)phi->size[1] *
                   ((double)phi->size[0] / (double)phi->size[1] - 1.0);
  emxInit_real_T(&varargin_1, 2);
  eye(varargin_1_tmp, varargin_1);
  varargin_1_data = varargin_1->data;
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
  loop_ub = result->size[0] * result->size[1];
  result->size[0] = sizes_idx_0;
  i1 = input_sizes_idx_1 + sizes_idx_1;
  result->size[1] = i1;
  emxEnsureCapacity_real_T(result, loop_ub);
  result_data = result->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      result_data[i2 + result->size[0] * i] =
          varargin_1_data[i2 + sizes_idx_0 * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      result_data[i2 + result->size[0] * (i + input_sizes_idx_1)] = 0.0;
    }
  }
  sizes_idx_0 = phi->size[1];
  loop_ub = varargin_1->size[0] * varargin_1->size[1];
  varargin_1->size[0] = phi->size[1];
  input_sizes_idx_1 = phi->size[0];
  varargin_1->size[1] = phi->size[0];
  emxEnsureCapacity_real_T(varargin_1, loop_ub);
  varargin_1_data = varargin_1->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      varargin_1_data[i2 + varargin_1->size[0] * i] =
          phi_data[i + phi->size[0] * i2];
    }
  }
  b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
  if (b) {
    sizes_idx_1 = phi->size[0];
  } else if ((result->size[0] != 0) && (result->size[1] != 0)) {
    sizes_idx_1 = i1;
  } else {
    sizes_idx_1 = phi->size[0];
    if (result->size[1] > phi->size[0]) {
      sizes_idx_1 = i1;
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
  emxInit_real_T(&b_result, 2);
  loop_ub = b_result->size[0] * b_result->size[1];
  b_result->size[0] = input_sizes_idx_0 + sizes_idx_0;
  b_result->size[1] = sizes_idx_1;
  emxEnsureCapacity_real_T(b_result, loop_ub);
  bigeye_data = b_result->data;
  for (i2 = 0; i2 < sizes_idx_1; i2++) {
    loop_ub = input_sizes_idx_0;
    for (i = 0; i < loop_ub; i++) {
      bigeye_data[i + b_result->size[0] * i2] =
          varargin_1_data[i + input_sizes_idx_1 * i2];
    }
    for (i = 0; i < sizes_idx_0; i++) {
      bigeye_data[(i + input_sizes_idx_0) + b_result->size[0] * i2] =
          result_data[i + sizes_idx_0 * i2];
    }
  }
  eye(phi->size[1], varargin_1);
  varargin_1_data = varargin_1->data;
  b = ((varargin_1->size[0] != 0) && (varargin_1->size[1] != 0));
  if (b) {
    sizes_idx_0 = varargin_1->size[0];
  } else if ((phi->size[1] != 0) && ((int)varargin_1_tmp != 0)) {
    sizes_idx_0 = phi->size[1];
  } else {
    sizes_idx_0 = varargin_1->size[0];
    if (phi->size[1] > varargin_1->size[0]) {
      sizes_idx_0 = phi->size[1];
    }
  }
  empty_non_axis_sizes = (sizes_idx_0 == 0);
  if (empty_non_axis_sizes || b) {
    input_sizes_idx_1 = varargin_1->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((phi->size[1] != 0) && ((int)varargin_1_tmp != 0))) {
    sizes_idx_1 = (int)varargin_1_tmp;
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&bigeye, 2);
  loop_ub = bigeye->size[0] * bigeye->size[1];
  bigeye->size[0] = sizes_idx_0;
  b_loop_ub = input_sizes_idx_1 + sizes_idx_1;
  bigeye->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(bigeye, loop_ub);
  bigeye_data = bigeye->data;
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      bigeye_data[i2 + bigeye->size[0] * i] =
          varargin_1_data[i2 + sizes_idx_0 * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      bigeye_data[i2 + bigeye->size[0] * (i + input_sizes_idx_1)] = 0.0;
    }
  }
  input_sizes_idx_1 = bigeye->size[0];
  i1 = A0->size[1];
  emxInit_real_T(&b_bigeye, 2);
  for (jj = 0; jj < 6; jj++) {
    mpower(b_result, ((double)jj + 1.0) - 1.0, b_bigeye);
    b_bigeye_data = b_bigeye->data;
    loop_ub = result->size[0] * result->size[1];
    result->size[0] = input_sizes_idx_1;
    sizes_idx_0 = b_bigeye->size[1];
    result->size[1] = b_bigeye->size[1];
    emxEnsureCapacity_real_T(result, loop_ub);
    result_data = result->data;
    for (i = 0; i < input_sizes_idx_1; i++) {
      for (i2 = 0; i2 < sizes_idx_0; i2++) {
        varargin_1_tmp = 0.0;
        for (i3 = 0; i3 < b_loop_ub; i3++) {
          varargin_1_tmp += bigeye_data[i + bigeye->size[0] * i3] *
                            b_bigeye_data[i3 + b_bigeye->size[0] * i2];
        }
        result_data[i + result->size[0] * i2] = varargin_1_tmp;
      }
    }
    loop_ub = varargin_1->size[0] * varargin_1->size[1];
    varargin_1->size[0] = input_sizes_idx_1;
    varargin_1->size[1] = input_sizes_idx_1;
    emxEnsureCapacity_real_T(varargin_1, loop_ub);
    varargin_1_data = varargin_1->data;
    for (i3 = 0; i3 < input_sizes_idx_1; i3++) {
      for (i = 0; i < input_sizes_idx_1; i++) {
        varargin_1_data[i + varargin_1->size[0] * i3] = 0.0;
      }
      for (i = 0; i < sizes_idx_0; i++) {
        varargin_1_tmp = bigeye_data[i3 + bigeye->size[0] * i];
        for (i2 = 0; i2 < input_sizes_idx_1; i2++) {
          varargin_1_data[i2 + varargin_1->size[0] * i3] +=
              result_data[i2 + result->size[0] * i] * varargin_1_tmp;
        }
      }
    }
    loop_ub = b_bigeye->size[0] * b_bigeye->size[1];
    b_bigeye->size[0] = input_sizes_idx_1;
    b_bigeye->size[1] = i1;
    emxEnsureCapacity_real_T(b_bigeye, loop_ub);
    b_bigeye_data = b_bigeye->data;
    for (i3 = 0; i3 < i1; i3++) {
      for (i = 0; i < input_sizes_idx_1; i++) {
        b_bigeye_data[i + b_bigeye->size[0] * i3] = 0.0;
      }
      for (i = 0; i < input_sizes_idx_1; i++) {
        varargin_1_tmp = A0_data[i + A0->size[0] * i3];
        for (i2 = 0; i2 < input_sizes_idx_1; i2++) {
          b_bigeye_data[i2 + b_bigeye->size[0] * i3] +=
              varargin_1_data[i2 + varargin_1->size[0] * i] * varargin_1_tmp;
        }
      }
    }
    for (i = 0; i < c; i++) {
      IRF_data[i + IRF->size[0] * jj] = b_bigeye_data[i];
    }
  }
  emxFree_real_T(&b_bigeye);
  emxFree_real_T(&b_result);
  emxFree_real_T(&varargin_1);
  emxFree_real_T(&result);
  emxFree_real_T(&bigeye);
  /*  Calculate Variance Decomposition */
}

/* End of code generation (calculate_IRF_FEVD.c) */
