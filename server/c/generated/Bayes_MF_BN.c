/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Bayes_MF_BN.c
 *
 * Code generation for function 'Bayes_MF_BN'
 *
 */

/* Include files */
#include "Bayes_MF_BN.h"
#include "blockedSummation.h"
#include "diag.h"
#include "exp.h"
#include "eye.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_rtwutil.h"
#include "gap_calc_types.h"
#include "inv.h"
#include "kron.h"
#include "mean.h"
#include "mldivide.h"
#include "olsvar.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include "var.h"
#include <string.h>

/* Function Declarations */
static void binary_expand_op_1(double in1_data[], int in2, double in3, int in4,
                               const emxArray_real_T *in5, int in7, int in8,
                               const emxArray_real_T *in9, int in10,
                               const emxArray_real_T *in11, int in12, int in13);

static void binary_expand_op_2(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const int in4[2], const double in5_data[],
                               const int *in5_size);

static void binary_expand_op_4(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3, const int in4[2],
                               int in5, const emxArray_real_T *in6,
                               const int in7[2], const emxArray_real_T *in8);

static void binary_expand_op_5(emxArray_real_T *in1, const emxArray_real_T *in2,
                               int in3, int in4, const emxArray_real_T *in5,
                               const emxArray_real_T *in6);

static void binary_expand_op_6(emxArray_real_T *in1,
                               const emxArray_real_T *in2);

/* Function Definitions */
static void binary_expand_op_1(double in1_data[], int in2, double in3, int in4,
                               const emxArray_real_T *in5, int in7, int in8,
                               const emxArray_real_T *in9, int in10,
                               const emxArray_real_T *in11, int in12, int in13)
{
  emxArray_real_T *b_in11;
  emxArray_real_T *b_in9;
  emxArray_real_T *c_in11;
  const double *in11_data;
  const double *in5_data;
  const double *in9_data;
  double d;
  double *b_in11_data;
  double *c_in11_data;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_0_0;
  int stride_1_0;
  in11_data = in11->data;
  in9_data = in9->data;
  in5_data = in5->data;
  loop_ub = in11->size[0];
  stride_1_0 = in11->size[1];
  emxInit_real_T(&b_in11, 2);
  stride_0_0 = b_in11->size[0] * b_in11->size[1];
  b_in11->size[0] = loop_ub;
  b_in11->size[1] = in12 + 1;
  emxEnsureCapacity_real_T(b_in11, stride_0_0);
  b_in11_data = b_in11->data;
  for (i = 0; i <= in12; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in11_data[i1 + b_in11->size[0] * i] = 0.0;
    }
    for (i1 = 0; i1 < stride_1_0; i1++) {
      d = in9_data[i + in9->size[0] * i1];
      for (i2 = 0; i2 < loop_ub; i2++) {
        b_in11_data[i2 + b_in11->size[0] * i] +=
            in11_data[i2 + in11->size[0] * i1] * d;
      }
    }
  }
  stride_1_0 = b_in11->size[1];
  emxInit_real_T(&c_in11, 1);
  stride_0_0 = c_in11->size[0];
  c_in11->size[0] = loop_ub;
  emxEnsureCapacity_real_T(c_in11, stride_0_0);
  c_in11_data = c_in11->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    c_in11_data[i1] = 0.0;
  }
  for (i2 = 0; i2 < stride_1_0; i2++) {
    d = in5_data[(in13 + i2) + 12];
    for (i1 = 0; i1 < loop_ub; i1++) {
      c_in11_data[i1] += b_in11_data[i1 + b_in11->size[0] * i2] * d;
    }
  }
  emxFree_real_T(&b_in11);
  stride_1_0 = in9->size[1];
  emxInit_real_T(&b_in9, 1);
  stride_0_0 = b_in9->size[0];
  b_in9->size[0] = in10 + 1;
  emxEnsureCapacity_real_T(b_in9, stride_0_0);
  b_in11_data = b_in9->data;
  for (i1 = 0; i1 <= in10; i1++) {
    b_in11_data[i1] = 0.0;
  }
  for (i1 = 0; i1 < stride_1_0; i1++) {
    for (i2 = 0; i2 <= in10; i2++) {
      b_in11_data[i2] += in9_data[i2 + in9->size[0] * i1] * c_in11_data[i1];
    }
  }
  if (b_in9->size[0] == 1) {
    loop_ub = (in8 - in7) - 11;
  } else {
    loop_ub = b_in9->size[0];
  }
  stride_0_0 = c_in11->size[0];
  c_in11->size[0] = loop_ub;
  emxEnsureCapacity_real_T(c_in11, stride_0_0);
  c_in11_data = c_in11->data;
  stride_0_0 = ((in8 - in7) - 11 != 1);
  stride_1_0 = (b_in9->size[0] != 1);
  for (i1 = 0; i1 < loop_ub; i1++) {
    c_in11_data[i1] =
        in5_data[(in7 + i1 * stride_0_0) + 12] - b_in11_data[i1 * stride_1_0];
  }
  stride_0_0 = b_in9->size[0];
  b_in9->size[0] = loop_ub;
  emxEnsureCapacity_real_T(b_in9, stride_0_0);
  b_in11_data = b_in9->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    b_in11_data[i1] = c_in11_data[i1];
  }
  emxFree_real_T(&c_in11);
  in1_data[in2 * (int)in3 + in4] = var(b_in9);
  emxFree_real_T(&b_in9);
}

static void binary_expand_op_2(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const int in4[2], const double in5_data[],
                               const int *in5_size)
{
  double tmp_data[31];
  int i;
  int loop_ub;
  int stride_2_0;
  if (*in5_size == 1) {
    if (in4[0] == 1) {
      loop_ub = in2->size[1];
    } else {
      loop_ub = in4[0];
    }
  } else {
    loop_ub = *in5_size;
  }
  stride_2_0 = (*in5_size != 1);
  for (i = 0; i < loop_ub; i++) {
    tmp_data[i] = 0.0 * in5_data[i * stride_2_0];
  }
  emxReserve_real_T(in1);
  diag(tmp_data, loop_ub, in1->data, in1->size);
}

static void binary_expand_op_4(emxArray_real_T *in1, const emxArray_real_T *in2,
                               const emxArray_real_T *in3, const int in4[2],
                               int in5, const emxArray_real_T *in6,
                               const int in7[2], const emxArray_real_T *in8)
{
  emxArray_real_T *b_in2;
  emxArray_real_T *b_in3;
  const double *in2_data;
  const double *in3_data;
  const double *in6_data;
  const double *in8_data;
  double *b_in3_data;
  double *in1_data;
  int b_loop_ub;
  int c_loop_ub;
  int d_loop_ub;
  int i;
  int i1;
  int i2;
  int in4_idx_0;
  int in7_idx_0;
  int loop_ub;
  in8_data = in8->data;
  in6_data = in6->data;
  in3_data = in3->data;
  in2_data = in2->data;
  in4_idx_0 = in4[0];
  in7_idx_0 = in7[0];
  emxInit_real_T(&b_in3, 2);
  loop_ub = in4_idx_0 + in7_idx_0;
  b_loop_ub = b_in3->size[0] * b_in3->size[1];
  b_in3->size[0] = loop_ub;
  b_in3->size[1] = in5;
  emxEnsureCapacity_real_T(b_in3, b_loop_ub);
  b_in3_data = b_in3->data;
  for (i = 0; i < in5; i++) {
    for (i1 = 0; i1 < in4_idx_0; i1++) {
      b_in3_data[i1 + b_in3->size[0] * i] = in3_data[i1 + in4_idx_0 * i];
    }
    for (i2 = 0; i2 < in7_idx_0; i2++) {
      b_in3_data[(i2 + in4_idx_0) + b_in3->size[0] * i] =
          in6_data[i2 + in7_idx_0 * i];
    }
  }
  b_loop_ub = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  emxEnsureCapacity_real_T(in1, b_loop_ub);
  in4_idx_0 = in8->size[1];
  b_loop_ub = in1->size[0] * in1->size[1];
  in1->size[1] = in4_idx_0;
  emxEnsureCapacity_real_T(in1, b_loop_ub);
  in1_data = in1->data;
  for (i1 = 0; i1 < loop_ub; i1++) {
    for (i2 = 0; i2 < in4_idx_0; i2++) {
      double d;
      d = 0.0;
      b_loop_ub = b_in3->size[1];
      for (i = 0; i < b_loop_ub; i++) {
        d += b_in3_data[i1 + b_in3->size[0] * i] *
             in8_data[i + in8->size[0] * i2];
      }
      in1_data[i1 + in1->size[0] * i2] = d;
    }
  }
  emxFree_real_T(&b_in3);
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    c_loop_ub = in2->size[0];
  } else {
    c_loop_ub = in1->size[0];
  }
  b_loop_ub = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = c_loop_ub;
  if (in1->size[1] == 1) {
    d_loop_ub = in2->size[1];
  } else {
    d_loop_ub = in1->size[1];
  }
  b_in2->size[1] = d_loop_ub;
  emxEnsureCapacity_real_T(b_in2, b_loop_ub);
  b_in3_data = b_in2->data;
  b_loop_ub = (in2->size[0] != 1);
  in4_idx_0 = (in2->size[1] != 1);
  in7_idx_0 = (in1->size[0] != 1);
  loop_ub = (in1->size[1] != 1);
  for (i1 = 0; i1 < d_loop_ub; i1++) {
    for (i2 = 0; i2 < c_loop_ub; i2++) {
      b_in3_data[i2 + b_in2->size[0] * i1] =
          in2_data[i2 * b_loop_ub + in2->size[0] * (i1 * in4_idx_0)] -
          in1_data[i2 * in7_idx_0 + in1->size[0] * (i1 * loop_ub)];
    }
  }
  b_loop_ub = in1->size[0] * in1->size[1];
  in1->size[0] = c_loop_ub;
  in1->size[1] = d_loop_ub;
  emxEnsureCapacity_real_T(in1, b_loop_ub);
  in1_data = in1->data;
  for (i1 = 0; i1 < d_loop_ub; i1++) {
    for (i2 = 0; i2 < c_loop_ub; i2++) {
      in1_data[i2 + in1->size[0] * i1] = b_in3_data[i2 + b_in2->size[0] * i1];
    }
  }
  emxFree_real_T(&b_in2);
}

