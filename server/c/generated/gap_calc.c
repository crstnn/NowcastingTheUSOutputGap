/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * gap_calc.c
 *
 * Code generation for function 'gap_calc'
 *
 */

/* Include files */
#include "gap_calc.h"
#include "BN_state_space.h"
#include "Bayes_MF_BN.h"
#include "combineVectorElements.h"
#include "exp.h"
#include "findHelper.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "getdata2.h"
#include "minOrMax.h"
#include "rt_nonfinite.h"
#include "scenario_nowcast.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void gap_calc(const emxArray_real_T *GDPC1, const emxArray_real_T *FEDFUNDS,
              const emxArray_real_T *UMCSENT, const emxArray_real_T *U2RATE,
              const emxArray_real_T *CPIAUCSL, const emxArray_real_T *INDPRO,
              const emxArray_real_T *HOUST, const emxArray_real_T *SP500,
              const emxArray_real_T *BAA, const emxArray_real_T *AAA,
              const emxArray_real_T *DGS10, const emxArray_real_T *DGS1,
              emxArray_real_T *ret_val)
{
  emxArray_boolean_T *r;
  emxArray_boolean_T *r4;
  emxArray_int32_T *r2;
  emxArray_real_T *BVAR_obj_A_post;
  emxArray_real_T *BVAR_obj_SIGMA;
  emxArray_real_T *BVAR_obj_X;
  emxArray_real_T *BVAR_obj_resid;
  emxArray_real_T *BVAR_obj_y;
  emxArray_real_T *b_AAA;
  emxArray_real_T *b_BAA;
  emxArray_real_T *b_CPIAUCSL;
  emxArray_real_T *b_DGS1;
  emxArray_real_T *b_DGS10;
  emxArray_real_T *b_HOUST;
  emxArray_real_T *b_INDPRO;
  emxArray_real_T *b_SP500;
  emxArray_real_T *b_U2RATE;
  emxArray_real_T *b_UMCSENT;
  emxArray_real_T *b_y_mf;
  emxArray_real_T *c_y_mf;
  emxArray_real_T *gap;
  emxArray_real_T *rawdata;
  emxArray_real_T *y_mf;
  double cf_data[744];
  double tmp_data[366];
  double Hardcoded_forecast_data[186];
  double BVAR_obj_mean_vector_data[61];
  const double *AAA_data;
  const double *BAA_data;
  const double *CPIAUCSL_data;
  const double *DGS10_data;
  const double *DGS1_data;
  const double *FEDFUNDS_data;
  const double *HOUST_data;
  const double *INDPRO_data;
  const double *SP500_data;
  const double *U2RATE_data;
  const double *UMCSENT_data;
  double ind_end_estimation;
  double index_completed_quarter;
  double *b_UMCSENT_data;
  double *gap_data;
  double *ret_val_data;
  int BVAR_obj_mean_vector_size[2];
  int tmp_size[2];
  int unusedExpr[2];
  int Hardcoded_forecast_size_idx_1;
  int b_loop_ub;
  int c_loop_ub;
  int d_loop_ub;
  int e_loop_ub;
  int f_loop_ub;
  int i;
  int i1;
  int loop_ub;
  int *r3;
  bool *r1;
  DGS1_data = DGS1->data;
  DGS10_data = DGS10->data;
  AAA_data = AAA->data;
  BAA_data = BAA->data;
  SP500_data = SP500->data;
  HOUST_data = HOUST->data;
  INDPRO_data = INDPRO->data;
  CPIAUCSL_data = CPIAUCSL->data;
  U2RATE_data = U2RATE->data;
  UMCSENT_data = UMCSENT->data;
  FEDFUNDS_data = FEDFUNDS->data;
  /*  select monthly indicators to include */
  /*  1: FFR        2: term spread   3:  BAA-AAA   4: S&P 500 */
  /*  5: sentiment  6: unem          7: inflation  8: IP */
  /*  9: housing  */
  /* This is just to track the date */
  emxInit_real_T(&gap, 1);
  loop_ub = gap->size[0];
  gap->size[0] = FEDFUNDS->size[0];
  emxEnsureCapacity_real_T(gap, loop_ub);
  gap_data = gap->data;
  loop_ub = FEDFUNDS->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    gap_data[i] = FEDFUNDS_data[i];
  }
  emxInit_real_T(&b_UMCSENT, 1);
  loop_ub = b_UMCSENT->size[0];
  b_UMCSENT->size[0] = UMCSENT->size[0];
  emxEnsureCapacity_real_T(b_UMCSENT, loop_ub);
  b_UMCSENT_data = b_UMCSENT->data;
  loop_ub = UMCSENT->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = UMCSENT_data[i];
  }
  emxInit_real_T(&b_U2RATE, 1);
  loop_ub = b_U2RATE->size[0];
  b_U2RATE->size[0] = U2RATE->size[0];
  emxEnsureCapacity_real_T(b_U2RATE, loop_ub);
  b_UMCSENT_data = b_U2RATE->data;
  loop_ub = U2RATE->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = U2RATE_data[i];
  }
  emxInit_real_T(&b_CPIAUCSL, 1);
  loop_ub = b_CPIAUCSL->size[0];
  b_CPIAUCSL->size[0] = CPIAUCSL->size[0];
  emxEnsureCapacity_real_T(b_CPIAUCSL, loop_ub);
  b_UMCSENT_data = b_CPIAUCSL->data;
  loop_ub = CPIAUCSL->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = CPIAUCSL_data[i];
  }
  emxInit_real_T(&b_INDPRO, 1);
  loop_ub = b_INDPRO->size[0];
  b_INDPRO->size[0] = INDPRO->size[0];
  emxEnsureCapacity_real_T(b_INDPRO, loop_ub);
  b_UMCSENT_data = b_INDPRO->data;
  loop_ub = INDPRO->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = INDPRO_data[i];
  }
  emxInit_real_T(&b_HOUST, 1);
  loop_ub = b_HOUST->size[0];
  b_HOUST->size[0] = HOUST->size[0];
  emxEnsureCapacity_real_T(b_HOUST, loop_ub);
  b_UMCSENT_data = b_HOUST->data;
  loop_ub = HOUST->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = HOUST_data[i];
  }
  emxInit_real_T(&b_SP500, 1);
  loop_ub = b_SP500->size[0];
  b_SP500->size[0] = SP500->size[0];
  emxEnsureCapacity_real_T(b_SP500, loop_ub);
  b_UMCSENT_data = b_SP500->data;
  loop_ub = SP500->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = SP500_data[i];
  }
  emxInit_real_T(&b_BAA, 1);
  loop_ub = b_BAA->size[0];
  b_BAA->size[0] = BAA->size[0];
  emxEnsureCapacity_real_T(b_BAA, loop_ub);
  b_UMCSENT_data = b_BAA->data;
  loop_ub = BAA->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = BAA_data[i];
  }
  emxInit_real_T(&b_AAA, 1);
  loop_ub = b_AAA->size[0];
  b_AAA->size[0] = AAA->size[0];
  emxEnsureCapacity_real_T(b_AAA, loop_ub);
  b_UMCSENT_data = b_AAA->data;
  loop_ub = AAA->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = AAA_data[i];
  }
  emxInit_real_T(&b_DGS10, 1);
  loop_ub = b_DGS10->size[0];
  b_DGS10->size[0] = DGS10->size[0];
  emxEnsureCapacity_real_T(b_DGS10, loop_ub);
  b_UMCSENT_data = b_DGS10->data;
  loop_ub = DGS10->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = DGS10_data[i];
  }
  emxInit_real_T(&b_DGS1, 1);
  loop_ub = b_DGS1->size[0];
  b_DGS1->size[0] = DGS1->size[0];
  emxEnsureCapacity_real_T(b_DGS1, loop_ub);
  b_UMCSENT_data = b_DGS1->data;
  loop_ub = DGS1->size[0] - 1;
  for (i = 0; i <= loop_ub; i++) {
    b_UMCSENT_data[i] = DGS1_data[i];
  }
  emxInit_real_T(&y_mf, 2);
  emxInit_real_T(&rawdata, 2);
  index_completed_quarter =
      getdata2(GDPC1, gap, b_UMCSENT, b_U2RATE, b_CPIAUCSL, b_INDPRO, b_HOUST,
               b_SP500, b_BAA, b_AAA, b_DGS10, b_DGS1, y_mf, rawdata);
  ret_val_data = y_mf->data;
  emxFree_real_T(&b_DGS1);
  emxFree_real_T(&b_DGS10);
  emxFree_real_T(&b_AAA);
  emxFree_real_T(&b_BAA);
  emxFree_real_T(&b_SP500);
  emxFree_real_T(&b_HOUST);
  emxFree_real_T(&b_INDPRO);
  emxFree_real_T(&b_CPIAUCSL);
  emxFree_real_T(&b_U2RATE);
  emxFree_real_T(&rawdata);
  /* ind_end_estimation = max(find(sum(isfinite(y_mf),2)==size(y_mf,2))); */
  /* check for first non */
  emxInit_boolean_T(&r, 2);
  loop_ub = r->size[0] * r->size[1];
  r->size[0] = y_mf->size[0];
  b_loop_ub = y_mf->size[1];
  r->size[1] = y_mf->size[1];
  emxEnsureCapacity_boolean_T(r, loop_ub);
  r1 = r->data;
  c_loop_ub = y_mf->size[0] * y_mf->size[1];
  for (i = 0; i < c_loop_ub; i++) {
    r1[i] = rtIsNaN(ret_val_data[i]);
  }
  emxInit_int32_T(&r2, 1);
  combineVectorElements(r, r2);
  r3 = r2->data;
  emxInit_boolean_T(&r4, 1);
  d_loop_ub = r2->size[0];
  loop_ub = r4->size[0];
  r4->size[0] = r2->size[0];
  emxEnsureCapacity_boolean_T(r4, loop_ub);
  r1 = r4->data;
  for (i = 0; i < d_loop_ub; i++) {
    r1[i] = (r3[i] > 0);
  }
  findHelper(r4, r2);
  r3 = r2->data;
  d_loop_ub = r2->size[0];
  loop_ub = gap->size[0];
  gap->size[0] = r2->size[0];
  emxEnsureCapacity_real_T(gap, loop_ub);
  gap_data = gap->data;
  for (i = 0; i < d_loop_ub; i++) {
    gap_data[i] = (double)r3[i] - 1.0;
  }
  ind_end_estimation = minimum(gap);
  /* ind_end_estimation = 211; */
  /*      %% Estimate MF VAR */
  /*  Set up other things here */
  /*  warning('off', 'MATLAB:illConditionedMatrix'); */
  /*  Optimization options and starting value for lambda */
  /*  lambda_MF = fminsearch(@(lambda0)
   * Bayes_MF_BN_oos_RMSE(y_mf(1:ind_end_estimation,:),p,lambda0,nHF,nLF,size(y_mf,2)),0,options.optimisation);
   */
  /*  temporary: set fixed lambda due to incorrect model results */
  /*  We are just using this for the BVAR estimates */
  if (ind_end_estimation < 1.0) {
    d_loop_ub = 0;
  } else {
    d_loop_ub = (int)ind_end_estimation;
  }
  emxInit_real_T(&b_y_mf, 2);
  loop_ub = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = d_loop_ub;
  b_y_mf->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(b_y_mf, loop_ub);
  b_UMCSENT_data = b_y_mf->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < d_loop_ub; i1++) {
      b_UMCSENT_data[i1 + b_y_mf->size[0] * i] =
          ret_val_data[i1 + y_mf->size[0] * i];
    }
  }
  emxInit_real_T(&BVAR_obj_A_post, 2);
  emxInit_real_T(&BVAR_obj_SIGMA, 2);
  emxInit_real_T(&BVAR_obj_resid, 2);
  emxInit_real_T(&BVAR_obj_y, 2);
  emxInit_real_T(&BVAR_obj_X, 2);
  Bayes_MF_BN(b_y_mf, index_completed_quarter, y_mf->size[1], gap,
              BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size,
              BVAR_obj_A_post, BVAR_obj_SIGMA, BVAR_obj_resid, BVAR_obj_y,
              BVAR_obj_X);
  emxFree_real_T(&b_y_mf);
  emxFree_real_T(&BVAR_obj_X);
  emxFree_real_T(&BVAR_obj_y);
  /*     %% Produce Output Gap up till latest quarter with full information */
  /* Find quarter where data is complete */
  loop_ub = r->size[0] * r->size[1];
  r->size[0] = y_mf->size[0];
  r->size[1] = y_mf->size[1];
  emxEnsureCapacity_boolean_T(r, loop_ub);
  r1 = r->data;
  for (i = 0; i < c_loop_ub; i++) {
    r1[i] = (!rtIsInf(ret_val_data[i]) && !rtIsNaN(ret_val_data[i]));
  }
  combineVectorElements(r, r2);
  r3 = r2->data;
  emxFree_boolean_T(&r);
  d_loop_ub = r2->size[0];
  loop_ub = r4->size[0];
  r4->size[0] = r2->size[0];
  emxEnsureCapacity_boolean_T(r4, loop_ub);
  r1 = r4->data;
  for (i = 0; i < d_loop_ub; i++) {
    r1[i] = (r3[i] == y_mf->size[1]);
  }
  findHelper(r4, r2);
  r3 = r2->data;
  emxFree_boolean_T(&r4);
  d_loop_ub = r2->size[0];
  loop_ub = gap->size[0];
  gap->size[0] = r2->size[0];
  emxEnsureCapacity_real_T(gap, loop_ub);
  gap_data = gap->data;
  for (i = 0; i < d_loop_ub; i++) {
    gap_data[i] = r3[i];
  }
  emxFree_int32_T(&r2);
  index_completed_quarter = maximum(gap);
  e_loop_ub = (int)index_completed_quarter;
  loop_ub = BVAR_obj_resid->size[0] * BVAR_obj_resid->size[1];
  BVAR_obj_resid->size[0] = (int)index_completed_quarter;
  BVAR_obj_resid->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(BVAR_obj_resid, loop_ub);
  b_UMCSENT_data = BVAR_obj_resid->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < e_loop_ub; i1++) {
      b_UMCSENT_data[i1 + BVAR_obj_resid->size[0] * i] =
          ret_val_data[i1 + y_mf->size[0] * i];
    }
  }
  BN_state_space(BVAR_obj_resid, BVAR_obj_mean_vector_data,
                 BVAR_obj_mean_vector_size, BVAR_obj_A_post, y_mf->size[1],
                 gap);
  gap_data = gap->data;
  emxFree_real_T(&BVAR_obj_resid);
  /* Convert log deviation to percentage deviation */
  /*  Convert log deviation to percentage deviation */
  /*  I have put 6 quarters of nowcast/forecast. Feel free to change this */
  Hardcoded_forecast_size_idx_1 = y_mf->size[1];
  loop_ub = 6 * y_mf->size[1];
  for (i = 0; i < loop_ub; i++) {
    Hardcoded_forecast_data[i] = rtNaN;
  }
  /*  Put whatever realized monthly data into the first row */
  if (index_completed_quarter + 1.0 > y_mf->size[0]) {
    c_loop_ub = 1;
    loop_ub = 0;
  } else {
    c_loop_ub = (int)index_completed_quarter + 1;
    loop_ub = y_mf->size[0];
  }
  d_loop_ub = loop_ub - c_loop_ub;
  if (d_loop_ub < 0) {
    f_loop_ub = 0;
  } else {
    f_loop_ub = d_loop_ub + 1;
  }
  emxInit_real_T(&c_y_mf, 2);
  loop_ub = c_y_mf->size[0] * c_y_mf->size[1];
  c_y_mf->size[0] = d_loop_ub + 1;
  c_y_mf->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(c_y_mf, loop_ub);
  b_UMCSENT_data = c_y_mf->data;
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 <= d_loop_ub; i1++) {
      b_UMCSENT_data[i1 + c_y_mf->size[0] * i] =
          ret_val_data[((c_loop_ub + i1) + y_mf->size[0] * i) - 1];
    }
  }
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < f_loop_ub; i1++) {
      Hardcoded_forecast_data[i1 + 6 * i] = b_UMCSENT_data[i1 + f_loop_ub * i];
    }
  }
  emxFree_real_T(&c_y_mf);
  /*     %% */
  /*  Nowcast or Forecast the Gap */
  for (i = 0; i < b_loop_ub; i++) {
    for (i1 = 0; i1 < e_loop_ub; i1++) {
      ret_val_data[i1 + (int)index_completed_quarter * i] =
          ret_val_data[i1 + y_mf->size[0] * i];
    }
  }
  loop_ub = y_mf->size[0] * y_mf->size[1];
  y_mf->size[0] = e_loop_ub;
  emxEnsureCapacity_real_T(y_mf, loop_ub);
  tmp_size[1] = Hardcoded_forecast_size_idx_1;
  loop_ub = Hardcoded_forecast_size_idx_1 - 1;
  for (i = 0; i <= loop_ub; i++) {
    for (i1 = 0; i1 < 6; i1++) {
      d_loop_ub = i1 + 6 * i;
      tmp_data[d_loop_ub] = Hardcoded_forecast_data[d_loop_ub];
    }
  }
  scenario_nowcast(y_mf, tmp_data, tmp_size, BVAR_obj_mean_vector_data,
                   BVAR_obj_mean_vector_size, BVAR_obj_A_post, BVAR_obj_SIGMA,
                   b_UMCSENT, cf_data, unusedExpr);
  b_UMCSENT_data = b_UMCSENT->data;
  emxFree_real_T(&BVAR_obj_SIGMA);
  emxFree_real_T(&BVAR_obj_A_post);
  emxFree_real_T(&y_mf);
  /*     %% */
  /*  report_current_quarter_forecast(rawdata,cf,yearlab,index_completed_quarter)
   */
  /*  Reporting the nowcast/forecast output gap */
  /*  forecast_hor = size(Scenario_gap,1)-size(gap,1); */
  /* Quarter =
   * convert_quarter(yearlab(index_completed_quarter+1:index_completed_quarter+forecast_hor));
   */
  if (index_completed_quarter + 1.0 > b_UMCSENT->size[0]) {
    e_loop_ub = 0;
    d_loop_ub = 0;
  } else {
    d_loop_ub = b_UMCSENT->size[0];
  }
  /*  Display the output gap forecast or nowcast */
  /* Output_gap_forecast_or_nowcast = table(Quarter,Nowcast_or_Forecast_Gap); */
  loop_ub = gap->size[0];
  for (i = 0; i < loop_ub; i++) {
    gap_data[i] /= 100.0;
  }
  b_exp(gap);
  gap_data = gap->data;
  loop_ub = ret_val->size[0];
  ret_val->size[0] = (gap->size[0] + d_loop_ub) - e_loop_ub;
  emxEnsureCapacity_real_T(ret_val, loop_ub);
  ret_val_data = ret_val->data;
  loop_ub = gap->size[0];
  for (i = 0; i < loop_ub; i++) {
    ret_val_data[i] = 100.0 * (gap_data[i] - 1.0);
  }
  loop_ub = d_loop_ub - e_loop_ub;
  for (i = 0; i < loop_ub; i++) {
    ret_val_data[i + gap->size[0]] = b_UMCSENT_data[e_loop_ub + i];
  }
  emxFree_real_T(&b_UMCSENT);
  emxFree_real_T(&gap);
}

/* End of code generation (gap_calc.c) */
