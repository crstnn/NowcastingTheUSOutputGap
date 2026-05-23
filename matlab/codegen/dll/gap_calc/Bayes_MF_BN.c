/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: Bayes_MF_BN.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "Bayes_MF_BN.h"
#include "blockedSummation.h"
#include "diag.h"
#include "eye.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_rtwutil.h"
#include "gap_calc_types.h"
#include "inv.h"
#include "kron.h"
#include "mean.h"
#include "mldivide.h"
#include "mtimes.h"
#include "olsvar.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "sqrt.h"
#include "var.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
/*
 * Benjamin Wong
 *  Monash University
 *  Feb 2020
 *  Estimates a Mixed Frequency Bayesian VAR, does Multivariate Beveridge Nelson
 * Decomposition by demeaning, then backcasting, and then does sequential
 * monthly updates If you want to impose another mean (like zero or a structural
 * break), do this before you feed the variables into the function
 *
 *
 * y              vector(s) of variables
 * p              lags
 * lambda         degree of shrinkage
 * nHF            number of high frequency variables (stack them in order of
 *                the month, otherwise the updating does not make sense i.e.
 * X1(M1) X2(M1)...XN(M1) X1(M2)...etc) nLF            number of low frequency
 * variables target_var     position of the target variable to do the
 * decomposition
 *
 *  stack all the high frequency variables first, then low frequency ones
 *  later
 *
 *  OUTPUT
 *    MF_BN_cycle       Output Gap
 * . BVAR_obj           Stores all the objects from estimating the BVAR like
 * coefficients etc
 *
 * Arguments    : const emxArray_real_T *y_mf
 *                double nHF
 *                double target_var
 *                emxArray_real_T *MF_BN_cycle
 *                double BVAR_obj_mean_vector_data[]
 *                int BVAR_obj_mean_vector_size[2]
 *                emxArray_real_T *BVAR_obj_A_post
 *                emxArray_real_T *BVAR_obj_SIGMA
 *                emxArray_real_T *BVAR_obj_resid
 *                emxArray_real_T *BVAR_obj_y
 *                emxArray_real_T *BVAR_obj_X
 * Return Type  : void
 */
