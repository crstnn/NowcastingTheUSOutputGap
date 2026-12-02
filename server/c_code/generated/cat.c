/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * cat.c
 *
 * Code generation for function 'cat'
 *
 */

/* Include files */
#include "cat.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void binary_expand_op(emxArray_real_T *in1, const emxArray_real_T *in2,
                      const emxArray_real_T *in3, const emxArray_real_T *in4,
                      const emxArray_real_T *in5)
{
  emxArray_real_T *b_in2;
  emxArray_real_T *b_in4;
  const double *in2_data;
  const double *in3_data;
  const double *in4_data;
  const double *in5_data;
  double *b_in2_data;
  double *b_in4_data;
  double *in1_data;
  int b_loop_ub;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in5_data = in5->data;
  in4_data = in4->data;
  in3_data = in3->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in2, 1);
  if (in3->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in3->size[0];
  }
  stride_0_0 = b_in2->size[0];
  b_in2->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_1_0 = (in3->size[0] != 1);
  for (i = 0; i < loop_ub; i++) {
    b_in2_data[i] = in2_data[i * stride_0_0] - in3_data[i * stride_1_0];
  }
  emxInit_real_T(&b_in4, 1);
  if (in5->size[0] == 1) {
    b_loop_ub = in4->size[0];
  } else {
    b_loop_ub = in5->size[0];
  }
  stride_0_0 = b_in4->size[0];
  b_in4->size[0] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in4, stride_0_0);
  b_in4_data = b_in4->data;
  stride_0_0 = (in4->size[0] != 1);
  stride_1_0 = (in5->size[0] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    b_in4_data[i] = in4_data[i * stride_0_0] - in5_data[i * stride_1_0];
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = 2;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < loop_ub; i++) {
    in1_data[i] = b_in2_data[i];
  }
  emxFree_real_T(&b_in2);
  for (i = 0; i < b_loop_ub; i++) {
    in1_data[i + in1->size[0]] = b_in4_data[i];
  }
  emxFree_real_T(&b_in4);
}

/* End of code generation (cat.c) */