static void binary_expand_op_5(emxArray_real_T *in1, const emxArray_real_T *in2,
                               int in3, int in4, const emxArray_real_T *in5,
                               const emxArray_real_T *in6)
{
  emxArray_real_T *b_in5;
  const double *in2_data;
  const double *in5_data;
  const double *in6_data;
  double *b_in5_data;
  double *in1_data;
  int b_loop_ub;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int i;
  int i1;
  int i2;
  int loop_ub;
  int stride_1_1;
  in6_data = in6->data;
  in5_data = in5->data;
  in2_data = in2->data;
  emxInit_real_T(&b_in5, 2);
  loop_ub = in5->size[0];
  b_loop_ub = b_in5->size[0] * b_in5->size[1];
  b_in5->size[0] = loop_ub;
  c_loop_ub = in6->size[1];
  b_in5->size[1] = c_loop_ub;
  emxEnsureCapacity_real_T(b_in5, b_loop_ub);
  b_in5_data = b_in5->data;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < c_loop_ub; i1++) {
      double d;
      d = 0.0;
      b_loop_ub = in5->size[1];
      for (i2 = 0; i2 < b_loop_ub; i2++) {
        d += in5_data[i + in5->size[0] * i2] * in6_data[i2 + in6->size[0] * i1];
      }
      b_in5_data[i + b_in5->size[0] * i1] = d;
    }
  }
  if (b_in5->size[0] == 1) {
    d_loop_ub = (in4 - in3) + 1;
  } else {
    d_loop_ub = b_in5->size[0];
  }
  b_loop_ub = in1->size[0] * in1->size[1];
  in1->size[0] = d_loop_ub;
  emxEnsureCapacity_real_T(in1, b_loop_ub);
  if (b_in5->size[1] == 1) {
    e_loop_ub = in2->size[1];
  } else {
    e_loop_ub = b_in5->size[1];
  }
  b_loop_ub = in1->size[0] * in1->size[1];
  in1->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(in1, b_loop_ub);
  in1_data = in1->data;
  b_loop_ub = (in4 - in3 != 0);
  loop_ub = (in2->size[1] != 1);
  c_loop_ub = (b_in5->size[0] != 1);
  stride_1_1 = (b_in5->size[1] != 1);
  for (i = 0; i < e_loop_ub; i++) {
    for (i1 = 0; i1 < d_loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] =
          in2_data[(in3 + i1 * b_loop_ub) + in2->size[0] * (i * loop_ub)] -
          b_in5_data[i1 * c_loop_ub + b_in5->size[0] * (i * stride_1_1)];
    }
  }
  emxFree_real_T(&b_in5);
}

static void binary_expand_op_6(emxArray_real_T *in1, const emxArray_real_T *in2)
{
  emxArray_real_T *b_in2;
  const double *in2_data;
  double *b_in2_data;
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
  emxInit_real_T(&b_in2, 2);
  if (in1->size[0] == 1) {
    loop_ub = in2->size[0];
  } else {
    loop_ub = in1->size[0];
  }
  stride_0_0 = b_in2->size[0] * b_in2->size[1];
  b_in2->size[0] = loop_ub;
  if (in1->size[1] == 1) {
    b_loop_ub = in2->size[1];
  } else {
    b_loop_ub = in1->size[1];
  }
  b_in2->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_in2, stride_0_0);
  b_in2_data = b_in2->data;
  stride_0_0 = (in2->size[0] != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_0 = (in1->size[0] != 1);
  stride_1_1 = (in1->size[1] != 1);
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      b_in2_data[i1 + b_in2->size[0] * i] =
          in2_data[i1 * stride_0_0 + in2->size[0] * (i * stride_0_1)] -
          in1_data[i1 * stride_1_0 + in1->size[0] * (i * stride_1_1)];
    }
  }
  stride_0_0 = in1->size[0] * in1->size[1];
  in1->size[0] = loop_ub;
  in1->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(in1, stride_0_0);
  in1_data = in1->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      in1_data[i1 + in1->size[0] * i] = b_in2_data[i1 + b_in2->size[0] * i];
    }
  }
  emxFree_real_T(&b_in2);
}

