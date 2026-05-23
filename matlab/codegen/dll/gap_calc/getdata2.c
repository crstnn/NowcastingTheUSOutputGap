/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: getdata2.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "getdata2.h"
#include "diff.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_rtwutil.h"
#include "gap_calc_types.h"
#include "mean.h"
#include "nullAssignment.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * %% Get Data
 *
 * Arguments    : const emxArray_real_T *GDPC1
 *                emxArray_real_T *FEDFUNDS
 *                emxArray_real_T *UMCSENT
 *                emxArray_real_T *U2RATE
 *                emxArray_real_T *CPIAUCSL
 *                emxArray_real_T *INDPRO
 *                emxArray_real_T *HOUST
 *                emxArray_real_T *SP500
 *                emxArray_real_T *BAA
 *                emxArray_real_T *AAA
 *                emxArray_real_T *DGS10
 *                emxArray_real_T *DGS1
 *                emxArray_real_T *y_mf
 *                double *nHF
 *                emxArray_real_T *rawdata
 * Return Type  : void
 */
void getdata2(const emxArray_real_T *GDPC1, emxArray_real_T *FEDFUNDS,
              emxArray_real_T *UMCSENT, emxArray_real_T *U2RATE,
              emxArray_real_T *CPIAUCSL, emxArray_real_T *INDPRO,
              emxArray_real_T *HOUST, emxArray_real_T *SP500,
              emxArray_real_T *BAA, emxArray_real_T *AAA,
              emxArray_real_T *DGS10, emxArray_real_T *DGS1,
              emxArray_real_T *y_mf, double *nHF, emxArray_real_T *rawdata)
{
  static const signed char trans_code_m[9] = {2, 0, 0, 1, 0, 0, 1, 1, 1};
  emxArray_real_T *b_result;
  emxArray_real_T *b_y_m;
  emxArray_real_T *c_result;
  emxArray_real_T *c_y_m;
  emxArray_real_T *d_result;
  emxArray_real_T *d_y_m;
  emxArray_real_T *e_y_m;
  emxArray_real_T *r;
  emxArray_real_T *spreads;
  emxArray_real_T *varargin_2;
  emxArray_real_T *y_adjust;
  emxArray_real_T *y_m;
  double b_rawdata[40];
  double q_to_fill;
  int b_nHF;
  int e_result;
  int i;
  int i1;
  int i2;
  int i3;
  int i4;
  int i5;
  int i6;
  int i7;
  int i8;
  int input_sizes_idx_0;
  int loop_ub;
  int m1_size_idx_1_tmp;
  int result;
  int sizes_idx_1;
  signed char b_input_sizes_idx_1;
  signed char c_input_sizes_idx_1;
  signed char d_input_sizes_idx_1;
  signed char e_input_sizes_idx_1;
  signed char f_input_sizes_idx_1;
  signed char g_input_sizes_idx_1;
  signed char input_sizes_idx_1;
  boolean_T empty_non_axis_sizes;
  if (FEDFUNDS->size[0] - BAA->size[0] != 0) {
    if (FEDFUNDS->size[0] > BAA->size[0]) {
      i = BAA->size[0];
      i1 = BAA->size[0];
      BAA->size[0]++;
      emxEnsureCapacity_real_T(BAA, i1);
      BAA->data[i] = rtNaN;
      i = AAA->size[0];
      i1 = AAA->size[0];
      AAA->size[0]++;
      emxEnsureCapacity_real_T(AAA, i1);
      AAA->data[i] = rtNaN;
      i = DGS10->size[0];
      i1 = DGS10->size[0];
      DGS10->size[0]++;
      emxEnsureCapacity_real_T(DGS10, i1);
      DGS10->data[i] = rtNaN;
      i = DGS1->size[0];
      i1 = DGS1->size[0];
      DGS1->size[0]++;
      emxEnsureCapacity_real_T(DGS1, i1);
      DGS1->data[i] = rtNaN;
    } else {
      i = FEDFUNDS->size[0];
      i1 = FEDFUNDS->size[0];
      FEDFUNDS->size[0]++;
      emxEnsureCapacity_real_T(FEDFUNDS, i1);
      FEDFUNDS->data[i] = rtNaN;
      i = UMCSENT->size[0];
      i1 = UMCSENT->size[0];
      UMCSENT->size[0]++;
      emxEnsureCapacity_real_T(UMCSENT, i1);
      UMCSENT->data[i] = rtNaN;
      i = U2RATE->size[0];
      i1 = U2RATE->size[0];
      U2RATE->size[0]++;
      emxEnsureCapacity_real_T(U2RATE, i1);
      U2RATE->data[i] = rtNaN;
      i = CPIAUCSL->size[0];
      i1 = CPIAUCSL->size[0];
      CPIAUCSL->size[0]++;
      emxEnsureCapacity_real_T(CPIAUCSL, i1);
      CPIAUCSL->data[i] = rtNaN;
      i = INDPRO->size[0];
      i1 = INDPRO->size[0];
      INDPRO->size[0]++;
      emxEnsureCapacity_real_T(INDPRO, i1);
      INDPRO->data[i] = rtNaN;
      i = HOUST->size[0];
      i1 = HOUST->size[0];
      HOUST->size[0]++;
      emxEnsureCapacity_real_T(HOUST, i1);
      HOUST->data[i] = rtNaN;
      i = SP500->size[0];
      i1 = SP500->size[0];
      SP500->size[0]++;
      emxEnsureCapacity_real_T(SP500, i1);
      SP500->data[i] = rtNaN;
    }
  }
  emxInit_real_T(&spreads, 2);
  /* construct term spread and BAA-AAA */
  i = spreads->size[0] * spreads->size[1];
  spreads->size[0] = DGS10->size[0];
  spreads->size[1] = 2;
  emxEnsureCapacity_real_T(spreads, i);
  loop_ub = DGS10->size[0];
  for (i = 0; i < loop_ub; i++) {
    spreads->data[i] = DGS10->data[i] - DGS1->data[i];
  }
  loop_ub = BAA->size[0];
  for (i = 0; i < loop_ub; i++) {
    spreads->data[i + spreads->size[0]] = BAA->data[i] - AAA->data[i];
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
  emxInit_real_T(&b_result, 2);
  i = b_result->size[0] * b_result->size[1];
  b_result->size[0] = result;
  i1 = input_sizes_idx_1 + b_input_sizes_idx_1;
  i2 = i1 + c_input_sizes_idx_1;
  i3 = i2 + d_input_sizes_idx_1;
  i4 = i3 + e_input_sizes_idx_1;
  i5 = (i4 + f_input_sizes_idx_1) + g_input_sizes_idx_1;
  i6 = i5 + sizes_idx_1;
  b_result->size[1] = i6;
  emxEnsureCapacity_real_T(b_result, i);
  loop_ub = input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7] = FEDFUNDS->data[i7];
    }
  }
  loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * input_sizes_idx_1] =
          UMCSENT->data[i7];
    }
  }
  loop_ub = c_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * i1] = U2RATE->data[i7];
    }
  }
  loop_ub = d_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * i2] = CPIAUCSL->data[i7];
    }
  }
  loop_ub = e_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * i3] = INDPRO->data[i7];
    }
  }
  loop_ub = f_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * i4] = HOUST->data[i7];
    }
  }
  loop_ub = g_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * ((((((i + input_sizes_idx_1) +
                                                   b_input_sizes_idx_1) +
                                                  c_input_sizes_idx_1) +
                                                 d_input_sizes_idx_1) +
                                                e_input_sizes_idx_1) +
                                               f_input_sizes_idx_1)] =
          spreads->data[i7 + spreads->size[0] * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (i7 = 0; i7 < result; i7++) {
      b_result->data[i7 + b_result->size[0] * i5] = SP500->data[i7];
    }
  }
  i = rawdata->size[0] * rawdata->size[1];
  rawdata->size[0] = result;
  rawdata->size[1] = i6;
  emxEnsureCapacity_real_T(rawdata, i);
  loop_ub = input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i6 = 0; i6 < result; i6++) {
      rawdata->data[i6] = FEDFUNDS->data[i6];
    }
  }
  loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i6 = 0; i6 < result; i6++) {
      rawdata->data[i6 + rawdata->size[0] * input_sizes_idx_1] =
          UMCSENT->data[i6];
    }
  }
  loop_ub = c_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i6 = 0; i6 < result; i6++) {
      rawdata->data[i6 + rawdata->size[0] * i1] = U2RATE->data[i6];
    }
  }
  loop_ub = d_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] * i2] = CPIAUCSL->data[i1];
    }
  }
  loop_ub = e_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] * i3] = INDPRO->data[i1];
    }
  }
  loop_ub = f_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] * i4] = HOUST->data[i1];
    }
  }
  loop_ub = g_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] * ((((((i + input_sizes_idx_1) +
                                                 b_input_sizes_idx_1) +
                                                c_input_sizes_idx_1) +
                                               d_input_sizes_idx_1) +
                                              e_input_sizes_idx_1) +
                                             f_input_sizes_idx_1)] =
          spreads->data[i1 + spreads->size[0] * i];
    }
  }
  emxFree_real_T(&spreads);
  for (i = 0; i < sizes_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] * i5] = SP500->data[i1];
    }
  }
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
  if (2 > b_result->size[1] - 3) {
    i = -1;
    i1 = -1;
  } else {
    i = 0;
    i1 = rawdata->size[1] - 4;
  }
  emxInit_real_T(&varargin_2, 2);
  loop_ub = b_result->size[0];
  i2 = varargin_2->size[0] * varargin_2->size[1];
  varargin_2->size[0] = b_result->size[0];
  varargin_2->size[1] = 3;
  emxEnsureCapacity_real_T(varargin_2, i2);
  for (i2 = 0; i2 < 3; i2++) {
    for (i3 = 0; i3 < loop_ub; i3++) {
      varargin_2->data[i3 + varargin_2->size[0] * i2] =
          b_result
              ->data[i3 + b_result->size[0] * ((i2 + rawdata->size[1]) - 3)];
    }
  }
  if (b_result->size[0] != 0) {
    result = rawdata->size[0];
  } else {
    if (rawdata->size[0] > 0) {
      result = rawdata->size[0];
    } else {
      result = 0;
    }
    if (rawdata->size[0] > result) {
      result = rawdata->size[0];
    }
    if (rawdata->size[0] > result) {
      result = rawdata->size[0];
    }
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || (b_result->size[0] != 0)) {
    input_sizes_idx_1 = 1;
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (b_result->size[0] != 0)) {
    b_input_sizes_idx_1 = 3;
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || ((b_result->size[0] != 0) && (i1 - i != 0))) {
    sizes_idx_1 = i1 - i;
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&c_result, 1);
  loop_ub = b_result->size[0];
  i2 = c_result->size[0];
  c_result->size[0] = b_result->size[0];
  emxEnsureCapacity_real_T(c_result, i2);
  for (i2 = 0; i2 < loop_ub; i2++) {
    c_result->data[i2] = b_result->data[i2];
  }
  emxInit_real_T(&d_result, 2);
  loop_ub = b_result->size[0];
  i2 = d_result->size[0] * d_result->size[1];
  d_result->size[0] = b_result->size[0];
  input_sizes_idx_0 = i1 - i;
  d_result->size[1] = input_sizes_idx_0;
  emxEnsureCapacity_real_T(d_result, i2);
  for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
    for (i2 = 0; i2 < loop_ub; i2++) {
      d_result->data[i2 + d_result->size[0] * i1] =
          b_result->data[i2 + b_result->size[0] * ((i + i1) + 1)];
    }
  }
  emxFree_real_T(&b_result);
  i = rawdata->size[0] * rawdata->size[1];
  rawdata->size[0] = result;
  rawdata->size[1] = (input_sizes_idx_1 + b_input_sizes_idx_1) + sizes_idx_1;
  emxEnsureCapacity_real_T(rawdata, i);
  loop_ub = input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1] = c_result->data[i1];
    }
  }
  loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] * (i + input_sizes_idx_1)] =
          varargin_2->data[i1 + result * i];
    }
  }
  emxFree_real_T(&varargin_2);
  for (i = 0; i < sizes_idx_1; i++) {
    for (i1 = 0; i1 < result; i1++) {
      rawdata->data[i1 + rawdata->size[0] *
                             ((i + input_sizes_idx_1) + b_input_sizes_idx_1)] =
          d_result->data[i1 + result * i];
    }
  }
  emxFree_real_T(&d_result);
  /* trans_code.m  is already in the correct order */
  /*     %% adjustment for consumer sentiment. Fill in the NaNs as the data was
   * not monthly early in the sample */
  rawdata->data[rawdata->size[0] * 4] = 88.3;
  /*  value of index Nov 1966 */
  for (input_sizes_idx_0 = 0; input_sizes_idx_0 < 133; input_sizes_idx_0++) {
    /*  639 is March 2020 */
    if (rtIsNaN(
            rawdata->data[(input_sizes_idx_0 + rawdata->size[0] * 4) + 1])) {
      rawdata->data[(input_sizes_idx_0 + rawdata->size[0] * 4) + 1] =
          rawdata->data[input_sizes_idx_0 + rawdata->size[0] * 4];
    }
  }
  emxInit_real_T(&y_adjust, 1);
  /*     %% Dynamic demeaning for consumer sentiment */
  /*  The Michigan consumer sentiment index appears to have experienced a */
  /*  persistent post-Covid level shift. To avoid treating this lower level */
  /*  as a directly comparable cyclical signal, demean sentiment using a */
  /*  40-month rolling mean. */
  loop_ub = rawdata->size[0];
  i = y_adjust->size[0];
  y_adjust->size[0] = rawdata->size[0];
  emxEnsureCapacity_real_T(y_adjust, i);
  for (i = 0; i < loop_ub; i++) {
    y_adjust->data[i] = rtNaN;
  }
  for (i = 0; i < 40; i++) {
    b_rawdata[i] = rawdata->data[i + rawdata->size[0] * 4];
  }
  q_to_fill = mean(b_rawdata);
  for (i = 0; i < 40; i++) {
    y_adjust->data[i] = rawdata->data[i + rawdata->size[0] * 4] - q_to_fill;
  }
  i = rawdata->size[0] - 41;
  for (sizes_idx_1 = 0; sizes_idx_1 <= i; sizes_idx_1++) {
    for (i1 = 0; i1 < 40; i1++) {
      b_rawdata[i1] =
          rawdata->data[((i1 + sizes_idx_1) + rawdata->size[0] * 4) + 1];
    }
    y_adjust->data[sizes_idx_1 + 40] =
        rawdata->data[(sizes_idx_1 + rawdata->size[0] * 4) + 40] -
        mean(b_rawdata);
  }
  loop_ub = y_adjust->size[0];
  for (i = 0; i < loop_ub; i++) {
    rawdata->data[i + rawdata->size[0] * 4] = y_adjust->data[i];
  }
  emxInit_real_T(&y_m, 2);
  /* rawdata.m     = rawdata.m(:,m_indi); */
  /* trans_code.m  = trans_code.m(m_indi',1); */
  b_nHF = rawdata->size[1];
  /* codegen */
  i = y_m->size[0] * y_m->size[1];
  y_m->size[0] = rawdata->size[0];
  y_m->size[1] = rawdata->size[1];
  emxEnsureCapacity_real_T(y_m, i);
  loop_ub = rawdata->size[0] * rawdata->size[1];
  for (i = 0; i < loop_ub; i++) {
    y_m->data[i] = 0.0;
  }
  i = y_adjust->size[0];
  y_adjust->size[0] = GDPC1->size[0];
  emxEnsureCapacity_real_T(y_adjust, i);
  loop_ub = GDPC1->size[0];
  for (i = 0; i < loop_ub; i++) {
    y_adjust->data[i] = 0.0;
  }
  /*  transform monthly data */
  i = rawdata->size[1];
  emxInit_real_T(&r, 1);
  for (sizes_idx_1 = 0; sizes_idx_1 < i; sizes_idx_1++) {
    d_input_sizes_idx_1 = trans_code_m[sizes_idx_1];
    if (d_input_sizes_idx_1 == 0) {
      loop_ub = rawdata->size[0];
      for (i1 = 0; i1 < loop_ub; i1++) {
        y_m->data[i1 + y_m->size[0] * sizes_idx_1] =
            rawdata->data[i1 + rawdata->size[0] * sizes_idx_1];
      }
    } else if (d_input_sizes_idx_1 == 1) {
      /* log difference or percentage change */
      loop_ub = rawdata->size[0];
      i1 = c_result->size[0];
      c_result->size[0] = rawdata->size[0];
      emxEnsureCapacity_real_T(c_result, i1);
      for (input_sizes_idx_0 = 0; input_sizes_idx_0 < loop_ub;
           input_sizes_idx_0++) {
        c_result->data[input_sizes_idx_0] = log(
            rawdata->data[input_sizes_idx_0 + rawdata->size[0] * sizes_idx_1]);
      }
      diff(c_result, r);
      y_m->data[y_m->size[0] * sizes_idx_1] = rtNaN;
      loop_ub = r->size[0];
      for (i1 = 0; i1 < loop_ub; i1++) {
        y_m->data[(i1 + y_m->size[0] * sizes_idx_1) + 1] = 100.0 * r->data[i1];
      }
    } else {
      /* differenced */
      loop_ub = rawdata->size[0];
      i1 = c_result->size[0];
      c_result->size[0] = rawdata->size[0];
      emxEnsureCapacity_real_T(c_result, i1);
      for (i1 = 0; i1 < loop_ub; i1++) {
        c_result->data[i1] = rawdata->data[i1 + rawdata->size[0] * sizes_idx_1];
      }
      diff(c_result, r);
      y_m->data[y_m->size[0] * sizes_idx_1] = rtNaN;
      loop_ub = r->size[0];
      for (i1 = 0; i1 < loop_ub; i1++) {
        y_m->data[(i1 + y_m->size[0] * sizes_idx_1) + 1] = r->data[i1];
      }
    }
  }
  /*  transform quarterly data data (see the code as above) */
  loop_ub = GDPC1->size[0];
  i = c_result->size[0];
  c_result->size[0] = GDPC1->size[0];
  emxEnsureCapacity_real_T(c_result, i);
  for (i = 0; i < loop_ub; i++) {
    c_result->data[i] = GDPC1->data[i];
  }
  i = GDPC1->size[0] - 1;
  for (input_sizes_idx_0 = 0; input_sizes_idx_0 <= i; input_sizes_idx_0++) {
    c_result->data[input_sizes_idx_0] = log(c_result->data[input_sizes_idx_0]);
  }
  diff(c_result, r);
  y_adjust->data[0] = rtNaN;
  loop_ub = r->size[0];
  emxFree_real_T(&c_result);
  for (i = 0; i < loop_ub; i++) {
    y_adjust->data[i + 1] = 100.0 * r->data[i];
  }
  emxFree_real_T(&r);
  /*  Cut first quarter of observations due to differencing */
  b_nullAssignment(y_adjust);
  nullAssignment(y_m);
  /* fill up the rest of the quarter of monthly observations with NaNs if */
  /* complete quarter is not yet there */
  emxInit_real_T(&b_y_m, 2);
  if (y_m->size[0] == 0) {
    loop_ub = 0;
  } else {
    loop_ub = (int)fmod(y_m->size[0], 3.0);
  }
  if (loop_ub > 0.0) {
    if (y_m->size[0] == 0) {
      loop_ub = 0;
    } else {
      loop_ub = (int)fmod(y_m->size[0], 3.0);
    }
    if (loop_ub == 2.0) {
      /* put 1 NaN if we have 2 months of the quarter */
      if ((y_m->size[0] != 0) && (y_m->size[1] != 0)) {
        result = y_m->size[1];
      } else if (y_m->size[1] != 0) {
        result = y_m->size[1];
      } else {
        result = 0;
      }
      empty_non_axis_sizes = (result == 0);
      if (empty_non_axis_sizes ||
          ((y_m->size[0] != 0) && (y_m->size[1] != 0))) {
        input_sizes_idx_0 = y_m->size[0];
      } else {
        input_sizes_idx_0 = 0;
      }
      if (empty_non_axis_sizes || (y_m->size[1] != 0)) {
        d_input_sizes_idx_1 = 1;
      } else {
        d_input_sizes_idx_1 = 0;
      }
      i = b_y_m->size[0] * b_y_m->size[1];
      b_y_m->size[0] = input_sizes_idx_0 + d_input_sizes_idx_1;
      b_y_m->size[1] = result;
      emxEnsureCapacity_real_T(b_y_m, i);
      for (i = 0; i < result; i++) {
        for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
          b_y_m->data[i1 + b_y_m->size[0] * i] =
              y_m->data[i1 + input_sizes_idx_0 * i];
        }
      }
      for (i = 0; i < result; i++) {
        loop_ub = d_input_sizes_idx_1;
        for (i1 = 0; i1 < loop_ub; i1++) {
          b_y_m->data[input_sizes_idx_0 + b_y_m->size[0] * i] = rtNaN;
        }
      }
      i = y_m->size[0] * y_m->size[1];
      y_m->size[0] = b_y_m->size[0];
      y_m->size[1] = b_y_m->size[1];
      emxEnsureCapacity_real_T(y_m, i);
      loop_ub = b_y_m->size[0] * b_y_m->size[1];
      for (i = 0; i < loop_ub; i++) {
        y_m->data[i] = b_y_m->data[i];
      }
    } else {
      if (y_m->size[0] == 0) {
        loop_ub = 0;
      } else {
        loop_ub = (int)fmod(y_m->size[0], 3.0);
      }
      if (loop_ub == 1.0) {
        /* put 2 NaN if we have 1 months of the quarter */
        if ((y_m->size[0] != 0) && (y_m->size[1] != 0)) {
          result = y_m->size[1];
        } else if (y_m->size[1] != 0) {
          result = y_m->size[1];
        } else {
          result = 0;
        }
        empty_non_axis_sizes = (result == 0);
        if (empty_non_axis_sizes ||
            ((y_m->size[0] != 0) && (y_m->size[1] != 0))) {
          input_sizes_idx_0 = y_m->size[0];
        } else {
          input_sizes_idx_0 = 0;
        }
        if (empty_non_axis_sizes || (y_m->size[1] != 0)) {
          d_input_sizes_idx_1 = 2;
        } else {
          d_input_sizes_idx_1 = 0;
        }
        i = b_y_m->size[0] * b_y_m->size[1];
        b_y_m->size[0] = input_sizes_idx_0 + d_input_sizes_idx_1;
        b_y_m->size[1] = result;
        emxEnsureCapacity_real_T(b_y_m, i);
        for (i = 0; i < result; i++) {
          for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
            b_y_m->data[i1 + b_y_m->size[0] * i] =
                y_m->data[i1 + input_sizes_idx_0 * i];
          }
        }
        for (i = 0; i < result; i++) {
          loop_ub = d_input_sizes_idx_1;
          for (i1 = 0; i1 < loop_ub; i1++) {
            b_y_m->data[(i1 + input_sizes_idx_0) + b_y_m->size[0] * i] = rtNaN;
          }
        }
        i = y_m->size[0] * y_m->size[1];
        y_m->size[0] = b_y_m->size[0];
        y_m->size[1] = b_y_m->size[1];
        emxEnsureCapacity_real_T(y_m, i);
        loop_ub = b_y_m->size[0] * b_y_m->size[1];
        for (i = 0; i < loop_ub; i++) {
          y_m->data[i] = b_y_m->data[i];
        }
      }
    }
  }
  /* fill up quarterly data with NaN if we have some monthly data */
  q_to_fill = (double)y_m->size[0] / 3.0 - (double)y_adjust->size[0];
  i = y_adjust->size[0];
  i1 = y_adjust->size[0];
  y_adjust->size[0] += (int)q_to_fill;
  emxEnsureCapacity_real_T(y_adjust, i1);
  loop_ub = (int)q_to_fill;
  for (i1 = 0; i1 < loop_ub; i1++) {
    y_adjust->data[i + i1] = rtNaN;
  }
  /* stack the monthly observations into a form for the quarterly VAR */
  if (1 > y_m->size[0]) {
    i = 1;
    i1 = -1;
  } else {
    i = 3;
    i1 = y_m->size[0] - 1;
  }
  if (2 > y_m->size[0]) {
    i2 = 0;
    i3 = 1;
    i4 = -1;
  } else {
    i2 = 1;
    i3 = 3;
    i4 = y_m->size[0] - 1;
  }
  if (3 > y_m->size[0]) {
    i5 = 0;
    i6 = 1;
    i7 = -1;
  } else {
    i5 = 2;
    i6 = 3;
    i7 = y_m->size[0] - 1;
  }
  loop_ub = div_s32_floor(i1, i);
  if ((loop_ub + 1 != 0) && (y_m->size[1] != 0)) {
    result = loop_ub + 1;
  } else {
    i8 = div_s32_floor(i4 - i2, i3) + 1;
    if ((i8 != 0) && (y_m->size[1] != 0)) {
      result = i8;
    } else {
      input_sizes_idx_0 = div_s32_floor(i7 - i5, i6) + 1;
      if ((input_sizes_idx_0 != 0) && (y_m->size[1] != 0)) {
        result = input_sizes_idx_0;
      } else {
        if (loop_ub + 1 > 0) {
          result = div_s32_floor(i1, i) + 1;
        } else {
          result = 0;
        }
        if (i8 > result) {
          result = div_s32_floor(i4 - i2, i3) + 1;
        }
        if (input_sizes_idx_0 > result) {
          result = input_sizes_idx_0;
        }
      }
    }
  }
  empty_non_axis_sizes = (result == 0);
  if (empty_non_axis_sizes || ((loop_ub + 1 != 0) && (y_m->size[1] != 0))) {
    input_sizes_idx_1 = (signed char)y_m->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((div_s32_floor(i4 - i2, i3) + 1 != 0) && (y_m->size[1] != 0))) {
    b_input_sizes_idx_1 = (signed char)y_m->size[1];
  } else {
    b_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((div_s32_floor(i7 - i5, i6) + 1 != 0) && (y_m->size[1] != 0))) {
    d_input_sizes_idx_1 = (signed char)y_m->size[1];
  } else {
    d_input_sizes_idx_1 = 0;
  }
  m1_size_idx_1_tmp =
      (input_sizes_idx_1 + b_input_sizes_idx_1) + d_input_sizes_idx_1;
  if ((result != 0) && (m1_size_idx_1_tmp != 0)) {
    e_result = result;
  } else if (y_adjust->size[0] != 0) {
    e_result = y_adjust->size[0];
  } else if (result > 0) {
    e_result = result;
  } else {
    e_result = 0;
  }
  empty_non_axis_sizes = (e_result == 0);
  if (empty_non_axis_sizes || ((result != 0) && (m1_size_idx_1_tmp != 0))) {
    c_input_sizes_idx_1 = (signed char)m1_size_idx_1_tmp;
  } else {
    c_input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes || (y_adjust->size[0] != 0)) {
    sizes_idx_1 = 1;
  } else {
    sizes_idx_1 = 0;
  }
  input_sizes_idx_0 = y_m->size[1];
  i1 = b_y_m->size[0] * b_y_m->size[1];
  b_y_m->size[0] = loop_ub + 1;
  b_y_m->size[1] = y_m->size[1];
  emxEnsureCapacity_real_T(b_y_m, i1);
  for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
    for (i8 = 0; i8 <= loop_ub; i8++) {
      b_y_m->data[i8 + b_y_m->size[0] * i1] =
          y_m->data[i * i8 + y_m->size[0] * i1];
    }
  }
  emxInit_real_T(&c_y_m, 2);
  loop_ub = y_m->size[1];
  i = c_y_m->size[0] * c_y_m->size[1];
  c_y_m->size[0] = div_s32_floor(i4 - i2, i3) + 1;
  c_y_m->size[1] = y_m->size[1];
  emxEnsureCapacity_real_T(c_y_m, i);
  for (i = 0; i < loop_ub; i++) {
    input_sizes_idx_0 = div_s32_floor(i4 - i2, i3);
    for (i1 = 0; i1 <= input_sizes_idx_0; i1++) {
      c_y_m->data[i1 + c_y_m->size[0] * i] =
          y_m->data[(i2 + i3 * i1) + y_m->size[0] * i];
    }
  }
  emxInit_real_T(&d_y_m, 2);
  input_sizes_idx_0 = y_m->size[1] - 1;
  i = d_y_m->size[0] * d_y_m->size[1];
  d_y_m->size[0] = div_s32_floor(i7 - i5, i6) + 1;
  d_y_m->size[1] = y_m->size[1];
  emxEnsureCapacity_real_T(d_y_m, i);
  for (i = 0; i <= input_sizes_idx_0; i++) {
    loop_ub = div_s32_floor(i7 - i5, i6);
    for (i1 = 0; i1 <= loop_ub; i1++) {
      d_y_m->data[i1 + d_y_m->size[0] * i] =
          y_m->data[(i5 + i6 * i1) + y_m->size[0] * i];
    }
  }
  i = y_m->size[0] * y_m->size[1];
  y_m->size[0] = d_y_m->size[0];
  y_m->size[1] = d_y_m->size[1];
  emxEnsureCapacity_real_T(y_m, i);
  loop_ub = d_y_m->size[1];
  for (i = 0; i < loop_ub; i++) {
    input_sizes_idx_0 = d_y_m->size[0];
    for (i1 = 0; i1 < input_sizes_idx_0; i1++) {
      y_m->data[i1 + y_m->size[0] * i] = d_y_m->data[i1 + d_y_m->size[0] * i];
    }
  }
  emxFree_real_T(&d_y_m);
  emxInit_real_T(&e_y_m, 2);
  i = e_y_m->size[0] * e_y_m->size[1];
  e_y_m->size[0] = result;
  e_y_m->size[1] = m1_size_idx_1_tmp;
  emxEnsureCapacity_real_T(e_y_m, i);
  loop_ub = input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      e_y_m->data[i1 + e_y_m->size[0] * i] = b_y_m->data[i1 + result * i];
    }
  }
  emxFree_real_T(&b_y_m);
  loop_ub = b_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      e_y_m->data[i1 + e_y_m->size[0] * (i + input_sizes_idx_1)] =
          c_y_m->data[i1 + result * i];
    }
  }
  emxFree_real_T(&c_y_m);
  loop_ub = d_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < result; i1++) {
      e_y_m->data[i1 + e_y_m->size[0] *
                           ((i + input_sizes_idx_1) + b_input_sizes_idx_1)] =
          y_m->data[i1 + result * i];
    }
  }
  emxFree_real_T(&y_m);
  i = y_mf->size[0] * y_mf->size[1];
  y_mf->size[0] = e_result;
  y_mf->size[1] = c_input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(y_mf, i);
  loop_ub = c_input_sizes_idx_1;
  for (i = 0; i < loop_ub; i++) {
    for (i1 = 0; i1 < e_result; i1++) {
      y_mf->data[i1 + y_mf->size[0] * i] = e_y_m->data[i1 + e_result * i];
    }
  }
  emxFree_real_T(&e_y_m);
  for (i = 0; i < sizes_idx_1; i++) {
    for (i1 = 0; i1 < e_result; i1++) {
      y_mf->data[i1 + y_mf->size[0] * c_input_sizes_idx_1] = y_adjust->data[i1];
    }
  }
  emxFree_real_T(&y_adjust);
  *nHF = b_nHF;
}

/*
 * File trailer for getdata2.c
 *
 * [EOF]
 */
