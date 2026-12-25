/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * scenario_nowcast.c
 *
 * Code generation for function 'scenario_nowcast'
 *
 */

/* Include files */
#include "scenario_nowcast.h"
#include "BN_state_space.h"
#include "calculate_IRF_FEVD.h"
#include "chol.h"
#include "combineVectorElements.h"
#include "conditional_forecast.h"
#include "exp.h"
#include "fliplr.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_rtwutil.h"
#include "gap_calc_types.h"
#include "pinv.h"
#include "repmat.h"
#include "rt_nonfinite.h"
#include "sum.h"
#include "unconditional_forecast.h"
#include "rt_nonfinite.h"

/* Function Declarations */
static void b_minus(double in1_data[], int in1_size[2], const double in2_data[],
                    const int in2_size[2]);

static void binary_expand_op_10(double in1_data[], int in1_size[2],
                                const emxArray_real_T *in2, int in3, int in4,
                                int in5);

static void c_minus(double in1_data[], int in1_size[2], const double in2_data[],
                    const int in2_size[2]);

static void plus(double in1_data[], int in1_size[2], const double in2_data[],
                 const int in2_size[2]);

/* Function Definitions */
static void b_minus(double in1_data[], int in1_size[2], const double in2_data[],
                    const int in2_size[2])
{
  double b_in2_data[744];
  int i;
  int i1;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  if (in1_size[1] == 1) {
    loop_ub = in2_size[1];
  } else {
    loop_ub = in1_size[1];
  }
  stride_0_1 = (in2_size[1] != 1);
  stride_1_1 = (in1_size[1] != 1);
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      b_in2_data[i1 + 6 * i] = in2_data[i1 + 6 * (i * stride_0_1)] -
                               in1_data[i1 + 6 * (i * stride_1_1)];
    }
  }
  in1_size[0] = 6;
  in1_size[1] = loop_ub;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      stride_0_1 = i1 + 6 * i;
      in1_data[stride_0_1] = b_in2_data[stride_0_1];
    }
  }
}

static void binary_expand_op_10(double in1_data[], int in1_size[2],
                                const emxArray_real_T *in2, int in3, int in4,
                                int in5)
{
  double b_in2_data[244];
  const double *in2_data;
  int i;
  int loop_ub;
  int stride_0_0;
  int stride_0_1;
  int stride_1_1;
  in2_data = in2->data;
  if (in1_size[1] == 1) {
    loop_ub = in2->size[1];
  } else {
    loop_ub = in1_size[1];
  }
  stride_0_0 = (div_s32(in5 - in3, in4) + 1 != 1);
  stride_0_1 = (in2->size[1] != 1);
  stride_1_1 = (in1_size[1] != 1);
  for (i = 0; i < loop_ub; i++) {
    int b_in2_tmp;
    int in2_tmp;
    in2_tmp = i * stride_0_1;
    b_in2_tmp = i * stride_1_1;
    b_in2_data[4 * i] =
        in2_data[in3 + in2->size[0] * in2_tmp] - in1_data[4 * b_in2_tmp];
    b_in2_data[4 * i + 1] =
        in2_data[(in3 + in4 * stride_0_0) + in2->size[0] * in2_tmp] -
        in1_data[4 * b_in2_tmp + 1];
    b_in2_data[4 * i + 2] =
        in2_data[(in3 + in4 * (stride_0_0 << 1)) + in2->size[0] * in2_tmp] -
        in1_data[4 * b_in2_tmp + 2];
    b_in2_data[4 * i + 3] =
        in2_data[(in3 + in4 * (3 * stride_0_0)) + in2->size[0] * in2_tmp] -
        in1_data[4 * b_in2_tmp + 3];
  }
  in1_size[0] = 4;
  in1_size[1] = loop_ub;
  for (i = 0; i < loop_ub; i++) {
    in1_data[4 * i] = b_in2_data[4 * i];
    stride_0_0 = 4 * i + 1;
    in1_data[stride_0_0] = b_in2_data[stride_0_0];
    stride_0_0 = 4 * i + 2;
    in1_data[stride_0_0] = b_in2_data[stride_0_0];
    stride_0_0 = 4 * i + 3;
    in1_data[stride_0_0] = b_in2_data[stride_0_0];
  }
}

