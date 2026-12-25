/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * getdata2.c
 *
 * Code generation for function 'getdata2'
 *
 */

/* Include files */
#include "getdata2.h"
#include "cat.h"
#include "diff.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_rtwutil.h"
#include "gap_calc_types.h"
#include "log.h"
#include "mean.h"
#include "nullAssignment.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
double getdata2(const emxArray_real_T *GDPC1, emxArray_real_T *FEDFUNDS,
                emxArray_real_T *UMCSENT, emxArray_real_T *U2RATE,
                emxArray_real_T *CPIAUCSL, emxArray_real_T *INDPRO,
                emxArray_real_T *HOUST, emxArray_real_T *SP500,
                emxArray_real_T *BAA, emxArray_real_T *AAA,
                emxArray_real_T *DGS10, emxArray_real_T *DGS1,
                emxArray_real_T *y_mf, emxArray_real_T *rawdata)
{
  static const signed char trans_code_m[9] = {2, 0, 0, 1, 0, 0, 1, 1, 1};
  emxArray_real_T *spreads;
  double b_rawdata[40];
  const double *GDPC1_data;
  double nHF;
  double *AAA_data;
  double *BAA_data;
  double *CPIAUCSL_data;
  double *DGS10_data;
  double *DGS1_data;
  double *FEDFUNDS_data;
  double *HOUST_data;
  double *INDPRO_data;
  double *SP500_data;
  double *U2RATE_data;
  double *UMCSENT_data;
  double *spreads_data;
  double *y_m_data;
  int b_i;
  int b_loop_ub;
  int b_nHF;
  int b_result;
  int c_loop_ub;
  int c_result;
  int d_loop_ub;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int input_sizes_idx_0;
  int jj;
  int loop_ub;
  int m1_size_idx_1;
  int result;
  int sizes_idx_1;
  signed char iv[40];
  signed char b_input_sizes_idx_1;
  signed char c_input_sizes_idx_1;
  signed char d_input_sizes_idx_1;
  signed char e_input_sizes_idx_1;
  signed char f_input_sizes_idx_1;
  signed char g_input_sizes_idx_1;
  signed char input_sizes_idx_1;
  bool b_empty_non_axis_sizes;
  bool empty_non_axis_sizes;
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
  GDPC1_data = GDPC1->data;
  /*     %% Get Data */
  if (FEDFUNDS->size[0] - BAA->size[0] != 0) {
    if (FEDFUNDS->size[0] > BAA->size[0]) {
      b_loop_ub = BAA->size[0];
      loop_ub = BAA->size[0];
      BAA->size[0]++;
      emxEnsureCapacity_real_T(BAA, loop_ub);
      BAA_data = BAA->data;
      BAA_data[b_loop_ub] = rtNaN;
      b_loop_ub = AAA->size[0];
      loop_ub = AAA->size[0];
      AAA->size[0]++;
      emxEnsureCapacity_real_T(AAA, loop_ub);
      AAA_data = AAA->data;
      AAA_data[b_loop_ub] = rtNaN;
      b_loop_ub = DGS10->size[0];
      loop_ub = DGS10->size[0];
      DGS10->size[0]++;
      emxEnsureCapacity_real_T(DGS10, loop_ub);
      DGS10_data = DGS10->data;
      DGS10_data[b_loop_ub] = rtNaN;
      b_loop_ub = DGS1->size[0];
      loop_ub = DGS1->size[0];
      DGS1->size[0]++;
      emxEnsureCapacity_real_T(DGS1, loop_ub);
      DGS1_data = DGS1->data;
      DGS1_data[b_loop_ub] = rtNaN;
    } else {
      loop_ub = FEDFUNDS->size[0];
      b_loop_ub = FEDFUNDS->size[0];
      FEDFUNDS->size[0]++;
      emxEnsureCapacity_real_T(FEDFUNDS, b_loop_ub);
      FEDFUNDS_data = FEDFUNDS->data;
      FEDFUNDS_data[loop_ub] = rtNaN;
      loop_ub = UMCSENT->size[0];
      b_loop_ub = UMCSENT->size[0];
      UMCSENT->size[0]++;
      emxEnsureCapacity_real_T(UMCSENT, b_loop_ub);
      UMCSENT_data = UMCSENT->data;
      UMCSENT_data[loop_ub] = rtNaN;
      loop_ub = U2RATE->size[0];
      b_loop_ub = U2RATE->size[0];
      U2RATE->size[0]++;
      emxEnsureCapacity_real_T(U2RATE, b_loop_ub);
      U2RATE_data = U2RATE->data;
      U2RATE_data[loop_ub] = rtNaN;
      loop_ub = CPIAUCSL->size[0];
      b_loop_ub = CPIAUCSL->size[0];
      CPIAUCSL->size[0]++;
      emxEnsureCapacity_real_T(CPIAUCSL, b_loop_ub);
      CPIAUCSL_data = CPIAUCSL->data;
      CPIAUCSL_data[loop_ub] = rtNaN;
      loop_ub = INDPRO->size[0];
      b_loop_ub = INDPRO->size[0];
      INDPRO->size[0]++;
      emxEnsureCapacity_real_T(INDPRO, b_loop_ub);
      INDPRO_data = INDPRO->data;
      INDPRO_data[loop_ub] = rtNaN;
      loop_ub = HOUST->size[0];
      b_loop_ub = HOUST->size[0];
      HOUST->size[0]++;
      emxEnsureCapacity_real_T(HOUST, b_loop_ub);
      HOUST_data = HOUST->data;
      HOUST_data[loop_ub] = rtNaN;
      loop_ub = SP500->size[0];
      b_loop_ub = SP500->size[0];
      SP500->size[0]++;
      emxEnsureCapacity_real_T(SP500, b_loop_ub);
      SP500_data = SP500->data;
      SP500_data[loop_ub] = rtNaN;
    }
  }
  /* construct term spread and BAA-AAA */
  emxInit_real_T(&spreads, 2);
  if ((DGS10->size[0] == DGS1->size[0]) && (BAA->size[0] == AAA->size[0])) {
    loop_ub = DGS10->size[0];
    b_loop_ub = spreads->size[0] * spreads->size[1];
    spreads->size[0] = DGS10->size[0];
    spreads->size[1] = 2;
    emxEnsureCapacity_real_T(spreads, b_loop_ub);
    spreads_data = spreads->data;
    for (i = 0; i < loop_ub; i++) {
      spreads_data[i] = DGS10_data[i] - DGS1_data[i];
    }
    b_loop_ub = BAA->size[0];
    for (i = 0; i < b_loop_ub; i++) {
      spreads_data[i + spreads->size[0]] = BAA_data[i] - AAA_data[i];
    }
  } else {
    binary_expand_op(spreads, DGS10, DGS1, BAA, AAA);
    spreads_data = spreads->data;
  }
  if (FEDFUNDS->size[0] != 0) {
    result = FEDFUNDS->size[0];
  } else if (UMCSENT->size[0] != 0) {
    result = UMCSENT->size[0];
  } else if (U2RATE->size[0] != 0) {
    result = U2RATE->size[0];
  } else if (CPIAUCSL->size[0] != 0) {
    result = CPIAUCSL->size[0];
  } else if (INDPRO->size[0] != 0) {
    result = INDPRO->size[0];
  } else if (HOUST->size[0] != 0) {
    result = HOUST->size[0];
  } else if (spreads->size[0] != 0) {
    result = spreads->size[0];
  } else if (SP500->size[0] != 0) {
    result = SP500->size[0];
  } else {
    result = 0;
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (FEDFUNDS->size[0] != 0)) {
    input_sizes_idx_1 = 1;
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (UMCSENT->size[0] != 0)) {
    b_input_sizes_idx_1 = 1;
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (U2RATE->size[0] != 0)) {
    c_input_sizes_idx_1 = 1;
  } else {
    c_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (CPIAUCSL->size[0] != 0)) {
    d_input_sizes_idx_1 = 1;
  } else {
    d_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (INDPRO->size[0] != 0)) {
    e_input_sizes_idx_1 = 1;
  } else {
    e_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (HOUST->size[0] != 0)) {
    f_input_sizes_idx_1 = 1;
  } else {
    f_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (spreads->size[0] != 0)) {
    g_input_sizes_idx_1 = 2;
  } else {
    g_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (SP500->size[0] != 0)) {
    sizes_idx_1 = 1;
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&SP500, 2);
  b_loop_ub = SP500->size[0] * SP500->size[1];
  SP500->size[0] = result;
  loop_ub = input_sizes_idx_1 + b_input_sizes_idx_1;
  c_loop_ub = loop_ub + c_input_sizes_idx_1;
  d_loop_ub = c_loop_ub + d_input_sizes_idx_1;
  input_sizes_idx_0 = d_loop_ub + e_input_sizes_idx_1;
  b_i = (input_sizes_idx_0 + f_input_sizes_idx_1) + g_input_sizes_idx_1;
  i1 = b_i + sizes_idx_1;
  SP500->size[1] = i1;
  emxEnsureCapacity_real_T(SP500, b_loop_ub);
  y_m_data = SP500->data;
  b_loop_ub = input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj] = FEDFUNDS_data[jj];
    }
  }
  b_loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * input_sizes_idx_1] = UMCSENT_data[jj];
    }
  }
  b_loop_ub = c_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * loop_ub] = U2RATE_data[jj];
    }
  }
  b_loop_ub = d_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * c_loop_ub] = CPIAUCSL_data[jj];
    }
  }
  b_loop_ub = e_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * d_loop_ub] = INDPRO_data[jj];
    }
  }
  b_loop_ub = f_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * input_sizes_idx_0] = HOUST_data[jj];
    }
  }
  b_loop_ub = g_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * ((((i + c_loop_ub) + d_input_sizes_idx_1) +
                                       e_input_sizes_idx_1) +
                                      f_input_sizes_idx_1)] =
          spreads_data[jj + result * i];
    }
  }
  emxFree_real_T(&spreads);
  for (i = 0; i < sizes_idx_1; i++) {
    for (jj = 0; jj < result; jj++) {
      y_m_data[jj + SP500->size[0] * b_i] = SP500_data[jj];
    }
  }
  loop_ub = rawdata->size[0] * rawdata->size[1];
  rawdata->size[1] = i1;
  emxEnsureCapacity_real_T(rawdata, loop_ub);
  /* to splice the older S&P500 data as FRED only has the last 10 years */
  /*  rawdata.yahoo_SP500 =
   * xlsread('data_mf_new.xlsx','monthly_data_Fred','K7:K646'); */
  /*   */
  /*  rawdata.m(1:size(rawdata.yahoo_SP500,1),7) = rawdata.yahoo_SP500; */
  /*  data transformation codes */
  /*  trans_code.q = xlsread('data_mf_new.xlsx','quarterly_data_Fred','j7:j7');
   */
  /*  trans_code.m =
   * xlsread('data_mf_new.xlsx','monthly_data_Fred','m16:m24');if
   * size(rawdata.m1,1) - size(rawdata.m2,1) ~=0 */
  /*     %% Prompt input for Michigan Survey Data for latest month which does
   * not update into FRED */
  /*  disp('****INPUT REQUIRED(1 of 2)****'); */
  /*  disp('Even if you have downloaded most recent FRED data following
   * instructions in _readme.txt,') */
  /*  disp('latest consumer sentiment observation is only available with one
   * month lag in FRED.') */
  /*  disp('Instead, most recent observation is available at <a
   * href="http://www.sca.isr.umich.edu">http://www.sca.isr.umich.edu</a>.') */
  /*  disp('(If you click link, Michigan survey website will open after running
   * program.') */
  /*  disp('Otherwise, paste link into browser to get latest observation.)') */
  /*  disp('Choose below whether to input most recent monthly observation of
   * consumer sentiment.')  */
  /*  disp('Either enter positive value of monthly observation numerically
   * (e.g. 75.2 for July 2020)'); */
  /*  disp('or enter 0 and conditional projection will be used instead: '); */
  /*   */
  /*  prompt = ''; */
  /*  michigan_survey_input = input(prompt); */
  /*   */
  /*  if michigan_survey_input > 0 */
  /*     rawdata.m(end,2) =  michigan_survey_input;     */
  /*  end */
  /* Rearrange to put financial variables after FFR and before other macro */
  /* vaiables */
  if (SP500->size[1] - 3 < 2) {
    d_loop_ub = 0;
    loop_ub = 0;
  } else {
    d_loop_ub = 1;
    loop_ub = rawdata->size[1] - 3;
  }
  emxInit_real_T(&HOUST, 2);
  c_loop_ub = SP500->size[0];
  b_loop_ub = HOUST->size[0] * HOUST->size[1];
  HOUST->size[0] = SP500->size[0];
  HOUST->size[1] = 3;
  emxEnsureCapacity_real_T(HOUST, b_loop_ub);
  DGS1_data = HOUST->data;
  for (i = 0; i < 3; i++) {
    for (jj = 0; jj < c_loop_ub; jj++) {
      DGS1_data[jj + HOUST->size[0] * i] =
          y_m_data[jj + SP500->size[0] * ((i + rawdata->size[1]) - 3)];
    }
  }
  b_result = SP500->size[0];
  empty_non_axis_sizes = (b_result == 0);
  if (empty_non_axis_sizes || (SP500->size[0] != 0)) {
    input_sizes_idx_1 = 1;
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (SP500->size[0] != 0)) {
    b_input_sizes_idx_1 = 3;
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((SP500->size[0] != 0) && (loop_ub - d_loop_ub != 0))) {
    sizes_idx_1 = loop_ub - d_loop_ub;
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&INDPRO, 1);
  b_loop_ub = INDPRO->size[0];
  INDPRO->size[0] = SP500->size[0];
  emxEnsureCapacity_real_T(INDPRO, b_loop_ub);
  AAA_data = INDPRO->data;
  for (i = 0; i < c_loop_ub; i++) {
    AAA_data[i] = y_m_data[i];
  }
  emxInit_real_T(&CPIAUCSL, 2);
  b_loop_ub = CPIAUCSL->size[0] * CPIAUCSL->size[1];
  CPIAUCSL->size[0] = SP500->size[0];
  loop_ub -= d_loop_ub;
  CPIAUCSL->size[1] = loop_ub;
  emxEnsureCapacity_real_T(CPIAUCSL, b_loop_ub);
  DGS10_data = CPIAUCSL->data;
  for (i = 0; i < loop_ub; i++) {
    for (jj = 0; jj < c_loop_ub; jj++) {
      DGS10_data[jj + CPIAUCSL->size[0] * i] =
          y_m_data[jj + SP500->size[0] * (d_loop_ub + i)];
    }
  }
  b_loop_ub = rawdata->size[0] * rawdata->size[1];
  rawdata->size[0] = b_result;
  input_sizes_idx_0 = (input_sizes_idx_1 + b_input_sizes_idx_1) + sizes_idx_1;
  rawdata->size[1] = input_sizes_idx_0;
  emxEnsureCapacity_real_T(rawdata, b_loop_ub);
  BAA_data = rawdata->data;
  b_loop_ub = input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < b_result; jj++) {
      BAA_data[jj] = AAA_data[jj];
    }
  }
  b_loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < b_result; jj++) {
      BAA_data[jj + rawdata->size[0] * (i + input_sizes_idx_1)] =
          DGS1_data[jj + b_result * i];
    }
  }
  emxFree_real_T(&HOUST);
  for (i = 0; i < sizes_idx_1; i++) {
    for (jj = 0; jj < b_result; jj++) {
      BAA_data[jj + rawdata->size[0] *
                        ((i + input_sizes_idx_1) + b_input_sizes_idx_1)] =
          DGS10_data[jj + b_result * i];
    }
  }
  emxFree_real_T(&CPIAUCSL);
  /* trans_code.m  is already in the correct order */
  /*     %% adjustment for consumer sentiment. Fill in the NaNs as the data was
   * not monthly early in the sample */
  BAA_data[rawdata->size[0] * 4] = 88.3;
  /*  value of index Nov 1966 */
  for (i = 0; i < 133; i++) {
    /*  639 is March 2020 */
    if (rtIsNaN(BAA_data[(i + rawdata->size[0] * 4) + 1])) {
      BAA_data[(i + rawdata->size[0] * 4) + 1] =
          BAA_data[i + rawdata->size[0] * 4];
    }
  }
  /*     %% Dynamic demeaning for consumer sentiment */
  /*  The Michigan consumer sentiment index appears to have experienced a */
  /*  persistent post-Covid level shift. To avoid treating this lower level */
  /*  as a directly comparable cyclical signal, demean sentiment using a */
  /*  40-month rolling mean. */
  emxInit_real_T(&U2RATE, 1);
  b_loop_ub = U2RATE->size[0];
  U2RATE->size[0] = SP500->size[0];
  emxEnsureCapacity_real_T(U2RATE, b_loop_ub);
  SP500_data = U2RATE->data;
  for (i = 0; i < c_loop_ub; i++) {
    SP500_data[i] = rtNaN;
  }
  for (i = 0; i < 40; i++) {
    iv[i] = (signed char)(i + 1);
    b_rawdata[i] = BAA_data[i + rawdata->size[0] * 4];
  }
  nHF = mean(b_rawdata);
  for (i = 0; i < 40; i++) {
    SP500_data[i] = BAA_data[(iv[i] + rawdata->size[0] * 4) - 1] - nHF;
  }
  for (i = 0; i <= c_loop_ub - 41; i++) {
    for (jj = 0; jj < 40; jj++) {
      b_rawdata[jj] = BAA_data[((jj + i) + rawdata->size[0] * 4) + 1];
    }
    SP500_data[i + 40] =
        BAA_data[(i + rawdata->size[0] * 4) + 40] - mean(b_rawdata);
  }
  for (i = 0; i < c_loop_ub; i++) {
    BAA_data[i + rawdata->size[0] * 4] = SP500_data[i];
  }
  /* rawdata.m     = rawdata.m(:,m_indi); */
  /* trans_code.m  = trans_code.m(m_indi',1); */
  b_nHF = rawdata->size[1];
  /* codegen */
  emxInit_real_T(&UMCSENT, 2);
  b_loop_ub = UMCSENT->size[0] * UMCSENT->size[1];
  UMCSENT->size[0] = SP500->size[0];
  emxFree_real_T(&SP500);
  UMCSENT->size[1] = input_sizes_idx_0;
  emxEnsureCapacity_real_T(UMCSENT, b_loop_ub);
  y_m_data = UMCSENT->data;
  b_loop_ub = rawdata->size[0] * rawdata->size[1];
  for (i = 0; i < b_loop_ub; i++) {
    y_m_data[i] = 0.0;
  }
  loop_ub = GDPC1->size[0];
  b_loop_ub = U2RATE->size[0];
  U2RATE->size[0] = GDPC1->size[0];
  emxEnsureCapacity_real_T(U2RATE, b_loop_ub);
  SP500_data = U2RATE->data;
  for (i = 0; i < loop_ub; i++) {
    SP500_data[i] = 0.0;
  }
  /*  transform monthly data */
  emxInit_real_T(&FEDFUNDS, 1);
  for (jj = 0; jj < input_sizes_idx_0; jj++) {
    input_sizes_idx_1 = trans_code_m[jj];
    if (input_sizes_idx_1 == 0) {
      for (i = 0; i < c_loop_ub; i++) {
        y_m_data[i + UMCSENT->size[0] * jj] =
            BAA_data[i + rawdata->size[0] * jj];
      }
    } else if (input_sizes_idx_1 == 1) {
      /* log difference or percentage change */
      b_loop_ub = FEDFUNDS->size[0];
      FEDFUNDS->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(FEDFUNDS, b_loop_ub);
      DGS1_data = FEDFUNDS->data;
      for (i = 0; i < c_loop_ub; i++) {
        DGS1_data[i] = BAA_data[i + rawdata->size[0] * jj];
      }
      b_log(FEDFUNDS);
      diff(FEDFUNDS, INDPRO);
      AAA_data = INDPRO->data;
      y_m_data[UMCSENT->size[0] * jj] = rtNaN;
      b_loop_ub = INDPRO->size[0];
      for (i = 0; i < b_loop_ub; i++) {
        y_m_data[(i + UMCSENT->size[0] * jj) + 1] = 100.0 * AAA_data[i];
      }
    } else {
      /* differenced */
      b_loop_ub = INDPRO->size[0];
      INDPRO->size[0] = c_loop_ub;
      emxEnsureCapacity_real_T(INDPRO, b_loop_ub);
      AAA_data = INDPRO->data;
      for (i = 0; i < c_loop_ub; i++) {
        AAA_data[i] = BAA_data[i + rawdata->size[0] * jj];
      }
      diff(INDPRO, FEDFUNDS);
      DGS1_data = FEDFUNDS->data;
      y_m_data[UMCSENT->size[0] * jj] = rtNaN;
      b_loop_ub = FEDFUNDS->size[0];
      for (i = 0; i < b_loop_ub; i++) {
        y_m_data[(i + UMCSENT->size[0] * jj) + 1] = DGS1_data[i];
      }
    }
  }
  /*  transform quarterly data data (see the code as above) */
  b_loop_ub = FEDFUNDS->size[0];
  FEDFUNDS->size[0] = GDPC1->size[0];
  emxEnsureCapacity_real_T(FEDFUNDS, b_loop_ub);
  DGS1_data = FEDFUNDS->data;
  for (i = 0; i < loop_ub; i++) {
    DGS1_data[i] = GDPC1_data[i];
  }
  b_log(FEDFUNDS);
  diff(FEDFUNDS, INDPRO);
  AAA_data = INDPRO->data;
  emxFree_real_T(&FEDFUNDS);
  SP500_data[0] = rtNaN;
  b_loop_ub = INDPRO->size[0];
  for (i = 0; i < b_loop_ub; i++) {
    SP500_data[i + 1] = 100.0 * AAA_data[i];
  }
  emxFree_real_T(&INDPRO);
  /*  Cut first quarter of observations due to differencing */
  b_nullAssignment(U2RATE);
  nullAssignment(UMCSENT);
  y_m_data = UMCSENT->data;
  /* fill up the rest of the quarter of monthly observations with NaNs if */
  /* complete quarter is not yet there */
  loop_ub = (int)fmod(UMCSENT->size[0], 3.0);
  emxInit_real_T(&DGS1, 2);
  if (loop_ub > 0) {
    if (loop_ub == 2) {
      /* put 1 NaN if we have 2 months of the quarter */
      empty_non_axis_sizes =
          ((UMCSENT->size[0] != 0) && (UMCSENT->size[1] != 0));
      if (empty_non_axis_sizes) {
        loop_ub = UMCSENT->size[1];
      } else if (UMCSENT->size[1] != 0) {
        loop_ub = UMCSENT->size[1];
      } else {
        loop_ub = 0;
      }
      b_empty_non_axis_sizes = (loop_ub == 0);
      if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
        input_sizes_idx_0 = UMCSENT->size[0];
      } else {
        input_sizes_idx_0 = 0;
      }
      if (b_empty_non_axis_sizes || (UMCSENT->size[1] != 0)) {
        input_sizes_idx_1 = 1;
      } else {
        input_sizes_idx_1 = 0;
      }
      d_loop_ub = input_sizes_idx_0 + input_sizes_idx_1;
      b_loop_ub = DGS1->size[0] * DGS1->size[1];
      DGS1->size[0] = d_loop_ub;
      DGS1->size[1] = loop_ub;
      emxEnsureCapacity_real_T(DGS1, b_loop_ub);
      DGS10_data = DGS1->data;
      for (jj = 0; jj < loop_ub; jj++) {
        for (i = 0; i < input_sizes_idx_0; i++) {
          DGS10_data[i + DGS1->size[0] * jj] =
              y_m_data[i + input_sizes_idx_0 * jj];
        }
        b_loop_ub = input_sizes_idx_1;
        for (i = 0; i < b_loop_ub; i++) {
          DGS10_data[input_sizes_idx_0 + DGS1->size[0] * jj] = rtNaN;
        }
      }
      b_loop_ub = UMCSENT->size[0] * UMCSENT->size[1];
      UMCSENT->size[0] = d_loop_ub;
      UMCSENT->size[1] = DGS1->size[1];
      emxEnsureCapacity_real_T(UMCSENT, b_loop_ub);
      y_m_data = UMCSENT->data;
      b_loop_ub = DGS1->size[0] * DGS1->size[1];
      for (i = 0; i < b_loop_ub; i++) {
        y_m_data[i] = DGS10_data[i];
      }
    } else if (loop_ub == 1) {
      /* put 2 NaN if we have 1 months of the quarter */
      empty_non_axis_sizes =
          ((UMCSENT->size[0] != 0) && (UMCSENT->size[1] != 0));
      if (empty_non_axis_sizes) {
        loop_ub = UMCSENT->size[1];
      } else if (UMCSENT->size[1] != 0) {
        loop_ub = UMCSENT->size[1];
      } else {
        loop_ub = 0;
      }
      b_empty_non_axis_sizes = (loop_ub == 0);
      if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
        input_sizes_idx_0 = UMCSENT->size[0];
      } else {
        input_sizes_idx_0 = 0;
      }
      if (b_empty_non_axis_sizes || (UMCSENT->size[1] != 0)) {
        input_sizes_idx_1 = 2;
      } else {
        input_sizes_idx_1 = 0;
      }
      d_loop_ub = input_sizes_idx_0 + input_sizes_idx_1;
      b_loop_ub = DGS1->size[0] * DGS1->size[1];
      DGS1->size[0] = d_loop_ub;
      DGS1->size[1] = loop_ub;
      emxEnsureCapacity_real_T(DGS1, b_loop_ub);
      DGS10_data = DGS1->data;
      for (jj = 0; jj < loop_ub; jj++) {
        for (i = 0; i < input_sizes_idx_0; i++) {
          DGS10_data[i + DGS1->size[0] * jj] =
              y_m_data[i + input_sizes_idx_0 * jj];
        }
        b_loop_ub = input_sizes_idx_1;
        for (i = 0; i < b_loop_ub; i++) {
          DGS10_data[(i + input_sizes_idx_0) + DGS1->size[0] * jj] = rtNaN;
        }
      }
      b_loop_ub = UMCSENT->size[0] * UMCSENT->size[1];
      UMCSENT->size[0] = d_loop_ub;
      UMCSENT->size[1] = DGS1->size[1];
      emxEnsureCapacity_real_T(UMCSENT, b_loop_ub);
      y_m_data = UMCSENT->data;
      b_loop_ub = DGS1->size[0] * DGS1->size[1];
      for (i = 0; i < b_loop_ub; i++) {
        y_m_data[i] = DGS10_data[i];
      }
    }
  }
  /* fill up quarterly data with NaN if we have some monthly data */
  nHF = (double)UMCSENT->size[0] / 3.0 - (double)U2RATE->size[0];
  loop_ub = U2RATE->size[0];
  c_result = U2RATE->size[0] + (int)nHF;
  b_loop_ub = U2RATE->size[0];
  U2RATE->size[0] = c_result;
  emxEnsureCapacity_real_T(U2RATE, b_loop_ub);
  SP500_data = U2RATE->data;
  b_loop_ub = (int)nHF;
  for (i = 0; i < b_loop_ub; i++) {
    SP500_data[loop_ub + i] = rtNaN;
  }
  /* stack the monthly observations into a form for the quarterly VAR */
  if (UMCSENT->size[0] < 1) {
    result = 1;
    b_i = -1;
  } else {
    result = 3;
    b_i = UMCSENT->size[0] - 1;
  }
  if (UMCSENT->size[0] < 2) {
    i1 = 1;
    i2 = 1;
    input_sizes_idx_0 = 0;
  } else {
    i1 = 2;
    i2 = 3;
    input_sizes_idx_0 = UMCSENT->size[0];
  }
  if (UMCSENT->size[0] < 3) {
    i3 = 1;
    i4 = 1;
    c_loop_ub = 0;
  } else {
    i3 = 3;
    i4 = 3;
    c_loop_ub = UMCSENT->size[0];
  }
  b_loop_ub = b_i / result;
  empty_non_axis_sizes = ((b_loop_ub + 1 != 0) && (UMCSENT->size[1] != 0));
  if (empty_non_axis_sizes) {
    b_result = b_loop_ub + 1;
  } else {
    loop_ub = (input_sizes_idx_0 - i1) / i2;
    if ((loop_ub + 1 != 0) && (UMCSENT->size[1] != 0)) {
      b_result = loop_ub + 1;
    } else {
      d_loop_ub = (c_loop_ub - i3) / i4 + 1;
      if ((d_loop_ub != 0) && (UMCSENT->size[1] != 0)) {
        b_result = d_loop_ub;
      } else {
        if (b_loop_ub + 1 > 0) {
          b_result = b_loop_ub + 1;
        } else {
          b_result = 0;
        }
        if (loop_ub + 1 > b_result) {
          b_result = loop_ub + 1;
        }
        if (d_loop_ub > b_result) {
          b_result = d_loop_ub;
        }
      }
    }
  }
  b_empty_non_axis_sizes = (b_result == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    input_sizes_idx_1 = (signed char)UMCSENT->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (b_empty_non_axis_sizes ||
      (((input_sizes_idx_0 - i1) / i2 + 1 != 0) && (UMCSENT->size[1] != 0))) {
    b_input_sizes_idx_1 = (signed char)UMCSENT->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (b_empty_non_axis_sizes ||
      (((c_loop_ub - i3) / i4 + 1 != 0) && (UMCSENT->size[1] != 0))) {
    c_input_sizes_idx_1 = (signed char)UMCSENT->size[1];
  } else {
    c_input_sizes_idx_1 = 0;
  }
  m1_size_idx_1 =
      (input_sizes_idx_1 + b_input_sizes_idx_1) + c_input_sizes_idx_1;
  empty_non_axis_sizes = ((b_result != 0) && (m1_size_idx_1 != 0));
  if (empty_non_axis_sizes) {
    c_result = b_result;
  } else if (U2RATE->size[0] == 0) {
    if (b_result >= 0) {
      c_result = b_result;
    } else {
      c_result = 0;
    }
  }
  b_empty_non_axis_sizes = (c_result == 0);
  if (b_empty_non_axis_sizes || empty_non_axis_sizes) {
    d_input_sizes_idx_1 = (signed char)m1_size_idx_1;
  } else {
    d_input_sizes_idx_1 = 0;
  }
  if (b_empty_non_axis_sizes || (U2RATE->size[0] != 0)) {
    sizes_idx_1 = 1;
  } else {
    sizes_idx_1 = 0;
  }
  b_loop_ub = DGS1->size[0] * DGS1->size[1];
  DGS1->size[0] = div_s32(b_i, result) + 1;
  d_loop_ub = UMCSENT->size[1];
  DGS1->size[1] = UMCSENT->size[1];
  emxEnsureCapacity_real_T(DGS1, b_loop_ub);
  DGS10_data = DGS1->data;
  emxInit_real_T(&DGS10, 2);
  input_sizes_idx_0 -= i1;
  b_loop_ub = DGS10->size[0] * DGS10->size[1];
  DGS10->size[0] = div_s32(input_sizes_idx_0, i2) + 1;
  DGS10->size[1] = UMCSENT->size[1];
  emxEnsureCapacity_real_T(DGS10, b_loop_ub);
  AAA_data = DGS10->data;
  emxInit_real_T(&AAA, 2);
  loop_ub = c_loop_ub - i3;
  c_loop_ub = div_s32(loop_ub, i4) + 1;
  b_loop_ub = AAA->size[0] * AAA->size[1];
  AAA->size[0] = c_loop_ub;
  AAA->size[1] = UMCSENT->size[1];
  emxEnsureCapacity_real_T(AAA, b_loop_ub);
  DGS1_data = AAA->data;
  for (jj = 0; jj < d_loop_ub; jj++) {
    b_loop_ub = div_s32(b_i, result);
    for (i = 0; i <= b_loop_ub; i++) {
      DGS10_data[i + DGS1->size[0] * jj] =
          y_m_data[result * i + UMCSENT->size[0] * jj];
    }
    b_loop_ub = div_s32(input_sizes_idx_0, i2);
    for (i = 0; i <= b_loop_ub; i++) {
      AAA_data[i + DGS10->size[0] * jj] =
          y_m_data[((i1 + i2 * i) + UMCSENT->size[0] * jj) - 1];
    }
    b_loop_ub = div_s32(loop_ub, i4);
    for (i = 0; i <= b_loop_ub; i++) {
      DGS1_data[i + AAA->size[0] * jj] =
          y_m_data[((i3 + i4 * i) + UMCSENT->size[0] * jj) - 1];
    }
  }
  b_loop_ub = UMCSENT->size[0] * UMCSENT->size[1];
  UMCSENT->size[0] = c_loop_ub;
  UMCSENT->size[1] = d_loop_ub;
  emxEnsureCapacity_real_T(UMCSENT, b_loop_ub);
  y_m_data = UMCSENT->data;
  for (i = 0; i < d_loop_ub; i++) {
    for (jj = 0; jj < c_loop_ub; jj++) {
      y_m_data[jj + UMCSENT->size[0] * i] = DGS1_data[jj + AAA->size[0] * i];
    }
  }
  emxFree_real_T(&AAA);
  emxInit_real_T(&BAA, 2);
  b_loop_ub = BAA->size[0] * BAA->size[1];
  BAA->size[0] = b_result;
  BAA->size[1] = m1_size_idx_1;
  emxEnsureCapacity_real_T(BAA, b_loop_ub);
  BAA_data = BAA->data;
  b_loop_ub = input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < b_result; jj++) {
      BAA_data[jj + BAA->size[0] * i] = DGS10_data[jj + b_result * i];
    }
  }
  emxFree_real_T(&DGS1);
  b_loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < b_result; jj++) {
      BAA_data[jj + BAA->size[0] * (i + input_sizes_idx_1)] =
          AAA_data[jj + b_result * i];
    }
  }
  emxFree_real_T(&DGS10);
  b_loop_ub = c_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < b_result; jj++) {
      BAA_data[jj +
               BAA->size[0] * ((i + input_sizes_idx_1) + b_input_sizes_idx_1)] =
          y_m_data[jj + b_result * i];
    }
  }
  emxFree_real_T(&UMCSENT);
  b_loop_ub = y_mf->size[0] * y_mf->size[1];
  y_mf->size[0] = c_result;
  y_mf->size[1] = d_input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(y_mf, b_loop_ub);
  DGS1_data = y_mf->data;
  b_loop_ub = d_input_sizes_idx_1;
  for (i = 0; i < b_loop_ub; i++) {
    for (jj = 0; jj < c_result; jj++) {
      DGS1_data[jj + y_mf->size[0] * i] = BAA_data[jj + c_result * i];
    }
  }
  emxFree_real_T(&BAA);
  for (i = 0; i < sizes_idx_1; i++) {
    for (jj = 0; jj < c_result; jj++) {
      DGS1_data[jj + y_mf->size[0] * d_input_sizes_idx_1] = SP500_data[jj];
    }
  }
  emxFree_real_T(&U2RATE);
  return b_nHF;
}

/* End of code generation (getdata2.c) */
