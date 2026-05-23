/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: scenario_nowcast.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "scenario_nowcast.h"
#include "BN_state_space.h"
#include "calculate_IRF_FEVD.h"
#include "chol.h"
#include "combineVectorElements.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_rtwutil.h"
#include "gap_calc_types.h"
#include "mtimes.h"
#include "pinv.h"
#include "rt_nonfinite.h"
#include "unconditional_forecast.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Estimates the output gap based on conditional forecast as per Wagganor-Zha
 *  INPUTS
 *  y_mf                  the data stacked in the way in our paper (there should
 * be no NaNs here Hardcoded_forecast    The specified conditional forecast
 *  BVAR_obj              Bunch of BVAR estimates from Bayes MF_BN
 *  p                     number of lags
 *  OUTPUTS
 *  Scenario_gap          The output gap for the whole sample + the
 *                        nowcast/forecast period
 *  cf                    The conditional forecast. Must coincide with
 *                        Hardcoded_forecast if the latter is specified.
 *
 * Arguments    : const emxArray_real_T *y_mf
 *                double Hardcoded_forecast_data[]
 *                const int Hardcoded_forecast_size[2]
 *                const double BVAR_obj_mean_vector_data[]
 *                const int BVAR_obj_mean_vector_size[2]
 *                const emxArray_real_T *BVAR_obj_A_post
 *                const emxArray_real_T *BVAR_obj_SIGMA
 *                emxArray_real_T *Scenario_gap
 *                double cf_data[]
 *                int cf_size[2]
 * Return Type  : void
 */
void scenario_nowcast(const emxArray_real_T *y_mf,
                      double Hardcoded_forecast_data[],
                      const int Hardcoded_forecast_size[2],
                      const double BVAR_obj_mean_vector_data[],
                      const int BVAR_obj_mean_vector_size[2],
                      const emxArray_real_T *BVAR_obj_A_post,
                      const emxArray_real_T *BVAR_obj_SIGMA,
                      emxArray_real_T *Scenario_gap, double cf_data[],
                      int cf_size[2])
{
  emxArray_real_T *A0;
  emxArray_real_T *B;
  emxArray_real_T *F;
  emxArray_real_T *IRF;
  emxArray_real_T *R;
  emxArray_real_T *b_r;
  emxArray_real_T *b_y_mf;
  emxArray_real_T *conditional_forecasts_demeaned;
  emxArray_real_T *epsilon;
  emxArray_real_T *r;
  emxArray_real_T *unconditional_forecasts;
  emxArray_real_T *y;
  double tmp_data[244];
  double c_diff_hard_coded_unconditional[186];
  double ehat_data[186];
  double d_tmp_data[124];
  double init_lags_data[124];
  double epsilon_data[31];
  double p;
  double q_count;
  int x_data[31];
  int init_lags_size[2];
  int tmp_size[2];
  int x_size[2];
  int N;
  int b_i;
  int i;
  int i1;
  int ibmat;
  int ii;
  int init_lags_data_tmp;
  int jcol;
  int jj;
  int loop_ub;
  int ncols;
  unsigned int q;
  boolean_T b_tmp_data[186];
  boolean_T c_tmp_data[186];
  boolean_T empty_non_axis_sizes;
  emxInit_real_T(&A0, 2);
  /*  */
  i = A0->size[0] * A0->size[1];
  A0->size[0] = BVAR_obj_SIGMA->size[0];
  A0->size[1] = BVAR_obj_SIGMA->size[1];
  emxEnsureCapacity_real_T(A0, i);
  loop_ub = BVAR_obj_SIGMA->size[0] * BVAR_obj_SIGMA->size[1];
  for (i = 0; i < loop_ub; i++) {
    A0->data[i] = BVAR_obj_SIGMA->data[i];
  }
  cholesky(A0);
  N = y_mf->size[1];
  /* max ahead forecasts/nowcast */
  /* Demean the initial conditions */
  if (y_mf->size[0] - 3 > y_mf->size[0]) {
    i = 0;
    i1 = 1;
    b_i = -1;
  } else {
    i = y_mf->size[0] - 1;
    i1 = -1;
    b_i = y_mf->size[0] - 4;
  }
  ncols = BVAR_obj_mean_vector_size[1];
  for (jcol = 0; jcol < ncols; jcol++) {
    ibmat = jcol << 2;
    tmp_data[ibmat] = BVAR_obj_mean_vector_data[jcol];
    tmp_data[ibmat + 1] = BVAR_obj_mean_vector_data[jcol];
    tmp_data[ibmat + 2] = BVAR_obj_mean_vector_data[jcol];
    tmp_data[ibmat + 3] = BVAR_obj_mean_vector_data[jcol];
  }
  loop_ub = y_mf->size[1];
  ibmat = div_s32_floor(b_i - i, i1);
  init_lags_size[0] = ibmat + 1;
  init_lags_size[1] = y_mf->size[1];
  for (b_i = 0; b_i < loop_ub; b_i++) {
    for (jcol = 0; jcol <= ibmat; jcol++) {
      init_lags_data_tmp = jcol + 4 * b_i;
      init_lags_data[init_lags_data_tmp] =
          y_mf->data[(i + i1 * jcol) + y_mf->size[0] * b_i] -
          tmp_data[init_lags_data_tmp];
    }
  }
  emxInit_real_T(&unconditional_forecasts, 2);
  /*  Generate a (demeaned) unconditional forecast from the VAR */
  unconditional_forecast(BVAR_obj_A_post, init_lags_data, init_lags_size,
                         unconditional_forecasts);
  /* Demean the hardcoded forecasts */
  cf_size[0] = 6;
  cf_size[1] = (signed char)BVAR_obj_mean_vector_size[1];
  ncols = BVAR_obj_mean_vector_size[1];
  for (jcol = 0; jcol < ncols; jcol++) {
    ibmat = jcol * 6;
    for (init_lags_data_tmp = 0; init_lags_data_tmp < 6; init_lags_data_tmp++) {
      cf_data[ibmat + init_lags_data_tmp] = BVAR_obj_mean_vector_data[jcol];
    }
  }
  ncols = 6 * Hardcoded_forecast_size[1];
  for (i = 0; i < ncols; i++) {
    Hardcoded_forecast_data[i] -= cf_data[i];
  }
  /*  Calculate the difference between the hardcoded forecast and the */
  /*  unconditional forecast to work out what needs to be accounted for by */
  /*  shocks */
  for (i = 0; i < ncols; i++) {
    c_diff_hard_coded_unconditional[i] =
        Hardcoded_forecast_data[i] - unconditional_forecasts->data[i];
  }
  emxFree_real_T(&unconditional_forecasts);
  emxInit_real_T(&IRF, 2);
  /*  Wagganor Zha conditional forecasting starts here */
  calculate_IRF_FEVD(BVAR_obj_A_post, A0, IRF);
  /* construct R matrix and r vector. r is the vector of reduced form forecast
   */
  /* errors. R stacks the IRF to multiply by the structural shocks to give the
   */
  /* conditions r */
  /* q r and R are the notation as per Wagganor-Zha */
  /* codegen */
  /* ; %number of restrictions */
  for (i = 0; i < ncols; i++) {
    b_tmp_data[i] = rtIsNaN(Hardcoded_forecast_data[i]);
  }
  tmp_size[0] = 6;
  tmp_size[1] = Hardcoded_forecast_size[1];
  loop_ub = 6 * Hardcoded_forecast_size[1];
  for (i = 0; i < loop_ub; i++) {
    c_tmp_data[i] = !b_tmp_data[i];
  }
  b_combineVectorElements(c_tmp_data, tmp_size, x_data, x_size);
  ncols = x_size[1];
  if (x_size[1] == 0) {
    q_count = 0.0;
  } else {
    q_count = x_data[0];
    for (ibmat = 2; ibmat <= ncols; ibmat++) {
      q_count += (double)x_data[ibmat - 1];
    }
  }
  emxInit_real_T(&R, 2);
  ncols = (int)q_count;
  i = R->size[0] * R->size[1];
  R->size[0] = (int)q_count;
  R->size[1] = 6 * y_mf->size[1];
  emxEnsureCapacity_real_T(R, i);
  loop_ub = (int)q_count * (6 * y_mf->size[1]);
  for (i = 0; i < loop_ub; i++) {
    R->data[i] = 0.0;
  }
  emxInit_real_T(&r, 1);
  i = r->size[0];
  r->size[0] = (int)q_count;
  emxEnsureCapacity_real_T(r, i);
  for (i = 0; i < ncols; i++) {
    r->data[i] = 0.0;
  }
  q = 0U;
  i = Hardcoded_forecast_size[1];
  emxInit_real_T(&b_r, 2);
  for (jj = 0; jj < 6; jj++) {
    /* loop over horizon */
    for (ii = 0; ii < i; ii++) {
      i1 = jj + 6 * ii;
      if (!rtIsNaN(Hardcoded_forecast_data[i1])) {
        q++;
        /* keep track on constraints */
        r->data[(int)q - 1] = c_diff_hard_coded_unconditional[i1];
        if ((N == 0) || ((N > 0) && (ii + 1 > IRF->size[0]))) {
          i1 = 0;
          b_i = 1;
          jcol = -1;
        } else {
          i1 = ii;
          b_i = N;
          jcol = IRF->size[0] - 1;
        }
        loop_ub = div_s32_floor(jcol - i1, b_i);
        jcol = b_r->size[0] * b_r->size[1];
        b_r->size[0] = loop_ub + 1;
        b_r->size[1] = jj + 1;
        emxEnsureCapacity_real_T(b_r, jcol);
        for (jcol = 0; jcol <= jj; jcol++) {
          for (ncols = 0; ncols <= loop_ub; ncols++) {
            b_r->data[ncols + b_r->size[0] * jcol] =
                IRF->data[(i1 + b_i * ncols) + IRF->size[0] * jcol];
          }
        }
        ncols = (jj + 1) >> 1;
        for (init_lags_data_tmp = 0; init_lags_data_tmp < ncols;
             init_lags_data_tmp++) {
          ibmat = jj - init_lags_data_tmp;
          for (b_i = 0; b_i <= loop_ub; b_i++) {
            q_count = b_r->data[b_i + b_r->size[0] * init_lags_data_tmp];
            b_r->data[b_i + b_r->size[0] * init_lags_data_tmp] =
                b_r->data[b_i + b_r->size[0] * ibmat];
            b_r->data[b_i + b_r->size[0] * ibmat] = q_count;
          }
        }
        loop_ub = b_r->size[0] * b_r->size[1];
        for (i1 = 0; i1 < loop_ub; i1++) {
          R->data[((int)q + R->size[0] * i1) - 1] = b_r->data[i1];
        }
      }
    }
  }
  emxFree_real_T(&b_r);
  emxFree_real_T(&IRF);
  emxInit_real_T(&y, 2);
  /*  Solving out structural shocks (orthogonalization does not matter, see */
  /*  Wagganor-Zha) */
  /*  fun = @(epsilon) epsilon'*epsilon; */
  /*  epsilon0 = randn(maxhor*N,1); */
  /*   */
  /*  opts = optimoptions('fmincon','Algorithm','sqp'); */
  /*  Aeq = R; */
  /*  beq = r; */
  /*  a = []; */
  /*  b = []; */
  /*  epsilon = fmincon(fun,epsilon0,a,b,Aeq,beq,[],[],[],opts); */
  mtimes(R, R, y);
  emxInit_real_T(&F, 2);
  if (y->size[0] < y->size[1]) {
    i = F->size[0] * F->size[1];
    F->size[0] = y->size[1];
    F->size[1] = y->size[0];
    emxEnsureCapacity_real_T(F, i);
    loop_ub = y->size[0];
    for (i = 0; i < loop_ub; i++) {
      ibmat = y->size[1];
      for (i1 = 0; i1 < ibmat; i1++) {
        F->data[i1 + F->size[0] * i] = y->data[i + y->size[0] * i1];
      }
    }
    eml_pinv(F, y);
    i = F->size[0] * F->size[1];
    F->size[0] = y->size[1];
    F->size[1] = y->size[0];
    emxEnsureCapacity_real_T(F, i);
    loop_ub = y->size[0];
    for (i = 0; i < loop_ub; i++) {
      ibmat = y->size[1];
      for (i1 = 0; i1 < ibmat; i1++) {
        F->data[i1 + F->size[0] * i] = y->data[i + y->size[0] * i1];
      }
    }
  } else {
    eml_pinv(y, F);
  }
  emxInit_real_T(&epsilon, 1);
  c_mtimes(F, R, y);
  init_lags_data_tmp = y->size[0] - 1;
  jcol = y->size[1];
  i = epsilon->size[0];
  epsilon->size[0] = y->size[0];
  emxEnsureCapacity_real_T(epsilon, i);
  emxFree_real_T(&R);
  for (b_i = 0; b_i <= init_lags_data_tmp; b_i++) {
    epsilon->data[b_i] = 0.0;
  }
  for (ibmat = 0; ibmat < jcol; ibmat++) {
    ncols = ibmat * y->size[0];
    for (b_i = 0; b_i <= init_lags_data_tmp; b_i++) {
      epsilon->data[b_i] += y->data[ncols + b_i] * r->data[ibmat];
    }
  }
  /* solve for reduced form shocks */
  init_lags_data_tmp = A0->size[0] - 1;
  jcol = A0->size[1];
  emxInit_real_T(&B, 2);
  for (jj = 0; jj < 6; jj++) {
    i = jj * N;
    i1 = (jj + 1) * N;
    if (i + 1 > i1) {
      i = 0;
      i1 = 0;
    }
    b_i = B->size[0] * B->size[1];
    B->size[0] = 1;
    loop_ub = i1 - i;
    B->size[1] = loop_ub;
    emxEnsureCapacity_real_T(B, b_i);
    for (i1 = 0; i1 < loop_ub; i1++) {
      B->data[i1] = epsilon->data[i + i1];
    }
    i = r->size[0];
    r->size[0] = A0->size[0];
    emxEnsureCapacity_real_T(r, i);
    for (b_i = 0; b_i <= init_lags_data_tmp; b_i++) {
      r->data[b_i] = 0.0;
    }
    for (ibmat = 0; ibmat < jcol; ibmat++) {
      ncols = ibmat * A0->size[0];
      for (b_i = 0; b_i <= init_lags_data_tmp; b_i++) {
        r->data[b_i] += A0->data[ncols + b_i] * B->data[ibmat];
      }
    }
    loop_ub = r->size[0];
    for (i = 0; i < loop_ub; i++) {
      ehat_data[jj + 6 * i] = r->data[i];
    }
  }
  emxFree_real_T(&B);
  emxInit_real_T(&conditional_forecasts_demeaned, 2);
  /*  Calculate the demeaned conditional forecast */
  /*  Calculates conditional of VAR by iterating */
  /*  phi       VAR coefficients (without constant) */
  /*  X         Initial conditions */
  /*  hor       The number of step ahead forecast */
  /*  ehat      the solved sequence of reduced form shock (you need to do */
  /*            Wagganor-Zha to get this solved sequence */
  /*  stack X where the column is each variable, the first lag in first row,
   * second */
  /*  lag second row etc */
  p = (double)BVAR_obj_A_post->size[0] / (double)BVAR_obj_A_post->size[1];
  i = conditional_forecasts_demeaned->size[0] *
      conditional_forecasts_demeaned->size[1];
  conditional_forecasts_demeaned->size[0] = 6;
  conditional_forecasts_demeaned->size[1] = BVAR_obj_A_post->size[1];
  emxEnsureCapacity_real_T(conditional_forecasts_demeaned, i);
  q_count = (double)BVAR_obj_A_post->size[1] * (p - 1.0);
  if (q_count < 0.0) {
    q_count = 0.0;
  }
  ncols = (int)q_count;
  i = A0->size[0] * A0->size[1];
  A0->size[0] = (int)q_count;
  A0->size[1] = (int)q_count;
  emxEnsureCapacity_real_T(A0, i);
  loop_ub = (int)q_count * (int)q_count;
  for (i = 0; i < loop_ub; i++) {
    A0->data[i] = 0.0;
  }
  if ((int)q_count > 0) {
    for (ibmat = 0; ibmat < ncols; ibmat++) {
      A0->data[ibmat + A0->size[0] * ibmat] = 1.0;
    }
  }
  if ((A0->size[0] != 0) && (A0->size[1] != 0)) {
    init_lags_data_tmp = A0->size[0];
  } else if (((int)((double)BVAR_obj_A_post->size[1] * (p - 1.0)) != 0) &&
             (BVAR_obj_A_post->size[1] != 0)) {
    init_lags_data_tmp = (int)((double)BVAR_obj_A_post->size[1] * (p - 1.0));
  } else {
    init_lags_data_tmp = A0->size[0];
    if ((int)((double)BVAR_obj_A_post->size[1] * (p - 1.0)) > A0->size[0]) {
      init_lags_data_tmp = (int)((double)BVAR_obj_A_post->size[1] * (p - 1.0));
    }
  }
  empty_non_axis_sizes = (init_lags_data_tmp == 0);
  if (empty_non_axis_sizes || ((A0->size[0] != 0) && (A0->size[1] != 0))) {
    ncols = A0->size[1];
  } else {
    ncols = 0;
  }
  if (empty_non_axis_sizes ||
      (((int)((double)BVAR_obj_A_post->size[1] * (p - 1.0)) != 0) &&
       (BVAR_obj_A_post->size[1] != 0))) {
    ibmat = BVAR_obj_A_post->size[1];
  } else {
    ibmat = 0;
  }
  i = y->size[0] * y->size[1];
  y->size[0] = init_lags_data_tmp;
  y->size[1] = ncols + ibmat;
  emxEnsureCapacity_real_T(y, i);
  for (i = 0; i < ncols; i++) {
    for (i1 = 0; i1 < init_lags_data_tmp; i1++) {
      y->data[i1 + y->size[0] * i] = A0->data[i1 + init_lags_data_tmp * i];
    }
  }
  for (i = 0; i < ibmat; i++) {
    for (i1 = 0; i1 < init_lags_data_tmp; i1++) {
      y->data[i1 + y->size[0] * (i + ncols)] = 0.0;
    }
  }
  i = A0->size[0] * A0->size[1];
  A0->size[0] = BVAR_obj_A_post->size[1];
  A0->size[1] = BVAR_obj_A_post->size[0];
  emxEnsureCapacity_real_T(A0, i);
  loop_ub = BVAR_obj_A_post->size[0];
  for (i = 0; i < loop_ub; i++) {
    ibmat = BVAR_obj_A_post->size[1];
    for (i1 = 0; i1 < ibmat; i1++) {
      A0->data[i1 + A0->size[0] * i] =
          BVAR_obj_A_post->data[i + BVAR_obj_A_post->size[0] * i1];
    }
  }
  if ((A0->size[0] != 0) && (A0->size[1] != 0)) {
    init_lags_data_tmp = A0->size[1];
  } else if ((y->size[0] != 0) && (y->size[1] != 0)) {
    init_lags_data_tmp = y->size[1];
  } else {
    init_lags_data_tmp = A0->size[1];
    if (y->size[1] > A0->size[1]) {
      init_lags_data_tmp = y->size[1];
    }
  }
  empty_non_axis_sizes = (init_lags_data_tmp == 0);
  if (empty_non_axis_sizes || ((A0->size[0] != 0) && (A0->size[1] != 0))) {
    ncols = A0->size[0];
  } else {
    ncols = 0;
  }
  if (empty_non_axis_sizes || ((y->size[0] != 0) && (y->size[1] != 0))) {
    ibmat = y->size[0];
  } else {
    ibmat = 0;
  }
  i = F->size[0] * F->size[1];
  F->size[0] = ncols + ibmat;
  F->size[1] = init_lags_data_tmp;
  emxEnsureCapacity_real_T(F, i);
  for (i = 0; i < init_lags_data_tmp; i++) {
    for (i1 = 0; i1 < ncols; i1++) {
      F->data[i1 + F->size[0] * i] = A0->data[i1 + ncols * i];
    }
  }
  emxFree_real_T(&A0);
  for (i = 0; i < init_lags_data_tmp; i++) {
    for (i1 = 0; i1 < ibmat; i1++) {
      F->data[(i1 + ncols) + F->size[0] * i] = y->data[i1 + ibmat * i];
    }
  }
  emxFree_real_T(&y);
  ncols = init_lags_size[1];
  loop_ub = init_lags_size[1];
  for (i = 0; i < 4; i++) {
    for (i1 = 0; i1 < loop_ub; i1++) {
      d_tmp_data[i1 + ncols * i] = init_lags_data[i + 4 * i1];
    }
  }
  i = r->size[0];
  loop_ub = init_lags_size[1] << 2;
  r->size[0] = loop_ub;
  emxEnsureCapacity_real_T(r, i);
  for (i = 0; i < loop_ub; i++) {
    r->data[i] = d_tmp_data[i];
  }
  init_lags_data_tmp = F->size[0] - 1;
  jcol = F->size[1];
  if (1 > BVAR_obj_A_post->size[1]) {
    loop_ub = 0;
  } else {
    loop_ub = BVAR_obj_A_post->size[1];
  }
  for (jj = 0; jj < 6; jj++) {
    i = epsilon->size[0];
    epsilon->size[0] = F->size[0];
    emxEnsureCapacity_real_T(epsilon, i);
    for (b_i = 0; b_i <= init_lags_data_tmp; b_i++) {
      epsilon->data[b_i] = 0.0;
    }
    for (ibmat = 0; ibmat < jcol; ibmat++) {
      ncols = ibmat * F->size[0];
      for (b_i = 0; b_i <= init_lags_data_tmp; b_i++) {
        epsilon->data[b_i] += F->data[ncols + b_i] * r->data[ibmat];
      }
    }
    ncols = conditional_forecasts_demeaned->size[1];
    for (i = 0; i < loop_ub; i++) {
      epsilon_data[i] = epsilon->data[i] + ehat_data[jj + 6 * i];
    }
    for (i = 0; i < ncols; i++) {
      conditional_forecasts_demeaned->data[jj + 6 * i] = epsilon_data[i];
    }
    /* adding constant adn shocks   */
    i = r->size[0] - BVAR_obj_A_post->size[1];
    if (1 > i) {
      ibmat = 0;
    } else {
      ibmat = i;
    }
    ncols = conditional_forecasts_demeaned->size[1];
    i = epsilon->size[0];
    epsilon->size[0] = conditional_forecasts_demeaned->size[1] + ibmat;
    emxEnsureCapacity_real_T(epsilon, i);
    for (i = 0; i < ncols; i++) {
      epsilon->data[i] = conditional_forecasts_demeaned->data[jj + 6 * i];
    }
    for (i = 0; i < ibmat; i++) {
      epsilon->data[i + ncols] = r->data[i];
    }
    i = r->size[0];
    r->size[0] = epsilon->size[0];
    emxEnsureCapacity_real_T(r, i);
    ibmat = epsilon->size[0];
    for (i = 0; i < ibmat; i++) {
      r->data[i] = epsilon->data[i];
    }
  }
  emxFree_real_T(&F);
  emxFree_real_T(&epsilon);
  emxFree_real_T(&r);
  /* Add the mean back to the demeaned forecast */
  loop_ub = 6 * conditional_forecasts_demeaned->size[1];
  cf_size[0] = 6;
  cf_size[1] = conditional_forecasts_demeaned->size[1];
  for (i = 0; i < loop_ub; i++) {
    cf_data[i] += conditional_forecasts_demeaned->data[i];
  }
  emxFree_real_T(&conditional_forecasts_demeaned);
  /*  Calculate the Output gap based on the actual data and the conditional */
  /*  forecast */
  if ((y_mf->size[0] != 0) && (y_mf->size[1] != 0)) {
    init_lags_data_tmp = y_mf->size[1];
  } else if (cf_size[1] != 0) {
    init_lags_data_tmp = cf_size[1];
  } else {
    init_lags_data_tmp = y_mf->size[1];
  }
  empty_non_axis_sizes = (init_lags_data_tmp == 0);
  if (empty_non_axis_sizes || ((y_mf->size[0] != 0) && (y_mf->size[1] != 0))) {
    ncols = y_mf->size[0];
  } else {
    ncols = 0;
  }
  if (empty_non_axis_sizes || (cf_size[1] != 0)) {
    ibmat = 6;
  } else {
    ibmat = 0;
  }
  emxInit_real_T(&b_y_mf, 2);
  i = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = ncols + ibmat;
  b_y_mf->size[1] = init_lags_data_tmp;
  emxEnsureCapacity_real_T(b_y_mf, i);
  for (i = 0; i < init_lags_data_tmp; i++) {
    for (i1 = 0; i1 < ncols; i1++) {
      b_y_mf->data[i1 + b_y_mf->size[0] * i] = y_mf->data[i1 + ncols * i];
    }
  }
  for (i = 0; i < init_lags_data_tmp; i++) {
    for (i1 = 0; i1 < ibmat; i1++) {
      b_y_mf->data[(i1 + ncols) + b_y_mf->size[0] * i] =
          cf_data[i1 + ibmat * i];
    }
  }
  BN_state_space(b_y_mf, BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size,
                 BVAR_obj_A_post, y_mf->size[1], Scenario_gap);
  /* Convert log deviation to percentage deviation */
  /*  Convert log deviation to percentage deviation */
  loop_ub = Scenario_gap->size[0];
  emxFree_real_T(&b_y_mf);
  for (i = 0; i < loop_ub; i++) {
    Scenario_gap->data[i] /= 100.0;
  }
  ncols = Scenario_gap->size[0];
  for (ibmat = 0; ibmat < ncols; ibmat++) {
    Scenario_gap->data[ibmat] = exp(Scenario_gap->data[ibmat]);
  }
  loop_ub = Scenario_gap->size[0];
  for (i = 0; i < loop_ub; i++) {
    Scenario_gap->data[i] = 100.0 * (Scenario_gap->data[i] - 1.0);
  }
}

/*
 * File trailer for scenario_nowcast.c
 *
 * [EOF]
 */