static void c_minus(double in1_data[], int in1_size[2], const double in2_data[],
                    const int in2_size[2])
{
  double b_in1_data[366];
  int i;
  int i1;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  if (in2_size[1] == 1) {
    loop_ub = in1_size[1];
  } else {
    loop_ub = in2_size[1];
  }
  stride_0_1 = (in1_size[1] != 1);
  stride_1_1 = (in2_size[1] != 1);
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      b_in1_data[i1 + 6 * i] = in1_data[i1 + 6 * (i * stride_0_1)] -
                               in2_data[i1 + 6 * (i * stride_1_1)];
    }
  }
  in1_size[0] = 6;
  in1_size[1] = loop_ub;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      stride_0_1 = i1 + 6 * i;
      in1_data[stride_0_1] = b_in1_data[stride_0_1];
    }
  }
}

static void plus(double in1_data[], int in1_size[2], const double in2_data[],
                 const int in2_size[2])
{
  double b_in1_data[744];
  int i;
  int i1;
  int loop_ub;
  int stride_0_1;
  int stride_1_1;
  if (in2_size[1] == 1) {
    loop_ub = in1_size[1];
  } else {
    loop_ub = in2_size[1];
  }
  stride_0_1 = (in1_size[1] != 1);
  stride_1_1 = (in2_size[1] != 1);
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      b_in1_data[i1 + 6 * i] = in1_data[i1 + 6 * (i * stride_0_1)] +
                               in2_data[i1 + 6 * (i * stride_1_1)];
    }
  }
  in1_size[0] = 6;
  in1_size[1] = loop_ub;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      stride_0_1 = i1 + 6 * i;
      in1_data[stride_0_1] = b_in1_data[stride_0_1];
    }
  }
}