void Bayes_MF_BN(const emxArray_real_T *y_mf, double nHF, double target_var,
                 emxArray_real_T *MF_BN_cycle,
                 double BVAR_obj_mean_vector_data[],
                 int BVAR_obj_mean_vector_size[2],
                 emxArray_real_T *BVAR_obj_A_post,
                 emxArray_real_T *BVAR_obj_SIGMA,
                 emxArray_real_T *BVAR_obj_resid, emxArray_real_T *BVAR_obj_y,
                 emxArray_real_T *BVAR_obj_X)
{
  emxArray_real_T r1;
  emxArray_real_T *BN_cycle;
  emxArray_real_T *U_star;
  emxArray_real_T *X;
  emxArray_real_T *Xlags;
  emxArray_real_T *a__3;
  emxArray_real_T *b_result;
  emxArray_real_T *b_y_mf;
  emxArray_real_T *c_result;
  emxArray_real_T *d_result;
  emxArray_real_T *e_result;
  emxArray_real_T *f_result;
  emxArray_real_T *r;
  emxArray_real_T *result;
  emxArray_real_T *x;
  emxArray_real_T *y;
  double Y_d_data[4805];
  double b_BN_cycle_data[961];
  double covar_mat_sig2_data[31];
  double small_sig2_data[31];
  double tmp_data[30];
  double mean_hf_data[10];
  const double *y_mf_data;
  double K;
  double b_jj;
  double d;
  double *BN_cycle_data;
  double *BVAR_obj_A_post_data;
  double *X_data;
  double *Xlags_data;
  double *b_result_data;
  double *b_y_mf_data;
  double *c_result_data;
  double *result_data;
  double *varargin_2_data;
  double *y_data;
  int input_sizes[2];
  int sizes[2];
  int N;
  int Y_d_size_idx_0;
  int b_input_sizes_idx_0;
  int b_loop_ub;
  int b_nx;
  int b_sizes_idx_0;
  int c_jj;
  int c_loop_ub;
  int covar_mat_sig2_size;
  int d_jj;
  int d_loop_ub;
  int e_input_sizes_idx_0;
  int e_loop_ub;
  int i;
  int i1;
  int ii;
  int input_sizes_idx_0;
  int input_sizes_idx_1;
  int jj;
  int loop_ub;
  int nx;
  int sizes_idx_0;
  int small_sig2_size;
  unsigned char c_input_sizes_idx_0;
  signed char d_input_sizes_idx_0;
  bool b_empty_non_axis_sizes;
  bool empty_non_axis_sizes;
  y_mf_data = y_mf->data;
  /*  Benjamin Wong */
  /*  Monash University */
  /*  Feb 2020 */
  /*  Estimates a Mixed Frequency Bayesian VAR, does Multivariate Beveridge
   * Nelson Decomposition by demeaning, then */
  /*  backcasting, and then does sequential monthly updates */
  /*  If you want to impose another mean (like zero or a structural break), do
   */
  /*  this before you feed the variables into the function */
  /*  */
  /* y              vector(s) of variables */
  /* p              lags */
  /* lambda         degree of shrinkage */
  /* nHF            number of high frequency variables (stack them in order of
   */
  /*                the month, otherwise the updating does not make sense i.e.
   * X1(M1) X2(M1)...XN(M1) X1(M2)...etc) */
  /* nLF            number of low frequency variables */
  /* target_var     position of the target variable to do the decomposition */
  /*  */
  /*  stack all the high frequency variables first, then low frequency ones */
  /*  later */
  /*  */
  /*  OUTPUT */
  /*    MF_BN_cycle       Output Gap */
  /* . BVAR_obj           Stores all the objects from estimating the BVAR like
   * coefficients etc */
  /*  Preliminaries */
  N = y_mf->size[1];
  loop_ub = (int)nHF;
  sizes[1] = (int)nHF;
  if (loop_ub - 1 >= 0) {
    memset(&mean_hf_data[0], 0, (unsigned int)loop_ub * sizeof(double));
  }
  emxInit_real_T(&x, 1);
  emxInit_real_T(&b_y_mf, 2);
  for (jj = 0; jj < loop_ub; jj++) {
    b_jj = 3.0 * nHF;
    if ((nHF == 0.0) || ((nHF > 0.0) && ((double)jj + 1.0 > b_jj))) {
      b_loop_ub = 1;
      nx = 1;
      input_sizes_idx_1 = 0;
    } else {
      b_loop_ub = (int)((unsigned int)jj + 1U);
      nx = loop_ub;
      input_sizes_idx_1 = (int)b_jj;
    }
    input_sizes_idx_0 = y_mf->size[0];
    b_input_sizes_idx_0 = b_y_mf->size[0] * b_y_mf->size[1];
    b_y_mf->size[0] = y_mf->size[0];
    sizes_idx_0 = input_sizes_idx_1 - b_loop_ub;
    b_y_mf->size[1] = div_s32(sizes_idx_0, nx) + 1;
    emxEnsureCapacity_real_T(b_y_mf, b_input_sizes_idx_0);
    b_y_mf_data = b_y_mf->data;
    input_sizes_idx_1 = div_s32(sizes_idx_0, nx);
    for (i = 0; i <= input_sizes_idx_1; i++) {
      for (c_jj = 0; c_jj < input_sizes_idx_0; c_jj++) {
        b_y_mf_data[c_jj + b_y_mf->size[0] * i] =
            y_mf_data[c_jj + y_mf->size[0] * ((b_loop_ub + nx * i) - 1)];
      }
    }
    input_sizes_idx_1 = x->size[0];
    x->size[0] = y_mf->size[0] * (div_s32(sizes_idx_0, nx) + 1);
    emxEnsureCapacity_real_T(x, input_sizes_idx_1);
    y_data = x->data;
    input_sizes_idx_1 = y_mf->size[0] * (div_s32(sizes_idx_0, nx) + 1);
    for (i = 0; i < input_sizes_idx_1; i++) {
      y_data[i] = b_y_mf_data[i];
    }
    mean_hf_data[jj] = blockedSummation(x, x->size[0]) / (double)x->size[0];
  }
  d = 3.0 * nHF;
  if (d + 1.0 > y_mf->size[1]) {
    input_sizes_idx_0 = 0;
    input_sizes_idx_1 = 0;
  } else {
    input_sizes_idx_0 = (int)(d + 1.0) - 1;
    input_sizes_idx_1 = y_mf->size[1];
  }
  repmat(mean_hf_data, sizes, tmp_data, input_sizes);
  b_loop_ub = y_mf->size[0];
  b_input_sizes_idx_0 = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = y_mf->size[0];
  input_sizes_idx_1 -= input_sizes_idx_0;
  b_y_mf->size[1] = input_sizes_idx_1;
  emxEnsureCapacity_real_T(b_y_mf, b_input_sizes_idx_0);
  b_y_mf_data = b_y_mf->data;
  for (c_jj = 0; c_jj < input_sizes_idx_1; c_jj++) {
    for (i = 0; i < b_loop_ub; i++) {
      b_y_mf_data[i + b_y_mf->size[0] * c_jj] =
          y_mf_data[i + y_mf->size[0] * (input_sizes_idx_0 + c_jj)];
    }
  }
  b_mean(b_y_mf, covar_mat_sig2_data, sizes);
  BVAR_obj_mean_vector_size[0] = 1;
  BVAR_obj_mean_vector_size[1] = input_sizes[1] + sizes[1];
  input_sizes_idx_1 = input_sizes[1];
  if (input_sizes_idx_1 - 1 >= 0) {
    memcpy(&BVAR_obj_mean_vector_data[0], &tmp_data[0],
           (unsigned int)input_sizes_idx_1 * sizeof(double));
  }
  input_sizes_idx_1 = sizes[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    BVAR_obj_mean_vector_data[i + input_sizes[1]] = covar_mat_sig2_data[i];
  }
  /* demean */
  emxInit_real_T(&y, 2);
  b_repmat(BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size, y_mf->size[0],
           y);
  if ((y_mf->size[0] == y->size[0]) && (y_mf->size[1] == y->size[1])) {
    b_input_sizes_idx_0 = y_mf->size[0] * y_mf->size[1];
    input_sizes_idx_1 = y->size[0] * y->size[1];
    y->size[0] = y_mf->size[0];
    y->size[1] = y_mf->size[1];
    emxEnsureCapacity_real_T(y, input_sizes_idx_1);
    y_data = y->data;
    for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
      y_data[c_jj] = y_mf_data[c_jj] - y_data[c_jj];
    }
  } else {
    binary_expand_op_6(y, y_mf);
    y_data = y->data;
  }
  /* backcast data */
  if (y_mf->size[1] != 0) {
    b_loop_ub = y_mf->size[1];
  } else if ((y->size[0] != 0) && (y->size[1] != 0)) {
    b_loop_ub = y->size[1];
  } else {
    b_loop_ub = 0;
    if (y->size[1] > 0) {
      b_loop_ub = y->size[1];
    }
  }
  empty_non_axis_sizes = (b_loop_ub == 0);
  if (empty_non_axis_sizes || (y_mf->size[1] != 0)) {
    c_input_sizes_idx_0 = 4U;
  } else {
    c_input_sizes_idx_0 = 0U;
  }
  if (empty_non_axis_sizes || ((y->size[0] != 0) && (y->size[1] != 0))) {
    b_sizes_idx_0 = y->size[0];
  } else {
    b_sizes_idx_0 = 0;
  }
  emxInit_real_T(&result, 2);
  c_loop_ub = c_input_sizes_idx_0 + b_sizes_idx_0;
  input_sizes_idx_1 = result->size[0] * result->size[1];
  result->size[0] = c_loop_ub;
  result->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(result, input_sizes_idx_1);
  result_data = result->data;
  for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
    input_sizes_idx_1 = c_input_sizes_idx_0;
    for (i = 0; i < input_sizes_idx_1; i++) {
      result_data[i + result->size[0] * c_jj] = 0.0;
    }
    for (i = 0; i < b_sizes_idx_0; i++) {
      result_data[(i + c_input_sizes_idx_0) + result->size[0] * c_jj] =
          y_data[i + b_sizes_idx_0 * c_jj];
    }
  }
  emxInit_real_T(&b_result, 2);
  input_sizes_idx_1 = b_result->size[0] * b_result->size[1];
  b_result->size[0] = c_loop_ub;
  b_result->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_result, input_sizes_idx_1);
  b_result_data = b_result->data;
  for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
    input_sizes_idx_1 = c_input_sizes_idx_0;
    for (i = 0; i < input_sizes_idx_1; i++) {
      b_result_data[i + b_result->size[0] * c_jj] = 0.0;
    }
    for (i = 0; i < b_sizes_idx_0; i++) {
      b_result_data[(i + c_input_sizes_idx_0) + b_result->size[0] * c_jj] =
          y_data[i + b_sizes_idx_0 * c_jj];
    }
  }
  K = 4.0 * (double)y_mf->size[1];
  /* number of parameters per equation */
  /*  %% Prior on convariance matrix */
  /* This is the prior on the covariance matrix */
  covar_mat_sig2_size = y_mf->size[1];
  small_sig2_size = y_mf->size[1];
  if (N - 1 >= 0) {
    memset(&covar_mat_sig2_data[0], 0, (unsigned int)N * sizeof(double));
    memset(&small_sig2_data[0], 0, (unsigned int)N * sizeof(double));
  }
  emxInit_real_T(&a__3, 1);
  emxInit_real_T(&BN_cycle, 2);
  emxInit_real_T(&Xlags, 2);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&c_result, 2);
  emxInit_real_T(&d_result, 1);
  for (d_jj = 0; d_jj < loop_ub; d_jj++) {
    if ((nHF == 0.0) || ((nHF > 0.0) && ((double)d_jj + 1.0 > d))) {
      input_sizes_idx_0 = 0;
      sizes_idx_0 = 1;
      input_sizes_idx_1 = -1;
    } else {
      input_sizes_idx_0 = d_jj;
      sizes_idx_0 = loop_ub;
      input_sizes_idx_1 = (int)d - 1;
    }
    b_loop_ub = input_sizes_idx_1 - input_sizes_idx_0;
    b_input_sizes_idx_0 = r->size[0] * r->size[1];
    r->size[0] = div_s32(b_loop_ub, sizes_idx_0) + 1;
    r->size[1] = c_loop_ub;
    emxEnsureCapacity_real_T(r, b_input_sizes_idx_0);
    varargin_2_data = r->data;
    for (c_jj = 0; c_jj < c_loop_ub; c_jj++) {
      b_input_sizes_idx_0 = div_s32(b_loop_ub, sizes_idx_0);
      for (i = 0; i <= b_input_sizes_idx_0; i++) {
        varargin_2_data[i + r->size[0] * c_jj] =
            b_result_data[c_jj + b_result->size[0] *
                                     (input_sizes_idx_0 + sizes_idx_0 * i)];
      }
    }
    nx = r->size[0] * r->size[1];
    r1 = *r;
    b_nx = nx;
    r1.size = &b_nx;
    r1.numDimensions = 1;
    olsvar(&r1, x, a__3, BN_cycle, Xlags);
    Xlags_data = Xlags->data;
    for (ii = 0; ii < 3; ii++) {
      sizes_idx_0 = Xlags->size[0] - ii;
      if (sizes_idx_0 < 1) {
        sizes_idx_0 = 0;
      }
      if (ii + 13 > nx) {
        input_sizes_idx_1 = -12;
        Y_d_size_idx_0 = 0;
        input_sizes_idx_0 = 0;
      } else {
        input_sizes_idx_1 = ii;
        Y_d_size_idx_0 = ii + 12;
        input_sizes_idx_0 = nx;
      }
      e_loop_ub = Xlags->size[1];
      b_loop_ub = b_y_mf->size[0] * b_y_mf->size[1];
      b_y_mf->size[0] = Xlags->size[1];
      b_y_mf->size[1] = Xlags->size[1];
      emxEnsureCapacity_real_T(b_y_mf, b_loop_ub);
      b_y_mf_data = b_y_mf->data;
      for (c_jj = 0; c_jj < e_loop_ub; c_jj++) {
        for (i = 0; i < e_loop_ub; i++) {
          b_jj = 0.0;
          for (jj = 0; jj < sizes_idx_0; jj++) {
            b_jj += Xlags_data[jj + Xlags->size[0] * i] *
                    Xlags_data[jj + Xlags->size[0] * c_jj];
          }
          b_y_mf_data[i + b_y_mf->size[0] * c_jj] = b_jj;
        }
      }
      inv(b_y_mf, c_result);
      c_result_data = c_result->data;
      if (input_sizes_idx_0 - Y_d_size_idx_0 == sizes_idx_0) {
        b_input_sizes_idx_0 = c_result->size[0];
        input_sizes_idx_0 = c_result->size[1];
        b_loop_ub = b_y_mf->size[0] * b_y_mf->size[1];
        b_y_mf->size[0] = c_result->size[0];
        b_y_mf->size[1] = sizes_idx_0;
        emxEnsureCapacity_real_T(b_y_mf, b_loop_ub);
        b_y_mf_data = b_y_mf->data;
        for (jj = 0; jj < sizes_idx_0; jj++) {
          for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
            b_y_mf_data[c_jj + b_y_mf->size[0] * jj] = 0.0;
          }
          for (c_jj = 0; c_jj < input_sizes_idx_0; c_jj++) {
            b_jj = Xlags_data[jj + Xlags->size[0] * c_jj];
            for (i = 0; i < b_input_sizes_idx_0; i++) {
              b_y_mf_data[i + b_y_mf->size[0] * jj] +=
                  c_result_data[i + c_result->size[0] * c_jj] * b_jj;
            }
          }
        }
        b_loop_ub = d_result->size[0];
        d_result->size[0] = c_result->size[0];
        emxEnsureCapacity_real_T(d_result, b_loop_ub);
        BN_cycle_data = d_result->data;
        for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
          BN_cycle_data[c_jj] = 0.0;
        }
        for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
          b_jj = varargin_2_data[(input_sizes_idx_1 + c_jj) + 12];
          for (i = 0; i < b_input_sizes_idx_0; i++) {
            BN_cycle_data[i] += b_y_mf_data[i + b_y_mf->size[0] * c_jj] * b_jj;
          }
        }
        b_loop_ub = x->size[0];
        x->size[0] = sizes_idx_0;
        emxEnsureCapacity_real_T(x, b_loop_ub);
        y_data = x->data;
        for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
          b_jj = 0.0;
          for (i = 0; i < e_loop_ub; i++) {
            b_jj += Xlags_data[c_jj + Xlags->size[0] * i] * BN_cycle_data[i];
          }
          y_data[c_jj] = varargin_2_data[Y_d_size_idx_0 + c_jj] - b_jj;
        }
        covar_mat_sig2_data[ii * (int)nHF + d_jj] = var(x);
      } else {
        binary_expand_op_1(covar_mat_sig2_data, ii, nHF, d_jj, r,
                           Y_d_size_idx_0 - 12, input_sizes_idx_0 - 1, Xlags,
                           sizes_idx_0 - 1, c_result, sizes_idx_0 - 1,
                           input_sizes_idx_1);
      }
    }
  }
  emxFree_real_T(&r);
  if (nHF < 1.0) {
    input_sizes_idx_1 = 0;
  } else {
    input_sizes_idx_1 = (int)nHF;
  }
  if (input_sizes_idx_1 - 1 >= 0) {
    memcpy(&mean_hf_data[0], &covar_mat_sig2_data[0],
           (unsigned int)input_sizes_idx_1 * sizeof(double));
  }
  c_repmat(mean_hf_data, input_sizes_idx_1, tmp_data);
  if (d < 1.0) {
    input_sizes_idx_1 = 0;
  } else {
    input_sizes_idx_1 = (int)d;
  }
  if (input_sizes_idx_1 - 1 >= 0) {
    memcpy(&small_sig2_data[0], &tmp_data[0],
           (unsigned int)input_sizes_idx_1 * sizeof(double));
  }
  b_input_sizes_idx_0 = y_mf->size[1] + (int)(1.0 - (d + 1.0));
  if (b_input_sizes_idx_0 - 1 >= 0) {
    d_loop_ub = c_loop_ub;
  }
  for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
    b_jj = (d + 1.0) + (double)c_jj;
    input_sizes_idx_1 = d_result->size[0];
    d_result->size[0] = c_loop_ub;
    emxEnsureCapacity_real_T(d_result, input_sizes_idx_1);
    BN_cycle_data = d_result->data;
    for (i = 0; i < d_loop_ub; i++) {
      BN_cycle_data[i] = b_result_data[i + b_result->size[0] * ((int)b_jj - 1)];
    }
    covar_mat_sig2_data[(int)b_jj - 1] =
        b_olsvar(d_result, x, a__3, BN_cycle, Xlags);
    small_sig2_data[(int)b_jj - 1] = covar_mat_sig2_data[(int)b_jj - 1];
  }
  emxFree_real_T(&d_result);
  emxFree_real_T(&x);
  emxFree_real_T(&a__3);
  /* Create Data Matrices */
  if (b_result->size[0] < 5) {
    i1 = 0;
    d_loop_ub = 0;
  } else {
    i1 = 4;
    d_loop_ub = c_loop_ub;
  }
  /* Cut Away first p lags (the backcasted stuff) */
  emxInit_real_T(&X, 2);
  X_data = X->data;
  X->size[0] = 0;
  X->size[1] = 0;
  e_loop_ub = b_result->size[1];
  for (jj = 0; jj < 4; jj++) {
    b_loop_ub = (b_result->size[0] - jj) - 1;
    if (4 - jj > b_loop_ub) {
      input_sizes_idx_0 = 0;
      b_loop_ub = 0;
    } else {
      input_sizes_idx_0 = 3 - jj;
    }
    empty_non_axis_sizes = ((X->size[0] != 0) && (X->size[1] != 0));
    if (empty_non_axis_sizes) {
      input_sizes_idx_1 = X->size[0];
    } else {
      b_input_sizes_idx_0 = b_loop_ub - input_sizes_idx_0;
      if ((b_input_sizes_idx_0 != 0) && (b_result->size[1] != 0)) {
        input_sizes_idx_1 = b_input_sizes_idx_0;
      } else {
        input_sizes_idx_1 = X->size[0];
        if (b_input_sizes_idx_0 > X->size[0]) {
          input_sizes_idx_1 = b_input_sizes_idx_0;
        }
      }
    }
    b_empty_non_axis_sizes = (input_sizes_idx_1 == 0);
    if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
      nx = X->size[1];
    } else {
      nx = 0;
    }
    if (b_empty_non_axis_sizes ||
        ((b_loop_ub - input_sizes_idx_0 != 0) && (b_result->size[1] != 0))) {
      sizes[1] = e_loop_ub;
    } else {
      sizes[1] = 0;
    }
    b_loop_ub -= input_sizes_idx_0;
    b_input_sizes_idx_0 = c_result->size[0] * c_result->size[1];
    c_result->size[0] = b_loop_ub;
    c_result->size[1] = e_loop_ub;
    emxEnsureCapacity_real_T(c_result, b_input_sizes_idx_0);
    c_result_data = c_result->data;
    for (c_jj = 0; c_jj < e_loop_ub; c_jj++) {
      for (i = 0; i < b_loop_ub; i++) {
        c_result_data[i + c_result->size[0] * c_jj] =
            b_result_data[(input_sizes_idx_0 + i) + b_result->size[0] * c_jj];
      }
    }
    b_input_sizes_idx_0 = b_y_mf->size[0] * b_y_mf->size[1];
    b_y_mf->size[0] = input_sizes_idx_1;
    input_sizes_idx_0 = nx + sizes[1];
    b_y_mf->size[1] = input_sizes_idx_0;
    emxEnsureCapacity_real_T(b_y_mf, b_input_sizes_idx_0);
    b_y_mf_data = b_y_mf->data;
    for (c_jj = 0; c_jj < nx; c_jj++) {
      for (i = 0; i < input_sizes_idx_1; i++) {
        b_y_mf_data[i + b_y_mf->size[0] * c_jj] =
            X_data[i + input_sizes_idx_1 * c_jj];
      }
    }
    b_loop_ub = sizes[1];
    for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
      for (i = 0; i < input_sizes_idx_1; i++) {
        b_y_mf_data[i + b_y_mf->size[0] * (c_jj + nx)] =
            c_result_data[i + input_sizes_idx_1 * c_jj];
      }
    }
    input_sizes_idx_1 = X->size[0] * X->size[1];
    X->size[0] = b_y_mf->size[0];
    X->size[1] = input_sizes_idx_0;
    emxEnsureCapacity_real_T(X, input_sizes_idx_1);
    X_data = X->data;
    input_sizes_idx_1 = b_y_mf->size[0] * b_y_mf->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      X_data[i] = b_y_mf_data[i];
    }
  }
  /*  Set up dummy observations */
  b_sqrt(covar_mat_sig2_data, &covar_mat_sig2_size);
  emxReserve_real_T(BN_cycle);
  BN_cycle_data = BN_cycle->data;
  diag(covar_mat_sig2_data, covar_mat_sig2_size, BN_cycle->data,
       BN_cycle->size);
  empty_non_axis_sizes = ((y_mf->size[1] << 2 != 0) && (y_mf->size[1] != 0));
  if (empty_non_axis_sizes) {
    sizes_idx_0 = y_mf->size[1];
  } else if ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0)) {
    sizes_idx_0 = BN_cycle->size[1];
  } else {
    sizes_idx_0 = y_mf->size[1];
    if (BN_cycle->size[1] > y_mf->size[1]) {
      sizes_idx_0 = BN_cycle->size[1];
    }
  }
  b_empty_non_axis_sizes = (sizes_idx_0 == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    b_input_sizes_idx_0 = y_mf->size[1] << 2;
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes ||
      ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0))) {
    b_sizes_idx_0 = BN_cycle->size[0];
  } else {
    b_sizes_idx_0 = 0;
  }
  Y_d_size_idx_0 = b_input_sizes_idx_0 + b_sizes_idx_0;
  for (i = 0; i < sizes_idx_0; i++) {
    for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
      Y_d_data[c_jj + Y_d_size_idx_0 * i] = 0.0;
    }
    for (c_jj = 0; c_jj < b_sizes_idx_0; c_jj++) {
      Y_d_data[(c_jj + b_input_sizes_idx_0) + Y_d_size_idx_0 * i] =
          BN_cycle_data[c_jj + b_sizes_idx_0 * i];
    }
  }
  sizes[0] = N;
  for (jj = 0; jj < 4; jj++) {
    b_jj = (((double)jj + 1.0) - 1.0) * (double)N + 1.0;
    d = ((double)jj + 1.0) * (double)N;
    if (b_jj > d) {
      input_sizes_idx_0 = 0;
      input_sizes_idx_1 = 0;
    } else {
      input_sizes_idx_0 = (int)b_jj - 1;
      input_sizes_idx_1 = (int)d;
    }
    covar_mat_sig2_size = N;
    if (N - 1 >= 0) {
      memcpy(&covar_mat_sig2_data[0], &small_sig2_data[0],
             (unsigned int)N * sizeof(double));
    }
    b_sqrt(covar_mat_sig2_data, &covar_mat_sig2_size);
    if (y_mf->size[1] == 1) {
      b_loop_ub = N;
    } else {
      b_loop_ub = y_mf->size[1];
    }
    if ((N == y_mf->size[1]) && (b_loop_ub == covar_mat_sig2_size)) {
      double b_tmp_data[31];
      for (c_jj = 0; c_jj < N; c_jj++) {
        b_tmp_data[c_jj] = 0.0 * covar_mat_sig2_data[c_jj];
      }
      emxReserve_real_T(BN_cycle);
      BN_cycle_data = BN_cycle->data;
      diag(b_tmp_data, N, BN_cycle->data, BN_cycle->size);
    } else {
      binary_expand_op_2(BN_cycle, y_mf, sizes, covar_mat_sig2_data,
                         &covar_mat_sig2_size);
      BN_cycle_data = BN_cycle->data;
    }
    b_loop_ub = BN_cycle->size[0] * BN_cycle->size[1];
    for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
      b_BN_cycle_data[c_jj] = BN_cycle_data[c_jj] / 0.06;
    }
    e_input_sizes_idx_0 = input_sizes_idx_1 - input_sizes_idx_0;
    for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
      for (i = 0; i < e_input_sizes_idx_0; i++) {
        Y_d_data[(input_sizes_idx_0 + i) + Y_d_size_idx_0 * c_jj] =
            b_BN_cycle_data[i + e_input_sizes_idx_0 * c_jj];
      }
    }
  }
  b_sqrt(small_sig2_data, &small_sig2_size);
  for (i = 0; i < small_sig2_size; i++) {
    small_sig2_data[i] /= 0.06;
  }
  emxReserve_real_T(BN_cycle);
  BN_cycle_data = BN_cycle->data;
  diag(small_sig2_data, small_sig2_size, BN_cycle->data, BN_cycle->size);
  sizes[0] = BN_cycle->size[0];
  sizes[1] = BN_cycle->size[1];
  input_sizes_idx_1 = BN_cycle->size[0] * BN_cycle->size[1] - 1;
  for (i = 0; i <= input_sizes_idx_1; i++) {
    b_BN_cycle_data[i] = BN_cycle_data[i];
  }
  kron(b_BN_cycle_data, sizes, BN_cycle);
  BN_cycle_data = BN_cycle->data;
  empty_non_axis_sizes = ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0));
  if (empty_non_axis_sizes) {
    nx = BN_cycle->size[1];
  } else if ((y_mf->size[1] != 0) && (K != 0.0)) {
    nx = (int)K;
  } else {
    nx = BN_cycle->size[1];
    if ((int)K > BN_cycle->size[1]) {
      nx = (int)K;
    }
  }
  b_empty_non_axis_sizes = (nx == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    d_input_sizes_idx_0 = (signed char)BN_cycle->size[0];
  } else {
    d_input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes || ((y_mf->size[1] != 0) && (K != 0.0))) {
    b_sizes_idx_0 = y_mf->size[1];
  } else {
    b_sizes_idx_0 = 0;
  }
  input_sizes_idx_1 = d_input_sizes_idx_0 + b_sizes_idx_0;
  b_input_sizes_idx_0 = c_result->size[0] * c_result->size[1];
  c_result->size[0] = input_sizes_idx_1;
  c_result->size[1] = nx;
  emxEnsureCapacity_real_T(c_result, b_input_sizes_idx_0);
  c_result_data = c_result->data;
  for (i = 0; i < nx; i++) {
    b_loop_ub = d_input_sizes_idx_0;
    for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
      c_result_data[c_jj + c_result->size[0] * i] =
          BN_cycle_data[c_jj + d_input_sizes_idx_0 * i];
    }
    for (c_jj = 0; c_jj < b_sizes_idx_0; c_jj++) {
      c_result_data[(c_jj + d_input_sizes_idx_0) + c_result->size[0] * i] = 0.0;
    }
  }
  /*  Do Least Squares to get posterior */
  emxInit_real_T(&e_result, 2);
  loop_ub = d_loop_ub - i1;
  empty_non_axis_sizes = ((loop_ub != 0) && (b_result->size[1] != 0));
  if (empty_non_axis_sizes) {
    b_loop_ub = b_result->size[1];
  } else if ((Y_d_size_idx_0 != 0) && (sizes_idx_0 != 0)) {
    b_loop_ub = sizes_idx_0;
  } else {
    b_loop_ub = b_result->size[1];
    if (sizes_idx_0 > b_result->size[1]) {
      b_loop_ub = sizes_idx_0;
    }
  }
  b_empty_non_axis_sizes = (b_loop_ub == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes_idx_0 = d_loop_ub - i1;
  } else {
    input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes || ((Y_d_size_idx_0 != 0) && (sizes_idx_0 != 0))) {
    sizes[0] = Y_d_size_idx_0;
  } else {
    sizes[0] = 0;
  }
  b_input_sizes_idx_0 = y->size[0] * y->size[1];
  y->size[0] = loop_ub;
  y->size[1] = b_result->size[1];
  emxEnsureCapacity_real_T(y, b_input_sizes_idx_0);
  y_data = y->data;
  for (c_jj = 0; c_jj < e_loop_ub; c_jj++) {
    for (i = 0; i < loop_ub; i++) {
      y_data[i + y->size[0] * c_jj] =
          result_data[(i1 + i) + result->size[0] * c_jj];
    }
  }
  sizes_idx_0 = sizes[0];
  b_input_sizes_idx_0 = e_result->size[0] * e_result->size[1];
  e_result->size[0] = input_sizes_idx_0 + sizes[0];
  e_result->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(e_result, b_input_sizes_idx_0);
  Xlags_data = e_result->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (c_jj = 0; c_jj < input_sizes_idx_0; c_jj++) {
      Xlags_data[c_jj + e_result->size[0] * i] =
          y_data[c_jj + input_sizes_idx_0 * i];
    }
    for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
      Xlags_data[(c_jj + input_sizes_idx_0) + e_result->size[0] * i] =
          Y_d_data[c_jj + sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&y);
  emxInit_real_T(&f_result, 2);
  empty_non_axis_sizes = ((X->size[0] != 0) && (X->size[1] != 0));
  if (empty_non_axis_sizes) {
    e_loop_ub = X->size[1];
  } else if (((unsigned char)input_sizes_idx_1 != 0) && (nx != 0)) {
    e_loop_ub = c_result->size[1];
  } else {
    e_loop_ub = X->size[1];
    if (c_result->size[1] > X->size[1]) {
      e_loop_ub = c_result->size[1];
    }
  }
  b_empty_non_axis_sizes = (e_loop_ub == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes[0] = X->size[0];
  } else {
    input_sizes[0] = 0;
  }
  if (b_empty_non_axis_sizes ||
      (((unsigned char)input_sizes_idx_1 != 0) && (nx != 0))) {
    sizes[0] = input_sizes_idx_1;
  } else {
    sizes[0] = 0;
  }
  e_input_sizes_idx_0 = input_sizes[0];
  b_input_sizes_idx_0 = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = input_sizes_idx_1;
  b_y_mf->size[1] = nx;
  emxEnsureCapacity_real_T(b_y_mf, b_input_sizes_idx_0);
  b_y_mf_data = b_y_mf->data;
  for (i = 0; i < nx; i++) {
    b_input_sizes_idx_0 = d_input_sizes_idx_0;
    for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
      b_y_mf_data[c_jj + b_y_mf->size[0] * i] =
          BN_cycle_data[c_jj + d_input_sizes_idx_0 * i];
    }
    for (c_jj = 0; c_jj < b_sizes_idx_0; c_jj++) {
      b_y_mf_data[(c_jj + d_input_sizes_idx_0) + b_y_mf->size[0] * i] = 0.0;
    }
  }
  b_sizes_idx_0 = sizes[0];
  nx = input_sizes[0] + sizes[0];
  input_sizes_idx_1 = f_result->size[0] * f_result->size[1];
  f_result->size[0] = nx;
  f_result->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(f_result, input_sizes_idx_1);
  y_data = f_result->data;
  for (jj = 0; jj < e_loop_ub; jj++) {
    for (c_jj = 0; c_jj < e_input_sizes_idx_0; c_jj++) {
      y_data[c_jj + f_result->size[0] * jj] =
          X_data[c_jj + e_input_sizes_idx_0 * jj];
    }
    for (c_jj = 0; c_jj < b_sizes_idx_0; c_jj++) {
      y_data[(c_jj + e_input_sizes_idx_0) + f_result->size[0] * jj] =
          b_y_mf_data[c_jj + b_sizes_idx_0 * jj];
    }
  }
  /* Get VAR coefficients */
  sizes_idx_0 = f_result->size[1];
  b_input_sizes_idx_0 = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = f_result->size[1];
  b_loop_ub = e_result->size[1];
  BN_cycle->size[1] = e_result->size[1];
  emxEnsureCapacity_real_T(BN_cycle, b_input_sizes_idx_0);
  BN_cycle_data = BN_cycle->data;
  b_input_sizes_idx_0 = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = f_result->size[1];
  b_y_mf->size[1] = f_result->size[1];
  emxEnsureCapacity_real_T(b_y_mf, b_input_sizes_idx_0);
  b_y_mf_data = b_y_mf->data;
  for (jj = 0; jj < sizes_idx_0; jj++) {
    for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
      b_jj = 0.0;
      for (i = 0; i < nx; i++) {
        b_jj += y_data[i + f_result->size[0] * jj] *
                Xlags_data[i + e_result->size[0] * c_jj];
      }
      BN_cycle_data[jj + BN_cycle->size[0] * c_jj] = b_jj;
    }
    for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
      b_jj = 0.0;
      for (i = 0; i < nx; i++) {
        b_jj += y_data[i + f_result->size[0] * c_jj] *
                y_data[i + f_result->size[0] * jj];
      }
      b_y_mf_data[c_jj + b_y_mf->size[0] * jj] = b_jj;
    }
  }
  emxFree_real_T(&f_result);
  b_mldivide(b_y_mf, BN_cycle);
  BN_cycle_data = BN_cycle->data;
  b_input_sizes_idx_0 = BVAR_obj_A_post->size[0] * BVAR_obj_A_post->size[1];
  BVAR_obj_A_post->size[0] = BN_cycle->size[0];
  input_sizes_idx_0 = BN_cycle->size[1];
  BVAR_obj_A_post->size[1] = BN_cycle->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_A_post, b_input_sizes_idx_0);
  BVAR_obj_A_post_data = BVAR_obj_A_post->data;
  b_loop_ub = BN_cycle->size[0] * BN_cycle->size[1];
  for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
    BVAR_obj_A_post_data[c_jj] = BN_cycle_data[c_jj];
  }
  /* Get BVAR residuals and calcuate posterior covariance matrix */
  if ((loop_ub == X->size[0]) &&
      (result->size[1] == BVAR_obj_A_post->size[1])) {
    input_sizes_idx_1 = X->size[0];
    b_input_sizes_idx_0 = BVAR_obj_resid->size[0] * BVAR_obj_resid->size[1];
    BVAR_obj_resid->size[0] = X->size[0];
    BVAR_obj_resid->size[1] = BN_cycle->size[1];
    emxEnsureCapacity_real_T(BVAR_obj_resid, b_input_sizes_idx_0);
    y_data = BVAR_obj_resid->data;
    for (c_jj = 0; c_jj < input_sizes_idx_1; c_jj++) {
      for (i = 0; i < input_sizes_idx_0; i++) {
        b_jj = 0.0;
        b_loop_ub = X->size[1];
        for (jj = 0; jj < b_loop_ub; jj++) {
          b_jj += X_data[c_jj + X->size[0] * jj] *
                  BVAR_obj_A_post_data[jj + BVAR_obj_A_post->size[0] * i];
        }
        y_data[c_jj + BVAR_obj_resid->size[0] * i] =
            result_data[(i1 + c_jj) + result->size[0] * i] - b_jj;
      }
    }
  } else {
    binary_expand_op_5(BVAR_obj_resid, result, i1, d_loop_ub - 1, X,
                       BVAR_obj_A_post);
  }
  emxInit_real_T(&U_star, 2);
  if ((e_result->size[0] == nx) &&
      (e_result->size[1] == BVAR_obj_A_post->size[1])) {
    input_sizes_idx_1 = b_y_mf->size[0] * b_y_mf->size[1];
    b_y_mf->size[0] = nx;
    b_y_mf->size[1] = e_loop_ub;
    emxEnsureCapacity_real_T(b_y_mf, input_sizes_idx_1);
    b_y_mf_data = b_y_mf->data;
    for (i = 0; i < e_loop_ub; i++) {
      for (c_jj = 0; c_jj < e_input_sizes_idx_0; c_jj++) {
        b_y_mf_data[c_jj + b_y_mf->size[0] * i] =
            X_data[c_jj + e_input_sizes_idx_0 * i];
      }
      for (c_jj = 0; c_jj < b_sizes_idx_0; c_jj++) {
        b_y_mf_data[(c_jj + e_input_sizes_idx_0) + b_y_mf->size[0] * i] =
            c_result_data[c_jj + b_sizes_idx_0 * i];
      }
    }
    input_sizes_idx_1 = U_star->size[0] * U_star->size[1];
    U_star->size[0] = nx;
    b_input_sizes_idx_0 = BVAR_obj_A_post->size[1];
    U_star->size[1] = BVAR_obj_A_post->size[1];
    emxEnsureCapacity_real_T(U_star, input_sizes_idx_1);
    BN_cycle_data = U_star->data;
    for (i = 0; i < nx; i++) {
      for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
        b_jj = 0.0;
        for (jj = 0; jj < sizes_idx_0; jj++) {
          b_jj += b_y_mf_data[i + b_y_mf->size[0] * jj] *
                  BVAR_obj_A_post_data[jj + BVAR_obj_A_post->size[0] * c_jj];
        }
        BN_cycle_data[i + U_star->size[0] * c_jj] =
            Xlags_data[i + e_result->size[0] * c_jj] - b_jj;
      }
    }
  } else {
    binary_expand_op_4(U_star, e_result, X, input_sizes, e_loop_ub, c_result,
                       sizes, BVAR_obj_A_post);
    BN_cycle_data = U_star->data;
  }
  b_input_sizes_idx_0 = e_result->size[0] - BVAR_obj_A_post->size[0];
  input_sizes_idx_0 = U_star->size[1];
  input_sizes_idx_1 = BVAR_obj_SIGMA->size[0] * BVAR_obj_SIGMA->size[1];
  BVAR_obj_SIGMA->size[0] = U_star->size[1];
  BVAR_obj_SIGMA->size[1] = U_star->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_SIGMA, input_sizes_idx_1);
  y_data = BVAR_obj_SIGMA->data;
  for (i = 0; i < input_sizes_idx_0; i++) {
    for (c_jj = 0; c_jj < input_sizes_idx_0; c_jj++) {
      b_jj = 0.0;
      input_sizes_idx_1 = U_star->size[0];
      for (jj = 0; jj < input_sizes_idx_1; jj++) {
        b_jj += BN_cycle_data[jj + U_star->size[0] * i] *
                BN_cycle_data[jj + U_star->size[0] * c_jj];
      }
      y_data[i + BVAR_obj_SIGMA->size[0] * c_jj] =
          b_jj / (double)b_input_sizes_idx_0;
    }
  }
  emxFree_real_T(&U_star);
  /*  Pack BVAR estimates here so we can do conditional forecast/scenario etc */
  input_sizes_idx_1 = BVAR_obj_y->size[0] * BVAR_obj_y->size[1];
  BVAR_obj_y->size[0] = c_loop_ub;
  BVAR_obj_y->size[1] = b_result->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_y, input_sizes_idx_1);
  y_data = BVAR_obj_y->data;
  input_sizes_idx_1 = b_result->size[0] * b_result->size[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    y_data[i] = b_result_data[i];
  }
  emxFree_real_T(&b_result);
  input_sizes_idx_1 = BVAR_obj_X->size[0] * BVAR_obj_X->size[1];
  BVAR_obj_X->size[0] = X->size[0];
  Y_d_size_idx_0 = X->size[1];
  BVAR_obj_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_X, input_sizes_idx_1);
  y_data = BVAR_obj_X->data;
  input_sizes_idx_1 = X->size[0] * X->size[1];
  for (c_jj = 0; c_jj < input_sizes_idx_1; c_jj++) {
    y_data[c_jj] = X_data[c_jj];
  }
  /*  BN Decomposition Starts here */
  /* Add current period in to incoporate current information set to do BN
   * decomposition */
  if (X->size[0] < 2) {
    e_loop_ub = 0;
    input_sizes_idx_0 = 0;
  } else {
    e_loop_ub = 1;
    input_sizes_idx_0 = X->size[0];
  }
  b_loop_ub = X->size[1] - y_mf->size[1];
  if (b_loop_ub < 1) {
    b_loop_ub = 0;
  }
  emxInit_real_T(&BVAR_obj_SIGMA, 2);
  input_sizes_idx_1 = BVAR_obj_SIGMA->size[0] * BVAR_obj_SIGMA->size[1];
  BVAR_obj_SIGMA->size[0] = 1;
  covar_mat_sig2_size = result->size[1] + b_loop_ub;
  BVAR_obj_SIGMA->size[1] = covar_mat_sig2_size;
  emxEnsureCapacity_real_T(BVAR_obj_SIGMA, input_sizes_idx_1);
  varargin_2_data = BVAR_obj_SIGMA->data;
  b_input_sizes_idx_0 = result->size[1];
  for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
    varargin_2_data[c_jj] =
        result_data[((i1 + loop_ub) + result->size[0] * c_jj) - 1];
  }
  for (i = 0; i < b_loop_ub; i++) {
    varargin_2_data[i + result->size[1]] =
        X_data[(X->size[0] + X->size[0] * i) - 1];
  }
  nx = input_sizes_idx_0 - e_loop_ub;
  empty_non_axis_sizes = ((nx != 0) && (X->size[1] != 0));
  if (empty_non_axis_sizes) {
    covar_mat_sig2_size = X->size[1];
  } else if (BVAR_obj_SIGMA->size[1] == 0) {
    covar_mat_sig2_size = X->size[1];
  }
  b_empty_non_axis_sizes = (covar_mat_sig2_size == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    e_input_sizes_idx_0 = input_sizes_idx_0 - e_loop_ub;
  } else {
    e_input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes || (BVAR_obj_SIGMA->size[1] != 0)) {
    b_sizes_idx_0 = 1;
  } else {
    b_sizes_idx_0 = 0;
  }
  eye((double)y_mf->size[1] * 3.0, BN_cycle);
  BN_cycle_data = BN_cycle->data;
  empty_non_axis_sizes = ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0));
  if (empty_non_axis_sizes) {
    input_sizes_idx_0 = BN_cycle->size[0];
  } else {
    input_sizes_idx_1 = y_mf->size[1] * 3;
    if ((input_sizes_idx_1 != 0) && (y_mf->size[1] != 0)) {
      input_sizes_idx_0 = input_sizes_idx_1;
    } else {
      input_sizes_idx_0 = BN_cycle->size[0];
      if (input_sizes_idx_1 > BN_cycle->size[0]) {
        input_sizes_idx_0 = input_sizes_idx_1;
      }
    }
  }
  b_empty_non_axis_sizes = (input_sizes_idx_0 == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes_idx_1 = BN_cycle->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (b_empty_non_axis_sizes ||
      ((y_mf->size[1] * 3 != 0) && (y_mf->size[1] != 0))) {
    sizes[1] = y_mf->size[1];
  } else {
    sizes[1] = 0;
  }
  b_input_sizes_idx_0 = result->size[0] * result->size[1];
  result->size[0] = input_sizes_idx_0;
  sizes_idx_0 = input_sizes_idx_1 + sizes[1];
  result->size[1] = sizes_idx_0;
  emxEnsureCapacity_real_T(result, b_input_sizes_idx_0);
  result_data = result->data;
  for (c_jj = 0; c_jj < input_sizes_idx_1; c_jj++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      result_data[i + result->size[0] * c_jj] =
          BN_cycle_data[i + input_sizes_idx_0 * c_jj];
    }
  }
  b_loop_ub = sizes[1];
  for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      result_data[i + result->size[0] * (c_jj + input_sizes_idx_1)] = 0.0;
    }
  }
  b_loop_ub = BVAR_obj_A_post->size[1];
  b_input_sizes_idx_0 = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = BVAR_obj_A_post->size[1];
  input_sizes_idx_1 = BVAR_obj_A_post->size[0];
  BN_cycle->size[1] = BVAR_obj_A_post->size[0];
  emxEnsureCapacity_real_T(BN_cycle, b_input_sizes_idx_0);
  BN_cycle_data = BN_cycle->data;
  for (c_jj = 0; c_jj < input_sizes_idx_1; c_jj++) {
    for (i = 0; i < b_loop_ub; i++) {
      BN_cycle_data[i + BN_cycle->size[0] * c_jj] =
          BVAR_obj_A_post_data[c_jj + BVAR_obj_A_post->size[0] * i];
    }
  }
  empty_non_axis_sizes = ((BN_cycle->size[0] != 0) && (BN_cycle->size[1] != 0));
  if (empty_non_axis_sizes) {
    b_loop_ub = BVAR_obj_A_post->size[0];
  } else if ((result->size[0] != 0) && (result->size[1] != 0)) {
    b_loop_ub = sizes_idx_0;
  } else {
    b_loop_ub = BVAR_obj_A_post->size[0];
    if (result->size[1] > BVAR_obj_A_post->size[0]) {
      b_loop_ub = sizes_idx_0;
    }
  }
  b_empty_non_axis_sizes = (b_loop_ub == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    d_input_sizes_idx_0 = (signed char)BN_cycle->size[0];
  } else {
    d_input_sizes_idx_0 = 0;
  }
  if (b_empty_non_axis_sizes ||
      ((result->size[0] != 0) && (result->size[1] != 0))) {
    sizes[0] = result->size[0];
  } else {
    sizes[0] = 0;
  }
  sizes_idx_0 = sizes[0];
  input_sizes_idx_1 = e_result->size[0] * e_result->size[1];
  e_result->size[0] = d_input_sizes_idx_0 + sizes[0];
  e_result->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(e_result, input_sizes_idx_1);
  Xlags_data = e_result->data;
  for (i = 0; i < b_loop_ub; i++) {
    b_input_sizes_idx_0 = d_input_sizes_idx_0;
    for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
      Xlags_data[c_jj + e_result->size[0] * i] =
          BN_cycle_data[c_jj + d_input_sizes_idx_0 * i];
    }
    for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
      Xlags_data[(c_jj + d_input_sizes_idx_0) + e_result->size[0] * i] =
          result_data[c_jj + sizes_idx_0 * i];
    }
  }
  eye(K, c_result);
  c_result_data = c_result->data;
  eye(K, BN_cycle);
  if ((c_result->size[0] == e_result->size[0]) &&
      (c_result->size[1] == e_result->size[1])) {
    emxInit_real_T(&BVAR_obj_resid, 2);
    input_sizes_idx_1 = BVAR_obj_resid->size[0] * BVAR_obj_resid->size[1];
    BVAR_obj_resid->size[0] = c_result->size[0];
    BVAR_obj_resid->size[1] = c_result->size[1];
    emxEnsureCapacity_real_T(BVAR_obj_resid, input_sizes_idx_1);
    y_data = BVAR_obj_resid->data;
    input_sizes_idx_1 = c_result->size[0] * c_result->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      y_data[i] = c_result_data[i] - Xlags_data[i];
    }
    b_mldivide(BVAR_obj_resid, BN_cycle);
    BN_cycle_data = BN_cycle->data;
    emxFree_real_T(&BVAR_obj_resid);
  } else {
    binary_expand_op_3(c_result, e_result, BN_cycle);
    BN_cycle_data = BN_cycle->data;
  }
  input_sizes_idx_0 = e_result->size[0];
  input_sizes_idx_1 = result->size[0] * result->size[1];
  result->size[0] = e_result->size[0];
  b_loop_ub = e_result->size[1];
  result->size[1] = e_result->size[1];
  emxEnsureCapacity_real_T(result, input_sizes_idx_1);
  result_data = result->data;
  b_input_sizes_idx_0 = e_result->size[0] * e_result->size[1];
  for (c_jj = 0; c_jj < b_input_sizes_idx_0; c_jj++) {
    result_data[c_jj] = -Xlags_data[c_jj];
  }
  input_sizes_idx_1 = Xlags->size[0] * Xlags->size[1];
  Xlags->size[0] = nx;
  Xlags->size[1] = X->size[1];
  emxEnsureCapacity_real_T(Xlags, input_sizes_idx_1);
  Xlags_data = Xlags->data;
  for (c_jj = 0; c_jj < Y_d_size_idx_0; c_jj++) {
    for (jj = 0; jj < nx; jj++) {
      Xlags_data[jj + Xlags->size[0] * c_jj] =
          X_data[(e_loop_ub + jj) + X->size[0] * c_jj];
    }
  }
  input_sizes_idx_1 = c_result->size[0] * c_result->size[1];
  c_result->size[0] = e_result->size[0];
  sizes_idx_0 = BN_cycle->size[1];
  c_result->size[1] = BN_cycle->size[1];
  emxEnsureCapacity_real_T(c_result, input_sizes_idx_1);
  c_result_data = c_result->data;
  for (i = 0; i < input_sizes_idx_0; i++) {
    for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
      b_jj = 0.0;
      for (jj = 0; jj < b_loop_ub; jj++) {
        b_jj += result_data[i + result->size[0] * jj] *
                BN_cycle_data[jj + BN_cycle->size[0] * c_jj];
      }
      c_result_data[i + c_result->size[0] * c_jj] = b_jj;
    }
  }
  emxFree_real_T(&result);
  input_sizes_idx_1 = X->size[0] * X->size[1];
  X->size[0] = covar_mat_sig2_size;
  b_loop_ub = e_input_sizes_idx_0 + b_sizes_idx_0;
  X->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(X, input_sizes_idx_1);
  X_data = X->data;
  for (i = 0; i < e_input_sizes_idx_0; i++) {
    for (jj = 0; jj < covar_mat_sig2_size; jj++) {
      X_data[jj + X->size[0] * i] = Xlags_data[i + e_input_sizes_idx_0 * jj];
    }
  }
  emxFree_real_T(&Xlags);
  for (i = 0; i < b_sizes_idx_0; i++) {
    for (c_jj = 0; c_jj < covar_mat_sig2_size; c_jj++) {
      X_data[c_jj + X->size[0] * e_input_sizes_idx_0] =
          varargin_2_data[b_sizes_idx_0 * c_jj];
    }
  }
  emxFree_real_T(&BVAR_obj_SIGMA);
  input_sizes_idx_1 = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = e_result->size[0];
  emxFree_real_T(&e_result);
  BN_cycle->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(BN_cycle, input_sizes_idx_1);
  BN_cycle_data = BN_cycle->data;
  for (jj = 0; jj < b_loop_ub; jj++) {
    for (c_jj = 0; c_jj < input_sizes_idx_0; c_jj++) {
      BN_cycle_data[c_jj + BN_cycle->size[0] * jj] = 0.0;
    }
    for (c_jj = 0; c_jj < sizes_idx_0; c_jj++) {
      b_jj = X_data[c_jj + X->size[0] * jj];
      for (i = 0; i < input_sizes_idx_0; i++) {
        BN_cycle_data[i + BN_cycle->size[0] * jj] +=
            c_result_data[i + c_result->size[0] * c_jj] * b_jj;
      }
    }
  }
  emxFree_real_T(&c_result);
  emxFree_real_T(&X);
  input_sizes_idx_1 = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = b_loop_ub;
  b_y_mf->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(b_y_mf, input_sizes_idx_1);
  b_y_mf_data = b_y_mf->data;
  for (i = 0; i < N; i++) {
    for (c_jj = 0; c_jj < b_loop_ub; c_jj++) {
      b_y_mf_data[c_jj + b_y_mf->size[0] * i] =
          BN_cycle_data[i + BN_cycle->size[0] * c_jj];
    }
  }
  input_sizes_idx_1 = BN_cycle->size[0] * BN_cycle->size[1];
  BN_cycle->size[0] = b_loop_ub;
  BN_cycle->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(BN_cycle, input_sizes_idx_1);
  BN_cycle_data = BN_cycle->data;
  input_sizes_idx_1 = b_y_mf->size[0] * b_y_mf->size[1];
  for (i = 0; i < input_sizes_idx_1; i++) {
    BN_cycle_data[i] = b_y_mf_data[i];
  }
  emxFree_real_T(&b_y_mf);
  /*  Convert log deviation to percentage deviation */
  input_sizes_idx_1 = MF_BN_cycle->size[0];
  MF_BN_cycle->size[0] = b_loop_ub;
  emxEnsureCapacity_real_T(MF_BN_cycle, input_sizes_idx_1);
  y_data = MF_BN_cycle->data;
  for (i = 0; i < b_loop_ub; i++) {
    y_data[i] =
        BN_cycle_data[i + BN_cycle->size[0] * ((int)target_var - 1)] / 100.0;
  }
  emxFree_real_T(&BN_cycle);
  b_exp(MF_BN_cycle);
  y_data = MF_BN_cycle->data;
  input_sizes_idx_1 = MF_BN_cycle->size[0];
  for (i = 0; i < input_sizes_idx_1; i++) {
    y_data[i] = 100.0 * (y_data[i] - 1.0);
  }
}

void binary_expand_op_3(const emxArray_real_T *in1, const emxArray_real_T *in2,
                        emxArray_real_T *in3)
{
  emxArray_real_T *b_in1;
  const double *in1_data;
  const double *in2_data;
  double *b_in1_data;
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
  b_mldivide(b_in1, in3);
  emxFree_real_T(&b_in1);
}

/* End of code generation (Bayes_MF_BN.c) */