void Bayes_MF_BN(const emxArray_real_T *y_mf, double nHF, double target_var,
                 emxArray_real_T *MF_BN_cycle,
                 double BVAR_obj_mean_vector_data[],
                 int BVAR_obj_mean_vector_size[2],
                 emxArray_real_T *BVAR_obj_A_post,
                 emxArray_real_T *BVAR_obj_SIGMA,
                 emxArray_real_T *BVAR_obj_resid, emxArray_real_T *BVAR_obj_y,
                 emxArray_real_T *BVAR_obj_X)
{
  emxArray_real_T r3;
  emxArray_real_T *F;
  emxArray_real_T *X;
  emxArray_real_T *X_d;
  emxArray_real_T *X_star;
  emxArray_real_T *Xlags;
  emxArray_real_T *a__3;
  emxArray_real_T *b_result;
  emxArray_real_T *b_y_mf;
  emxArray_real_T *c_result;
  emxArray_real_T *d_result;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *r2;
  emxArray_real_T *r4;
  emxArray_real_T *result;
  emxArray_real_T *varargin_2;
  emxArray_real_T *x;
  emxArray_real_T *y;
  double Y_d_data[4805];
  double c_tmp_data[961];
  double b_tmp_data[31];
  double covar_mat_sig2_data[31];
  double small_sig2_data[31];
  double tmp_data[30];
  double mean_hf_data[10];
  double K;
  double a__2;
  double d;
  int mean_hf_size[2];
  int tmp_size[2];
  int N;
  int b_loop_ub;
  int c_input_sizes_idx_0;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int ii;
  int input_sizes_idx_0;
  int jj;
  int loop_ub;
  int nx;
  int sizes_idx_0;
  int sizes_idx_1;
  int small_sig2_size;
  signed char b_input_sizes_idx_0;
  boolean_T empty_non_axis_sizes;
  /*  Preliminaries */
  N = y_mf->size[1];
  mean_hf_size[0] = 1;
  sizes_idx_1 = (int)nHF;
  mean_hf_size[1] = (int)nHF;
  if (0 <= sizes_idx_1 - 1) {
    memset(&mean_hf_data[0], 0, sizes_idx_1 * sizeof(double));
  }
  emxInit_real_T(&x, 1);
  emxInit_real_T(&b_y_mf, 2);
  for (jj = 0; jj < sizes_idx_1; jj++) {
    d = 3.0 * nHF;
    if ((nHF == 0.0) || ((nHF > 0.0) && ((double)jj + 1.0 > d))) {
      i = 0;
      i1 = 1;
      i2 = -1;
    } else {
      i = jj;
      i1 = (int)nHF;
      i2 = (int)d - 1;
    }
    loop_ub = y_mf->size[0];
    i3 = b_y_mf->size[0] * b_y_mf->size[1];
    b_y_mf->size[0] = y_mf->size[0];
    b_loop_ub = div_s32_floor(i2 - i, i1);
    b_y_mf->size[1] = b_loop_ub + 1;
    emxEnsureCapacity_real_T(b_y_mf, i3);
    for (i2 = 0; i2 <= b_loop_ub; i2++) {
      for (i3 = 0; i3 < loop_ub; i3++) {
        b_y_mf->data[i3 + b_y_mf->size[0] * i2] =
            y_mf->data[i3 + y_mf->size[0] * (i + i1 * i2)];
      }
    }
    input_sizes_idx_0 = y_mf->size[0] * (b_loop_ub + 1);
    i = x->size[0];
    x->size[0] = input_sizes_idx_0;
    emxEnsureCapacity_real_T(x, i);
    for (i = 0; i < input_sizes_idx_0; i++) {
      x->data[i] = b_y_mf->data[i];
    }
    mean_hf_data[jj] = blockedSummation(x, x->size[0]) / (double)x->size[0];
  }
  d = 3.0 * nHF + 1.0;
  if (d > y_mf->size[1]) {
    i = 0;
    i1 = 0;
  } else {
    i = (int)d - 1;
    i1 = y_mf->size[1];
  }
  repmat(mean_hf_data, mean_hf_size, tmp_data, tmp_size);
  loop_ub = y_mf->size[0];
  i2 = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = y_mf->size[0];
  b_loop_ub = i1 - i;
  b_y_mf->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_y_mf, i2);
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      b_y_mf->data[i2 + b_y_mf->size[0] * i1] =
          y_mf->data[i2 + y_mf->size[0] * (i + i1)];
    }
  }
  b_mean(b_y_mf, b_tmp_data, mean_hf_size);
  BVAR_obj_mean_vector_size[0] = 1;
  BVAR_obj_mean_vector_size[1] = tmp_size[1] + mean_hf_size[1];
  loop_ub = tmp_size[1];
  if (0 <= loop_ub - 1) {
    memcpy(&BVAR_obj_mean_vector_data[0], &tmp_data[0],
           loop_ub * sizeof(double));
  }
  loop_ub = mean_hf_size[1];
  for (i = 0; i < loop_ub; i++) {
    BVAR_obj_mean_vector_data[i + tmp_size[1]] = b_tmp_data[i];
  }
  emxInit_real_T(&y, 2);
  emxInit_real_T(&result, 2);
  /* demean */
  b_repmat(BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size, y_mf->size[0],
           result);
  i = y->size[0] * y->size[1];
  y->size[0] = y_mf->size[0];
  y->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(y, i);
  loop_ub = y_mf->size[0] * y_mf->size[1];
  for (i = 0; i < loop_ub; i++) {
    y->data[i] = y_mf->data[i] - result->data[i];
  }
  /* backcast data */
  if (y_mf->size[1] != 0) {
    jj = y_mf->size[1];
  } else if ((y->size[0] != 0) && (y->size[1] != 0)) {
    jj = y->size[1];
  } else {
    jj = 0;
    if (y->size[1] > 0) {
      jj = y->size[1];
    }
  }
  empty_non_axis_sizes = (jj == 0);
  if (empty_non_axis_sizes || (y_mf->size[1] != 0)) {
    b_input_sizes_idx_0 = 4;
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || ((y->size[0] != 0) && (y->size[1] != 0))) {
    sizes_idx_0 = y->size[0];
  } else {
    sizes_idx_0 = 0;
  }
  emxInit_real_T(&b_result, 2);
  i = b_input_sizes_idx_0 + sizes_idx_0;
  i1 = b_result->size[0] * b_result->size[1];
  b_result->size[0] = i;
  b_result->size[1] = jj;
  emxEnsureCapacity_real_T(b_result, i1);
  for (i1 = 0; i1 < jj; i1++) {
    loop_ub = b_input_sizes_idx_0;
    for (i2 = 0; i2 < loop_ub; i2++) {
      b_result->data[i2 + b_result->size[0] * i1] = 0.0;
    }
  }
  for (i1 = 0; i1 < jj; i1++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      b_result->data[(i2 + b_input_sizes_idx_0) + b_result->size[0] * i1] =
          y->data[i2 + sizes_idx_0 * i1];
    }
  }
  i1 = result->size[0] * result->size[1];
  result->size[0] = i;
  result->size[1] = jj;
  emxEnsureCapacity_real_T(result, i1);
  for (i1 = 0; i1 < jj; i1++) {
    loop_ub = b_input_sizes_idx_0;
    for (i2 = 0; i2 < loop_ub; i2++) {
      result->data[i2 + result->size[0] * i1] = 0.0;
    }
  }
  for (i1 = 0; i1 < jj; i1++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      result->data[(i2 + b_input_sizes_idx_0) + result->size[0] * i1] =
          y->data[i2 + sizes_idx_0 * i1];
    }
  }
  emxInit_real_T(&c_result, 2);
  i1 = c_result->size[0] * c_result->size[1];
  c_result->size[0] = i;
  c_result->size[1] = jj;
  emxEnsureCapacity_real_T(c_result, i1);
  for (i = 0; i < jj; i++) {
    loop_ub = b_input_sizes_idx_0;
    for (i1 = 0; i1 < loop_ub; i1++) {
      c_result->data[i1 + c_result->size[0] * i] = 0.0;
    }
  }
  for (i = 0; i < jj; i++) {
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      c_result->data[(i1 + b_input_sizes_idx_0) + c_result->size[0] * i] =
          y->data[i1 + sizes_idx_0 * i];
    }
  }
  i = y->size[0] * y->size[1];
  y->size[0] = c_result->size[0];
  y->size[1] = c_result->size[1];
  emxEnsureCapacity_real_T(y, i);
  loop_ub = c_result->size[0] * c_result->size[1];
  for (i = 0; i < loop_ub; i++) {
    y->data[i] = c_result->data[i];
  }
  K = 4.0 * (double)y_mf->size[1];
  /* number of parameters per equation */
  /*  %% Prior on convariance matrix */
  /* This is the prior on the covariance matrix */
  sizes_idx_0 = y_mf->size[1];
  loop_ub = y_mf->size[1];
  if (0 <= loop_ub - 1) {
    memset(&covar_mat_sig2_data[0], 0, loop_ub * sizeof(double));
  }
  small_sig2_size = y_mf->size[1];
  loop_ub = y_mf->size[1];
  if (0 <= loop_ub - 1) {
    memset(&small_sig2_data[0], 0, loop_ub * sizeof(double));
  }
  emxInit_real_T(&a__3, 1);
  emxInit_real_T(&X_star, 2);
  emxInit_real_T(&Xlags, 2);
  emxInit_real_T(&r, 2);
  emxInit_real_T(&varargin_2, 2);
  emxInit_real_T(&r1, 2);
  emxInit_real_T(&r2, 2);
  for (jj = 0; jj < sizes_idx_1; jj++) {
    a__2 = nHF * 3.0;
    if ((nHF == 0.0) || ((nHF > 0.0) && ((double)jj + 1.0 > a__2))) {
      i = 0;
      i1 = 1;
      i2 = -1;
    } else {
      i = jj;
      i1 = (int)nHF;
      i2 = (int)a__2 - 1;
    }
    loop_ub = result->size[0];
    b_loop_ub = div_s32_floor(i2 - i, i1);
    i2 = r->size[0] * r->size[1];
    r->size[0] = b_loop_ub + 1;
    r->size[1] = result->size[0];
    emxEnsureCapacity_real_T(r, i2);
    for (i2 = 0; i2 < loop_ub; i2++) {
      for (i3 = 0; i3 <= b_loop_ub; i3++) {
        r->data[i3 + r->size[0] * i2] =
            result->data[i2 + result->size[0] * (i + i1 * i3)];
      }
    }
    input_sizes_idx_0 = r->size[0] * r->size[1];
    r3 = *r;
    nx = input_sizes_idx_0;
    r3.size = &nx;
    r3.numDimensions = 1;
    olsvar(&r3, x, &a__2, a__3, X_star, Xlags);
    loop_ub = Xlags->size[1];
    for (ii = 0; ii < 3; ii++) {
      i = Xlags->size[0] - ii;
      if (1 > i) {
        b_loop_ub = 0;
      } else {
        b_loop_ub = i;
      }
      i = Xlags->size[0] - ii;
      if (1 > i) {
        d_loop_ub = 0;
      } else {
        d_loop_ub = i;
      }
      i = Xlags->size[0] - ii;
      if (1 > i) {
        c_input_sizes_idx_0 = 0;
      } else {
        c_input_sizes_idx_0 = i;
      }
      if (ii + 13 > input_sizes_idx_0) {
        i = 0;
        i1 = 0;
        i2 = 0;
        i3 = 0;
      } else {
        i = ii + 12;
        i1 = input_sizes_idx_0;
        i2 = ii + 12;
        i3 = input_sizes_idx_0;
      }
      i5 = Xlags->size[0] - ii;
      if (1 > i5) {
        e_loop_ub = 0;
      } else {
        e_loop_ub = i5;
      }
      i5 = X_star->size[0] * X_star->size[1];
      X_star->size[0] = b_loop_ub;
      X_star->size[1] = loop_ub;
      emxEnsureCapacity_real_T(X_star, i5);
      i5 = b_y_mf->size[0] * b_y_mf->size[1];
      b_y_mf->size[0] = d_loop_ub;
      b_y_mf->size[1] = loop_ub;
      emxEnsureCapacity_real_T(b_y_mf, i5);
      for (i5 = 0; i5 < loop_ub; i5++) {
        for (i6 = 0; i6 < b_loop_ub; i6++) {
          X_star->data[i6 + X_star->size[0] * i5] =
              Xlags->data[i6 + Xlags->size[0] * i5];
        }
        for (i6 = 0; i6 < d_loop_ub; i6++) {
          b_y_mf->data[i6 + b_y_mf->size[0] * i5] =
              Xlags->data[i6 + Xlags->size[0] * i5];
        }
      }
      mtimes(X_star, b_y_mf, r1);
      i5 = X_star->size[0] * X_star->size[1];
      X_star->size[0] = c_input_sizes_idx_0;
      X_star->size[1] = loop_ub;
      emxEnsureCapacity_real_T(X_star, i5);
      for (i5 = 0; i5 < loop_ub; i5++) {
        for (i6 = 0; i6 < c_input_sizes_idx_0; i6++) {
          X_star->data[i6 + X_star->size[0] * i5] =
              Xlags->data[i6 + Xlags->size[0] * i5];
        }
      }
      inv(r1, r2);
      c_mtimes(r2, X_star, r1);
      i5 = varargin_2->size[0] * varargin_2->size[1];
      varargin_2->size[0] = 1;
      b_loop_ub = i1 - i;
      varargin_2->size[1] = b_loop_ub;
      emxEnsureCapacity_real_T(varargin_2, i5);
      for (i1 = 0; i1 < b_loop_ub; i1++) {
        varargin_2->data[i1] = r->data[i + i1];
      }
      i = X_star->size[0] * X_star->size[1];
      X_star->size[0] = e_loop_ub;
      X_star->size[1] = loop_ub;
      emxEnsureCapacity_real_T(X_star, i);
      for (i = 0; i < loop_ub; i++) {
        for (i1 = 0; i1 < e_loop_ub; i1++) {
          X_star->data[i1 + X_star->size[0] * i] =
              Xlags->data[i1 + Xlags->size[0] * i];
        }
      }
      b_mtimes(r1, varargin_2, x);
      b_mtimes(X_star, x, a__3);
      b_loop_ub = i3 - i2;
      i = a__3->size[0];
      a__3->size[0] = b_loop_ub;
      emxEnsureCapacity_real_T(a__3, i);
      for (i = 0; i < b_loop_ub; i++) {
        a__3->data[i] = r->data[i2 + i] - a__3->data[i];
      }
      covar_mat_sig2_data[(int)((((double)ii + 1.0) - 1.0) * nHF +
                                ((double)jj + 1.0)) -
                          1] = var(a__3);
    }
  }
  emxFree_real_T(&r);
  if (1.0 > nHF) {
    loop_ub = 0;
  } else {
    loop_ub = (int)nHF;
  }
  a__2 = 3.0 * nHF;
  if (0 <= loop_ub - 1) {
    memcpy(&mean_hf_data[0], &covar_mat_sig2_data[0], loop_ub * sizeof(double));
  }
  c_repmat(mean_hf_data, loop_ub, tmp_data, &c_input_sizes_idx_0);
  if (1.0 > a__2) {
    loop_ub = 0;
  } else {
    loop_ub = (int)a__2;
  }
  if (0 <= loop_ub - 1) {
    memcpy(&small_sig2_data[0], &tmp_data[0], loop_ub * sizeof(double));
  }
  i = (int)((double)y_mf->size[1] + (1.0 - d));
  if (0 <= i - 1) {
    i4 = result->size[0];
    c_loop_ub = result->size[0];
  }
  emxInit_real_T(&d_result, 1);
  for (jj = 0; jj < i; jj++) {
    a__2 = d + (double)jj;
    i1 = d_result->size[0];
    d_result->size[0] = i4;
    emxEnsureCapacity_real_T(d_result, i1);
    for (i1 = 0; i1 < c_loop_ub; i1++) {
      d_result->data[i1] = result->data[i1 + result->size[0] * ((int)a__2 - 1)];
    }
    b_olsvar(d_result, x, &covar_mat_sig2_data[(int)a__2 - 1], a__3, X_star,
             Xlags);
    small_sig2_data[(int)a__2 - 1] = covar_mat_sig2_data[(int)a__2 - 1];
  }
  emxFree_real_T(&d_result);
  emxFree_real_T(&x);
  emxFree_real_T(&a__3);
  /* Create Data Matrices */
  if (5 > result->size[0]) {
    i = 0;
    i1 = -1;
  } else {
    i = 4;
    i1 = b_result->size[0] - 1;
  }
  emxInit_real_T(&X, 2);
  /* Cut Away first p lags (the backcasted stuff) */
  X->size[0] = 0;
  X->size[1] = 0;
  loop_ub = result->size[1];
  for (c_input_sizes_idx_0 = 0; c_input_sizes_idx_0 < 4;
       c_input_sizes_idx_0++) {
    i2 = (result->size[0] - c_input_sizes_idx_0) - 2;
    if (4 - c_input_sizes_idx_0 > i2 + 1) {
      i3 = -1;
      i2 = -1;
    } else {
      i3 = 2 - c_input_sizes_idx_0;
    }
    if ((X->size[0] != 0) && (X->size[1] != 0)) {
      jj = X->size[0];
    } else {
      i5 = i2 - i3;
      if ((i5 != 0) && (result->size[1] != 0)) {
        jj = i5;
      } else {
        jj = X->size[0];
        if (i5 > X->size[0]) {
          jj = i5;
        }
      }
    }
    empty_non_axis_sizes = (jj == 0);
    if (empty_non_axis_sizes || ((X->size[0] != 0) && (X->size[1] != 0))) {
      b_loop_ub = X->size[1];
    } else {
      b_loop_ub = 0;
    }
    if (empty_non_axis_sizes || ((i2 - i3 != 0) && (result->size[1] != 0))) {
      sizes_idx_1 = result->size[1];
    } else {
      sizes_idx_1 = 0;
    }
    i5 = b_y_mf->size[0] * b_y_mf->size[1];
    b_y_mf->size[0] = i2 - i3;
    b_y_mf->size[1] = loop_ub;
    emxEnsureCapacity_real_T(b_y_mf, i5);
    for (i5 = 0; i5 < loop_ub; i5++) {
      d_loop_ub = i2 - i3;
      for (i6 = 0; i6 < d_loop_ub; i6++) {
        b_y_mf->data[i6 + b_y_mf->size[0] * i5] =
            result->data[((i3 + i6) + result->size[0] * i5) + 1];
      }
    }
    for (i2 = 0; i2 < b_loop_ub; i2++) {
      for (i3 = 0; i3 < jj; i3++) {
        X->data[i3 + X->size[0] * i2] = X->data[i3 + jj * i2];
      }
    }
    i2 = X->size[0] * X->size[1];
    X->size[0] = jj;
    X->size[1] = b_loop_ub + sizes_idx_1;
    emxEnsureCapacity_real_T(X, i2);
    for (i2 = 0; i2 < sizes_idx_1; i2++) {
      for (i3 = 0; i3 < jj; i3++) {
        X->data[i3 + X->size[0] * (i2 + b_loop_ub)] =
            b_y_mf->data[i3 + jj * i2];
      }
    }
  }
  /*  Set up dummy observations */
  b_sqrt(covar_mat_sig2_data, &sizes_idx_0);
  diag(covar_mat_sig2_data, sizes_idx_0, c_tmp_data, tmp_size);
  i2 = X_star->size[0] * X_star->size[1];
  X_star->size[0] = tmp_size[0];
  X_star->size[1] = tmp_size[1];
  emxEnsureCapacity_real_T(X_star, i2);
  loop_ub = tmp_size[0] * tmp_size[1];
  for (i2 = 0; i2 < loop_ub; i2++) {
    X_star->data[i2] = c_tmp_data[i2];
  }
  if ((y_mf->size[1] << 2 != 0) && (y_mf->size[1] != 0)) {
    jj = y_mf->size[1];
  } else if ((X_star->size[0] != 0) && (X_star->size[1] != 0)) {
    jj = X_star->size[1];
  } else {
    jj = y_mf->size[1];
    if (X_star->size[1] > y_mf->size[1]) {
      jj = X_star->size[1];
    }
  }
  empty_non_axis_sizes = (jj == 0);
  if (empty_non_axis_sizes ||
      ((y_mf->size[1] << 2 != 0) && (y_mf->size[1] != 0))) {
    b_input_sizes_idx_0 = (signed char)(y_mf->size[1] << 2);
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes ||
      ((X_star->size[0] != 0) && (X_star->size[1] != 0))) {
    sizes_idx_0 = X_star->size[0];
  } else {
    sizes_idx_0 = 0;
  }
  sizes_idx_1 = b_input_sizes_idx_0 + sizes_idx_0;
  for (i2 = 0; i2 < jj; i2++) {
    loop_ub = b_input_sizes_idx_0;
    for (i3 = 0; i3 < loop_ub; i3++) {
      Y_d_data[i3 + sizes_idx_1 * i2] = 0.0;
    }
  }
  for (i2 = 0; i2 < jj; i2++) {
    for (i3 = 0; i3 < sizes_idx_0; i3++) {
      Y_d_data[(i3 + b_input_sizes_idx_0) + sizes_idx_1 * i2] =
          X_star->data[i3 + sizes_idx_0 * i2];
    }
  }
  loop_ub = y_mf->size[1];
  for (c_input_sizes_idx_0 = 0; c_input_sizes_idx_0 < 4;
       c_input_sizes_idx_0++) {
    d = (((double)c_input_sizes_idx_0 + 1.0) - 1.0) * (double)N + 1.0;
    if (d > ((double)c_input_sizes_idx_0 + 1.0) * (double)N) {
      i2 = 1;
    } else {
      i2 = (int)d;
    }
    sizes_idx_0 = small_sig2_size;
    if (0 <= small_sig2_size - 1) {
      memcpy(&covar_mat_sig2_data[0], &small_sig2_data[0],
             small_sig2_size * sizeof(double));
    }
    b_sqrt(covar_mat_sig2_data, &sizes_idx_0);
    for (i3 = 0; i3 < loop_ub; i3++) {
      b_tmp_data[i3] = 0.0 * covar_mat_sig2_data[i3];
    }
    diag(b_tmp_data, loop_ub, c_tmp_data, tmp_size);
    b_loop_ub = tmp_size[1];
    for (i3 = 0; i3 < b_loop_ub; i3++) {
      d_loop_ub = tmp_size[0];
      for (i5 = 0; i5 < d_loop_ub; i5++) {
        Y_d_data[((i2 + i5) + sizes_idx_1 * i3) - 1] =
            c_tmp_data[i5 + tmp_size[0] * i3] / 0.06;
      }
    }
  }
  b_sqrt(small_sig2_data, &small_sig2_size);
  for (i2 = 0; i2 < small_sig2_size; i2++) {
    small_sig2_data[i2] /= 0.06;
  }
  emxInit_real_T(&r4, 2);
  diag(small_sig2_data, small_sig2_size, c_tmp_data, tmp_size);
  kron(c_tmp_data, tmp_size, r4);
  i2 = X_star->size[0] * X_star->size[1];
  X_star->size[0] = r4->size[0];
  X_star->size[1] = r4->size[1];
  emxEnsureCapacity_real_T(X_star, i2);
  loop_ub = r4->size[0] * r4->size[1];
  for (i2 = 0; i2 < loop_ub; i2++) {
    X_star->data[i2] = r4->data[i2];
  }
  if ((X_star->size[0] != 0) && (X_star->size[1] != 0)) {
    e_loop_ub = X_star->size[1];
  } else if ((y_mf->size[1] != 0) && ((int)K != 0)) {
    e_loop_ub = (int)K;
  } else {
    e_loop_ub = X_star->size[1];
    if ((int)K > X_star->size[1]) {
      e_loop_ub = (int)K;
    }
  }
  empty_non_axis_sizes = (e_loop_ub == 0);
  if (empty_non_axis_sizes ||
      ((X_star->size[0] != 0) && (X_star->size[1] != 0))) {
    b_input_sizes_idx_0 = (signed char)X_star->size[0];
  } else {
    b_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || ((y_mf->size[1] != 0) && ((int)K != 0))) {
    sizes_idx_0 = y_mf->size[1];
  } else {
    sizes_idx_0 = 0;
  }
  emxInit_real_T(&X_d, 2);
  c_input_sizes_idx_0 = b_input_sizes_idx_0;
  i2 = X_d->size[0] * X_d->size[1];
  X_d->size[0] = b_input_sizes_idx_0 + sizes_idx_0;
  X_d->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(X_d, i2);
  for (i2 = 0; i2 < e_loop_ub; i2++) {
    for (i3 = 0; i3 < c_input_sizes_idx_0; i3++) {
      X_d->data[i3 + X_d->size[0] * i2] =
          X_star->data[i3 + b_input_sizes_idx_0 * i2];
    }
  }
  for (i2 = 0; i2 < e_loop_ub; i2++) {
    for (i3 = 0; i3 < sizes_idx_0; i3++) {
      X_d->data[(i3 + b_input_sizes_idx_0) + X_d->size[0] * i2] = 0.0;
    }
  }
  /*  Do Least Squares to get posterior */
  loop_ub = i1 - i;
  if ((loop_ub + 1 != 0) && (result->size[1] != 0)) {
    e_loop_ub = result->size[1];
  } else if ((sizes_idx_1 != 0) && (jj != 0)) {
    e_loop_ub = jj;
  } else {
    if (result->size[1] > 0) {
      e_loop_ub = result->size[1];
    } else {
      e_loop_ub = 0;
    }
    if (jj > e_loop_ub) {
      e_loop_ub = jj;
    }
  }
  empty_non_axis_sizes = (e_loop_ub == 0);
  if (empty_non_axis_sizes || ((loop_ub + 1 != 0) && (result->size[1] != 0))) {
    input_sizes_idx_0 = (i1 - i) + 1;
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || ((sizes_idx_1 != 0) && (jj != 0))) {
    sizes_idx_0 = sizes_idx_1;
  } else {
    sizes_idx_0 = 0;
  }
  b_loop_ub = result->size[1];
  i1 = c_result->size[0] * c_result->size[1];
  c_result->size[0] = loop_ub + 1;
  c_result->size[1] = result->size[1];
  emxEnsureCapacity_real_T(c_result, i1);
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    for (i2 = 0; i2 <= loop_ub; i2++) {
      c_result->data[i2 + c_result->size[0] * i1] =
          result->data[(i + i2) + result->size[0] * i1];
    }
  }
  emxInit_real_T(&F, 2);
  i1 = input_sizes_idx_0 + sizes_idx_0;
  i2 = F->size[0] * F->size[1];
  F->size[0] = i1;
  F->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(F, i2);
  for (i2 = 0; i2 < e_loop_ub; i2++) {
    for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
      F->data[i3 + F->size[0] * i2] =
          c_result->data[i3 + input_sizes_idx_0 * i2];
    }
  }
  for (i2 = 0; i2 < e_loop_ub; i2++) {
    for (i3 = 0; i3 < sizes_idx_0; i3++) {
      F->data[(i3 + input_sizes_idx_0) + F->size[0] * i2] =
          Y_d_data[i3 + sizes_idx_0 * i2];
    }
  }
  if ((X->size[0] != 0) && (X->size[1] != 0)) {
    jj = X->size[1];
  } else if ((X_d->size[0] != 0) && (X_d->size[1] != 0)) {
    jj = X_d->size[1];
  } else {
    jj = X->size[1];
    if (X_d->size[1] > X->size[1]) {
      jj = X_d->size[1];
    }
  }
  empty_non_axis_sizes = (jj == 0);
  if (empty_non_axis_sizes || ((X->size[0] != 0) && (X->size[1] != 0))) {
    c_input_sizes_idx_0 = X->size[0];
  } else {
    c_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || ((X_d->size[0] != 0) && (X_d->size[1] != 0))) {
    sizes_idx_1 = X_d->size[0];
  } else {
    sizes_idx_1 = 0;
  }
  i2 = X_star->size[0] * X_star->size[1];
  X_star->size[0] = c_input_sizes_idx_0 + sizes_idx_1;
  X_star->size[1] = jj;
  emxEnsureCapacity_real_T(X_star, i2);
  for (i2 = 0; i2 < jj; i2++) {
    for (i3 = 0; i3 < c_input_sizes_idx_0; i3++) {
      X_star->data[i3 + X_star->size[0] * i2] =
          X->data[i3 + c_input_sizes_idx_0 * i2];
    }
  }
  for (i2 = 0; i2 < jj; i2++) {
    for (i3 = 0; i3 < sizes_idx_1; i3++) {
      X_star->data[(i3 + c_input_sizes_idx_0) + X_star->size[0] * i2] =
          X_d->data[i3 + sizes_idx_1 * i2];
    }
  }
  emxFree_real_T(&X_d);
  /* Get VAR coefficients */
  mtimes(X_star, X_star, r1);
  mtimes(X_star, F, r2);
  mldivide(r1, r2, BVAR_obj_A_post);
  /* Get BVAR residuals and calcuate posterior covariance matrix */
  d_mtimes(X, BVAR_obj_A_post, r1);
  b_loop_ub = b_result->size[1];
  i2 = BVAR_obj_resid->size[0] * BVAR_obj_resid->size[1];
  BVAR_obj_resid->size[0] = loop_ub + 1;
  BVAR_obj_resid->size[1] = b_result->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_resid, i2);
  for (i2 = 0; i2 < b_loop_ub; i2++) {
    for (i3 = 0; i3 <= loop_ub; i3++) {
      BVAR_obj_resid->data[i3 + BVAR_obj_resid->size[0] * i2] =
          b_result->data[(i + i3) + b_result->size[0] * i2] -
          r1->data[i3 + r1->size[0] * i2];
    }
  }
  d_mtimes(X_star, BVAR_obj_A_post, r1);
  c_input_sizes_idx_0 = y->size[1] - 1;
  for (i2 = 0; i2 <= c_input_sizes_idx_0; i2++) {
    for (i3 = 0; i3 <= loop_ub; i3++) {
      y->data[i3 + (loop_ub + 1) * i2] = y->data[(i + i3) + y->size[0] * i2];
    }
  }
  i2 = y->size[0] * y->size[1];
  y->size[0] = loop_ub + 1;
  y->size[1] = c_input_sizes_idx_0 + 1;
  emxEnsureCapacity_real_T(y, i2);
  i2 = c_result->size[0] * c_result->size[1];
  c_result->size[0] = i1;
  c_result->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(c_result, i2);
  for (i1 = 0; i1 < e_loop_ub; i1++) {
    for (i2 = 0; i2 < input_sizes_idx_0; i2++) {
      c_result->data[i2 + c_result->size[0] * i1] =
          y->data[i2 + input_sizes_idx_0 * i1];
    }
  }
  emxFree_real_T(&y);
  for (i1 = 0; i1 < e_loop_ub; i1++) {
    for (i2 = 0; i2 < sizes_idx_0; i2++) {
      c_result->data[(i2 + input_sizes_idx_0) + c_result->size[0] * i1] =
          Y_d_data[i2 + sizes_idx_0 * i1];
    }
  }
  i1 = X_star->size[0] * X_star->size[1];
  X_star->size[0] = c_result->size[0];
  X_star->size[1] = c_result->size[1];
  emxEnsureCapacity_real_T(X_star, i1);
  b_loop_ub = c_result->size[0] * c_result->size[1];
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    X_star->data[i1] = c_result->data[i1] - r1->data[i1];
  }
  emxFree_real_T(&c_result);
  mtimes(X_star, X_star, r1);
  i1 = BVAR_obj_SIGMA->size[0] * BVAR_obj_SIGMA->size[1];
  BVAR_obj_SIGMA->size[0] = r1->size[0];
  BVAR_obj_SIGMA->size[1] = r1->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_SIGMA, i1);
  c_input_sizes_idx_0 = F->size[0] - BVAR_obj_A_post->size[0];
  b_loop_ub = r1->size[0] * r1->size[1];
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    BVAR_obj_SIGMA->data[i1] = r1->data[i1] / (double)c_input_sizes_idx_0;
  }
  /*  Pack BVAR estimates here so we can do conditional forecast/scenario etc */
  i1 = BVAR_obj_y->size[0] * BVAR_obj_y->size[1];
  BVAR_obj_y->size[0] = result->size[0];
  BVAR_obj_y->size[1] = result->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_y, i1);
  b_loop_ub = result->size[0] * result->size[1];
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    BVAR_obj_y->data[i1] = result->data[i1];
  }
  emxFree_real_T(&result);
  i1 = BVAR_obj_X->size[0] * BVAR_obj_X->size[1];
  BVAR_obj_X->size[0] = X->size[0];
  BVAR_obj_X->size[1] = X->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_X, i1);
  b_loop_ub = X->size[0] * X->size[1];
  for (i1 = 0; i1 < b_loop_ub; i1++) {
    BVAR_obj_X->data[i1] = X->data[i1];
  }
  /*  BN Decomposition Starts here */
  /* Add current period in to incoporate current information set to do BN
   * decomposition */
  if (2 > X->size[0]) {
    i1 = -1;
    i2 = -1;
  } else {
    i1 = 0;
    i2 = X->size[0] - 1;
  }
  i3 = X->size[1] - y_mf->size[1];
  if (1 > i3) {
    b_loop_ub = 0;
  } else {
    b_loop_ub = i3;
  }
  d_loop_ub = b_result->size[1];
  i3 = varargin_2->size[0] * varargin_2->size[1];
  varargin_2->size[0] = 1;
  varargin_2->size[1] = b_result->size[1] + b_loop_ub;
  emxEnsureCapacity_real_T(varargin_2, i3);
  for (i3 = 0; i3 < d_loop_ub; i3++) {
    varargin_2->data[i3] =
        b_result->data[(i + loop_ub) + b_result->size[0] * i3];
  }
  for (i = 0; i < b_loop_ub; i++) {
    varargin_2->data[i + b_result->size[1]] =
        X->data[(X->size[0] + X->size[0] * i) - 1];
  }
  loop_ub = i2 - i1;
  if ((loop_ub != 0) && (X->size[1] != 0)) {
    jj = X->size[1];
  } else if (varargin_2->size[1] != 0) {
    jj = varargin_2->size[1];
  } else if (X->size[1] > 0) {
    jj = X->size[1];
  } else {
    jj = 0;
  }
  empty_non_axis_sizes = (jj == 0);
  if (empty_non_axis_sizes || ((loop_ub != 0) && (X->size[1] != 0))) {
    input_sizes_idx_0 = i2 - i1;
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || (varargin_2->size[1] != 0)) {
    sizes_idx_0 = 1;
  } else {
    sizes_idx_0 = 0;
  }
  eye((double)y_mf->size[1] * 3.0, X_star);
  if ((X_star->size[0] != 0) && (X_star->size[1] != 0)) {
    e_loop_ub = X_star->size[0];
  } else if ((y_mf->size[1] * 3 != 0) && (y_mf->size[1] != 0)) {
    e_loop_ub = y_mf->size[1] * 3;
  } else {
    e_loop_ub = X_star->size[0];
    if (y_mf->size[1] * 3 > X_star->size[0]) {
      e_loop_ub = y_mf->size[1] * 3;
    }
  }
  empty_non_axis_sizes = (e_loop_ub == 0);
  if (empty_non_axis_sizes ||
      ((X_star->size[0] != 0) && (X_star->size[1] != 0))) {
    c_input_sizes_idx_0 = X_star->size[1];
  } else {
    c_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes ||
      ((y_mf->size[1] * 3 != 0) && (y_mf->size[1] != 0))) {
    sizes_idx_1 = y_mf->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  i = b_result->size[0] * b_result->size[1];
  b_result->size[0] = e_loop_ub;
  b_result->size[1] = c_input_sizes_idx_0 + sizes_idx_1;
  emxEnsureCapacity_real_T(b_result, i);
  for (i = 0; i < c_input_sizes_idx_0; i++) {
    for (i2 = 0; i2 < e_loop_ub; i2++) {
      b_result->data[i2 + b_result->size[0] * i] =
          X_star->data[i2 + e_loop_ub * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (i2 = 0; i2 < e_loop_ub; i2++) {
      b_result->data[i2 + b_result->size[0] * (i + c_input_sizes_idx_0)] = 0.0;
    }
  }
  i = X_star->size[0] * X_star->size[1];
  X_star->size[0] = BVAR_obj_A_post->size[1];
  X_star->size[1] = BVAR_obj_A_post->size[0];
  emxEnsureCapacity_real_T(X_star, i);
  b_loop_ub = BVAR_obj_A_post->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    d_loop_ub = BVAR_obj_A_post->size[1];
    for (i2 = 0; i2 < d_loop_ub; i2++) {
      X_star->data[i2 + X_star->size[0] * i] =
          BVAR_obj_A_post->data[i + BVAR_obj_A_post->size[0] * i2];
    }
  }
  if ((X_star->size[0] != 0) && (X_star->size[1] != 0)) {
    e_loop_ub = X_star->size[1];
  } else if ((b_result->size[0] != 0) && (b_result->size[1] != 0)) {
    e_loop_ub = b_result->size[1];
  } else {
    e_loop_ub = X_star->size[1];
    if (b_result->size[1] > X_star->size[1]) {
      e_loop_ub = b_result->size[1];
    }
  }
  empty_non_axis_sizes = (e_loop_ub == 0);
  if (empty_non_axis_sizes ||
      ((X_star->size[0] != 0) && (X_star->size[1] != 0))) {
    c_input_sizes_idx_0 = X_star->size[0];
  } else {
    c_input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes ||
      ((b_result->size[0] != 0) && (b_result->size[1] != 0))) {
    sizes_idx_1 = b_result->size[0];
  } else {
    sizes_idx_1 = 0;
  }
  i = F->size[0] * F->size[1];
  F->size[0] = c_input_sizes_idx_0 + sizes_idx_1;
  F->size[1] = e_loop_ub;
  emxEnsureCapacity_real_T(F, i);
  for (i = 0; i < e_loop_ub; i++) {
    for (i2 = 0; i2 < c_input_sizes_idx_0; i2++) {
      F->data[i2 + F->size[0] * i] = X_star->data[i2 + c_input_sizes_idx_0 * i];
    }
  }
  for (i = 0; i < e_loop_ub; i++) {
    for (i2 = 0; i2 < sizes_idx_1; i2++) {
      F->data[(i2 + c_input_sizes_idx_0) + F->size[0] * i] =
          b_result->data[i2 + sizes_idx_1 * i];
    }
  }
  emxFree_real_T(&b_result);
  eye((double)y_mf->size[1] * 4.0, r1);
  i = r4->size[0] * r4->size[1];
  r4->size[0] = r1->size[0];
  r4->size[1] = r1->size[1];
  emxEnsureCapacity_real_T(r4, i);
  b_loop_ub = r1->size[0] * r1->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    r4->data[i] = r1->data[i] - F->data[i];
  }
  i = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = F->size[0];
  b_y_mf->size[1] = F->size[1];
  emxEnsureCapacity_real_T(b_y_mf, i);
  b_loop_ub = F->size[0] * F->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    b_y_mf->data[i] = -F->data[i];
  }
  emxFree_real_T(&F);
  b_loop_ub = X->size[1];
  i = Xlags->size[0] * Xlags->size[1];
  Xlags->size[0] = loop_ub;
  Xlags->size[1] = X->size[1];
  emxEnsureCapacity_real_T(Xlags, i);
  for (i = 0; i < b_loop_ub; i++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      Xlags->data[i2 + Xlags->size[0] * i] =
          X->data[((i1 + i2) + X->size[0] * i) + 1];
    }
  }
  i = X->size[0] * X->size[1];
  X->size[0] = input_sizes_idx_0 + sizes_idx_0;
  X->size[1] = jj;
  emxEnsureCapacity_real_T(X, i);
  for (i = 0; i < jj; i++) {
    for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
      X->data[i1 + X->size[0] * i] = Xlags->data[i1 + input_sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&Xlags);
  for (i = 0; i < jj; i++) {
    for (i1 = 0; i1 < sizes_idx_0; i1++) {
      X->data[input_sizes_idx_0 + X->size[0] * i] =
          varargin_2->data[sizes_idx_0 * i];
    }
  }
  emxFree_real_T(&varargin_2);
  eye((double)y_mf->size[1] * 4.0, r1);
  mldivide(r4, r1, r2);
  d_mtimes(b_y_mf, r2, r1);
  c_mtimes(r1, X, X_star);
  if (1 > y_mf->size[1]) {
    loop_ub = 0;
  } else {
    loop_ub = y_mf->size[1];
  }
  c_input_sizes_idx_0 = X_star->size[1] - 1;
  i = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = X_star->size[1];
  b_y_mf->size[1] = loop_ub;
  emxEnsureCapacity_real_T(b_y_mf, i);
  emxFree_real_T(&r2);
  emxFree_real_T(&r4);
  emxFree_real_T(&r1);
  emxFree_real_T(&X);
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 <= c_input_sizes_idx_0; i1++) {
      b_y_mf->data[i1 + b_y_mf->size[0] * i] =
          X_star->data[i + X_star->size[0] * i1];
    }
  }
  i = X_star->size[0] * X_star->size[1];
  X_star->size[0] = b_y_mf->size[0];
  X_star->size[1] = b_y_mf->size[1];
  emxEnsureCapacity_real_T(X_star, i);
  loop_ub = b_y_mf->size[0] * b_y_mf->size[1];
  for (i = 0; i < loop_ub; i++) {
    X_star->data[i] = b_y_mf->data[i];
  }
  emxFree_real_T(&b_y_mf);
  /*  Convert log deviation to percentage deviation */
  loop_ub = X_star->size[0];
  i = MF_BN_cycle->size[0];
  MF_BN_cycle->size[0] = X_star->size[0];
  emxEnsureCapacity_real_T(MF_BN_cycle, i);
  for (i = 0; i < loop_ub; i++) {
    MF_BN_cycle->data[i] =
        X_star->data[i + X_star->size[0] * ((int)target_var - 1)] / 100.0;
  }
  emxFree_real_T(&X_star);
  input_sizes_idx_0 = MF_BN_cycle->size[0];
  for (c_input_sizes_idx_0 = 0; c_input_sizes_idx_0 < input_sizes_idx_0;
       c_input_sizes_idx_0++) {
    MF_BN_cycle->data[c_input_sizes_idx_0] =
        exp(MF_BN_cycle->data[c_input_sizes_idx_0]);
  }
  loop_ub = MF_BN_cycle->size[0];
  for (i = 0; i < loop_ub; i++) {
    MF_BN_cycle->data[i] = 100.0 * (MF_BN_cycle->data[i] - 1.0);
  }
}

/*
 * File trailer for Bayes_MF_BN.c
 *
 * [EOF]
 */