void scenario_nowcast(const emxArray_real_T *y_mf,
                      double Hardcoded_forecast_data[],
                      int Hardcoded_forecast_size[2],
                      const double BVAR_obj_mean_vector_data[],
                      const int BVAR_obj_mean_vector_size[2],
                      const emxArray_real_T *BVAR_obj_A_post,
                      const emxArray_real_T *BVAR_obj_SIGMA,
                      emxArray_real_T *Scenario_gap, double cf_data[],
                      int cf_size[2])
{
  emxArray_real_T *A0;
  emxArray_real_T *IRF;
  emxArray_real_T *R;
  emxArray_real_T *b_A0;
  emxArray_real_T *b_R;
  emxArray_real_T *b_r;
  emxArray_real_T *b_y_mf;
  emxArray_real_T *r;
  emxArray_real_T *r1;
  emxArray_real_T *y;
  double unconditional_forecasts_data[744];
  double tmp_data[366];
  double init_lags_data[244];
  double ehat_data[186];
  double d_tmp_data[61];
  const double *BVAR_obj_SIGMA_data;
  const double *y_mf_data;
  double q_count;
  double *A0_data;
  double *IRF_data;
  double *R_data;
  double *b_R_data;
  double *r_data;
  double *y_data;
  int c_tmp_data[61];
  int init_lags_size[2];
  int tmp_size[2];
  int unconditional_forecasts_size[2];
  int N;
  int b_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int ii;
  int init_lags_data_tmp;
  int input_sizes_idx_0;
  int jj;
  int loop_ub;
  unsigned int q;
  int r_idx_0;
  signed char sizes_idx_0;
  bool b_tmp_data[366];
  bool empty_non_axis_sizes;
  BVAR_obj_SIGMA_data = BVAR_obj_SIGMA->data;
  y_mf_data = y_mf->data;
  /*  Estimates the output gap based on conditional forecast as per Wagganor-Zha
   */
  /*  INPUTS */
  /*  y_mf                  the data stacked in the way in our paper (there
   * should be */
  /*                        no NaNs here */
  /*  Hardcoded_forecast    The specified conditional forecast */
  /*  BVAR_obj              Bunch of BVAR estimates from Bayes MF_BN */
  /*  p                     number of lags */
  /*  OUTPUTS */
  /*  Scenario_gap          The output gap for the whole sample + the */
  /*                        nowcast/forecast period */
  /*  cf                    The conditional forecast. Must coincide with */
  /*                        Hardcoded_forecast if the latter is specified. */
  /*  */
  emxInit_real_T(&A0, 2);
  loop_ub = A0->size[0] * A0->size[1];
  A0->size[0] = BVAR_obj_SIGMA->size[0];
  A0->size[1] = BVAR_obj_SIGMA->size[1];
  emxEnsureCapacity_real_T(A0, loop_ub);
  A0_data = A0->data;
  loop_ub = BVAR_obj_SIGMA->size[0] * BVAR_obj_SIGMA->size[1];
  for (i = 0; i < loop_ub; i++) {
    A0_data[i] = BVAR_obj_SIGMA_data[i];
  }
  chol(A0);
  A0_data = A0->data;
  N = y_mf->size[1];
  /* max ahead forecasts/nowcast */
  /* Demean the initial conditions */
  if (y_mf->size[0] - 3 > y_mf->size[0]) {
    input_sizes_idx_0 = 0;
    r_idx_0 = 1;
    loop_ub = -1;
  } else {
    input_sizes_idx_0 = y_mf->size[0] - 1;
    r_idx_0 = -1;
    loop_ub = y_mf->size[0] - 4;
  }
  d_repmat(BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size, init_lags_data,
           init_lags_size);
  i1 = loop_ub - input_sizes_idx_0;
  if ((div_s32(i1, r_idx_0) + 1 == 4) && (y_mf->size[1] == init_lags_size[1])) {
    init_lags_size[0] = div_s32(i1, r_idx_0) + 1;
    init_lags_size[1] = y_mf->size[1];
    for (i = 0; i < N; i++) {
      loop_ub = div_s32(i1, r_idx_0);
      for (jj = 0; jj <= loop_ub; jj++) {
        init_lags_data_tmp = jj + 4 * i;
        init_lags_data[init_lags_data_tmp] =
            y_mf_data[(input_sizes_idx_0 + r_idx_0 * jj) + y_mf->size[0] * i] -
            init_lags_data[init_lags_data_tmp];
      }
    }
  } else {
    binary_expand_op_10(init_lags_data, init_lags_size, y_mf, input_sizes_idx_0,
                        r_idx_0, loop_ub);
  }
  /*  Generate a (demeaned) unconditional forecast from the VAR */
  unconditional_forecast(BVAR_obj_A_post, init_lags_data, init_lags_size,
                         unconditional_forecasts_data,
                         unconditional_forecasts_size);
  /* Demean the hardcoded forecasts */
  e_repmat(BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size, tmp_data,
           tmp_size);
  if (Hardcoded_forecast_size[1] == tmp_size[1]) {
    loop_ub = 6 * Hardcoded_forecast_size[1];
    for (i = 0; i < loop_ub; i++) {
      Hardcoded_forecast_data[i] -= tmp_data[i];
    }
  } else {
    c_minus(Hardcoded_forecast_data, Hardcoded_forecast_size, tmp_data,
            tmp_size);
  }
  /*  Calculate the difference between the hardcoded forecast and the */
  /*  unconditional forecast to work out what needs to be accounted for by */
  /*  shocks */
  if (Hardcoded_forecast_size[1] == unconditional_forecasts_size[1]) {
    loop_ub = 6 * Hardcoded_forecast_size[1];
    for (i = 0; i < loop_ub; i++) {
      unconditional_forecasts_data[i] =
          Hardcoded_forecast_data[i] - unconditional_forecasts_data[i];
    }
  } else {
    b_minus(unconditional_forecasts_data, unconditional_forecasts_size,
            Hardcoded_forecast_data, Hardcoded_forecast_size);
  }
  /*  Wagganor Zha conditional forecasting starts here */
  emxInit_real_T(&IRF, 2);
  calculate_IRF_FEVD(BVAR_obj_A_post, A0, IRF);
  IRF_data = IRF->data;
  /* construct R matrix and r vector. r is the vector of reduced form forecast
   */
  /* errors. R stacks the IRF to multiply by the structural shocks to give the
   */
  /* conditions r */
  /* q r and R are the notation as per Wagganor-Zha */
  /* codegen */
  /* ; %number of restrictions */
  i1 = Hardcoded_forecast_size[1];
  unconditional_forecasts_size[1] = Hardcoded_forecast_size[1];
  loop_ub = 6 * Hardcoded_forecast_size[1];
  for (i = 0; i < loop_ub; i++) {
    b_tmp_data[i] = !rtIsNaN(Hardcoded_forecast_data[i]);
  }
  b_combineVectorElements(b_tmp_data, unconditional_forecasts_size, c_tmp_data,
                          cf_size);
  loop_ub = cf_size[1];
  for (i = 0; i < loop_ub; i++) {
    d_tmp_data[i] = c_tmp_data[i];
  }
  q_count = sum(d_tmp_data, cf_size);
  emxInit_real_T(&R, 2);
  b_loop_ub = (int)q_count;
  loop_ub = R->size[0] * R->size[1];
  R->size[0] = (int)q_count;
  i2 = 6 * y_mf->size[1];
  R->size[1] = i2;
  emxEnsureCapacity_real_T(R, loop_ub);
  R_data = R->data;
  loop_ub = (int)q_count * i2;
  for (i = 0; i < loop_ub; i++) {
    R_data[i] = 0.0;
  }
  emxInit_real_T(&r, 1);
  loop_ub = r->size[0];
  r->size[0] = b_loop_ub;
  emxEnsureCapacity_real_T(r, loop_ub);
  r_data = r->data;
  for (i = 0; i < b_loop_ub; i++) {
    r_data[i] = 0.0;
  }
  q = 0U;
  emxInit_real_T(&b_r, 2);
  for (jj = 0; jj < 6; jj++) {
    /* loop over horizon */
    for (ii = 0; ii < i1; ii++) {
      loop_ub = jj + 6 * ii;
      if (!rtIsNaN(Hardcoded_forecast_data[loop_ub])) {
        q++;
        /* keep track on constraints */
        r_data[(int)q - 1] = unconditional_forecasts_data[loop_ub];
        if ((N == 0) || ((N > 0) && (ii + 1 > IRF->size[0]))) {
          input_sizes_idx_0 = 0;
          r_idx_0 = 1;
          loop_ub = -1;
        } else {
          input_sizes_idx_0 = ii;
          r_idx_0 = N;
          loop_ub = IRF->size[0] - 1;
        }
        init_lags_data_tmp = loop_ub - input_sizes_idx_0;
        loop_ub = b_r->size[0] * b_r->size[1];
        b_r->size[0] = div_s32(init_lags_data_tmp, r_idx_0) + 1;
        b_r->size[1] = jj + 1;
        emxEnsureCapacity_real_T(b_r, loop_ub);
        y_data = b_r->data;
        for (i = 0; i <= jj; i++) {
          loop_ub = div_s32(init_lags_data_tmp, r_idx_0);
          for (i3 = 0; i3 <= loop_ub; i3++) {
            y_data[i3 + b_r->size[0] * i] =
                IRF_data[(input_sizes_idx_0 + r_idx_0 * i3) + IRF->size[0] * i];
          }
        }
        fliplr(b_r);
        y_data = b_r->data;
        loop_ub = N * (jj + 1);
        for (i = 0; i < loop_ub; i++) {
          R_data[((int)q + R->size[0] * i) - 1] = y_data[i];
        }
      }
    }
  }
  emxFree_real_T(&b_r);
  emxFree_real_T(&IRF);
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
  emxInit_real_T(&b_R, 2);
  loop_ub = b_R->size[0] * b_R->size[1];
  b_R->size[0] = i2;
  b_R->size[1] = i2;
  emxEnsureCapacity_real_T(b_R, loop_ub);
  b_R_data = b_R->data;
  for (i = 0; i < i2; i++) {
    for (jj = 0; jj < i2; jj++) {
      q_count = 0.0;
      for (i3 = 0; i3 < b_loop_ub; i3++) {
        q_count += R_data[i3 + R->size[0] * jj] * R_data[i3 + R->size[0] * i];
      }
      b_R_data[jj + b_R->size[0] * i] = q_count;
    }
  }
  emxInit_real_T(&r1, 2);
  pinv(b_R, r1);
  IRF_data = r1->data;
  input_sizes_idx_0 = r1->size[0];
  init_lags_data_tmp = r1->size[1];
  loop_ub = b_R->size[0] * b_R->size[1];
  b_R->size[0] = r1->size[0];
  b_R->size[1] = b_loop_ub;
  emxEnsureCapacity_real_T(b_R, loop_ub);
  b_R_data = b_R->data;
  for (i3 = 0; i3 < b_loop_ub; i3++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      b_R_data[i + b_R->size[0] * i3] = 0.0;
    }
    for (i = 0; i < init_lags_data_tmp; i++) {
      q_count = R_data[i3 + R->size[0] * i];
      for (jj = 0; jj < input_sizes_idx_0; jj++) {
        b_R_data[jj + b_R->size[0] * i3] +=
            IRF_data[jj + r1->size[0] * i] * q_count;
      }
    }
  }
  emxFree_real_T(&R);
  emxInit_real_T(&y, 1);
  loop_ub = y->size[0];
  y->size[0] = r1->size[0];
  emxFree_real_T(&r1);
  emxEnsureCapacity_real_T(y, loop_ub);
  y_data = y->data;
  for (i = 0; i < input_sizes_idx_0; i++) {
    y_data[i] = 0.0;
  }
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < input_sizes_idx_0; jj++) {
      y_data[jj] += b_R_data[jj + b_R->size[0] * i] * r_data[i];
    }
  }
  emxFree_real_T(&b_R);
  unconditional_forecasts_size[1] = y_mf->size[1];
  /* solve for reduced form shocks */
  input_sizes_idx_0 = A0->size[0];
  r_idx_0 = A0->size[1];
  emxInit_real_T(&b_A0, 2);
  for (jj = 0; jj < 6; jj++) {
    init_lags_data_tmp = jj * N;
    if (init_lags_data_tmp + 1 > (jj + 1) * N) {
      init_lags_data_tmp = 0;
    }
    loop_ub = r->size[0];
    r->size[0] = input_sizes_idx_0;
    emxEnsureCapacity_real_T(r, loop_ub);
    r_data = r->data;
    for (i = 0; i < input_sizes_idx_0; i++) {
      r_data[i] = 0.0;
    }
    for (i = 0; i < r_idx_0; i++) {
      q_count = y_data[init_lags_data_tmp + i];
      for (i3 = 0; i3 < input_sizes_idx_0; i3++) {
        r_data[i3] += A0_data[i3 + A0->size[0] * i] * q_count;
      }
    }
    loop_ub = b_A0->size[0] * b_A0->size[1];
    b_A0->size[0] = 1;
    b_A0->size[1] = input_sizes_idx_0;
    emxEnsureCapacity_real_T(b_A0, loop_ub);
    IRF_data = b_A0->data;
    for (i = 0; i < input_sizes_idx_0; i++) {
      IRF_data[i] = r_data[i];
    }
    for (i = 0; i < N; i++) {
      ehat_data[jj + 6 * i] = IRF_data[i];
    }
  }
  emxFree_real_T(&b_A0);
  emxFree_real_T(&y);
  emxFree_real_T(&r);
  emxFree_real_T(&A0);
  /*  Calculate the demeaned conditional forecast */
  conditional_forecast(BVAR_obj_A_post, init_lags_data, init_lags_size,
                       ehat_data, unconditional_forecasts_size, cf_data,
                       cf_size);
  /* Add the mean back to the demeaned forecast */
  if (cf_size[1] == tmp_size[1]) {
    loop_ub = 6 * cf_size[1];
    cf_size[0] = 6;
    for (i = 0; i < loop_ub; i++) {
      cf_data[i] += tmp_data[i];
    }
  } else {
    plus(cf_data, cf_size, tmp_data, tmp_size);
  }
  /*  Calculate the Output gap based on the actual data and the conditional */
  /*  forecast */
  if (y_mf->size[1] != 0) {
    init_lags_data_tmp = y_mf->size[1];
  } else if (cf_size[1] != 0) {
    init_lags_data_tmp = cf_size[1];
  } else {
    init_lags_data_tmp = 0;
  }
  empty_non_axis_sizes = (init_lags_data_tmp == 0);
  if (empty_non_axis_sizes || (y_mf->size[1] != 0)) {
    input_sizes_idx_0 = y_mf->size[0];
  } else {
    input_sizes_idx_0 = 0;
  }
  if (empty_non_axis_sizes || (cf_size[1] != 0)) {
    sizes_idx_0 = 6;
  } else {
    sizes_idx_0 = 0;
  }
  r_idx_0 = sizes_idx_0;
  emxInit_real_T(&b_y_mf, 2);
  loop_ub = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = input_sizes_idx_0 + sizes_idx_0;
  b_y_mf->size[1] = init_lags_data_tmp;
  emxEnsureCapacity_real_T(b_y_mf, loop_ub);
  IRF_data = b_y_mf->data;
  for (jj = 0; jj < init_lags_data_tmp; jj++) {
    for (i = 0; i < input_sizes_idx_0; i++) {
      IRF_data[i + b_y_mf->size[0] * jj] =
          y_mf_data[i + input_sizes_idx_0 * jj];
    }
    loop_ub = sizes_idx_0;
    for (i = 0; i < loop_ub; i++) {
      IRF_data[(i + input_sizes_idx_0) + b_y_mf->size[0] * jj] =
          cf_data[i + r_idx_0 * jj];
    }
  }
  BN_state_space(b_y_mf, BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size,
                 BVAR_obj_A_post, y_mf->size[1], Scenario_gap);
  IRF_data = Scenario_gap->data;
  emxFree_real_T(&b_y_mf);
  /* Convert log deviation to percentage deviation */
  /*  Convert log deviation to percentage deviation */
  loop_ub = Scenario_gap->size[0];
  for (i = 0; i < loop_ub; i++) {
    IRF_data[i] /= 100.0;
  }
  b_exp(Scenario_gap);
  IRF_data = Scenario_gap->data;
  loop_ub = Scenario_gap->size[0];
  for (i = 0; i < loop_ub; i++) {
    IRF_data[i] = 100.0 * (IRF_data[i] - 1.0);
  }
}

/* End of code generation (scenario_nowcast.c) */
