/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: gap_calc.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "gap_calc.h"
#include "BN_state_space.h"
#include "Bayes_MF_BN.h"
#include "combineVectorElements.h"
#include "find.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "getdata2.h"
#include "rt_nonfinite.h"
#include "scenario_nowcast.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * select monthly indicators to include
 *  1: FFR        2: term spread   3:  BAA-AAA   4: S&P 500
 *  5: sentiment  6: unem          7: inflation  8: IP
 *  9: housing
 *
 * Arguments    : const emxArray_real_T *GDPC1
 *                const emxArray_real_T *FEDFUNDS
 *                const emxArray_real_T *UMCSENT
 *                const emxArray_real_T *U2RATE
 *                const emxArray_real_T *CPIAUCSL
 *                const emxArray_real_T *INDPRO
 *                const emxArray_real_T *HOUST
 *                const emxArray_real_T *SP500
 *                const emxArray_real_T *BAA
 *                const emxArray_real_T *AAA
 *                const emxArray_real_T *DGS10
 *                const emxArray_real_T *DGS1
 *                emxArray_real_T *ret_val
 * Return Type  : void
 */
void gap_calc(const emxArray_real_T *GDPC1, const emxArray_real_T *FEDFUNDS,
              const emxArray_real_T *UMCSENT, const emxArray_real_T *U2RATE,
              const emxArray_real_T *CPIAUCSL, const emxArray_real_T *INDPRO,
              const emxArray_real_T *HOUST, const emxArray_real_T *SP500,
              const emxArray_real_T *BAA, const emxArray_real_T *AAA,
              const emxArray_real_T *DGS10, const emxArray_real_T *DGS1,
              emxArray_real_T *ret_val)
{
  emxArray_boolean_T *r;
  emxArray_boolean_T *r2;
  emxArray_boolean_T *r3;
  emxArray_boolean_T *r4;
  emxArray_int32_T *r1;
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
  double cf_data[366];
  double Hardcoded_forecast_data[186];
  double BVAR_obj_mean_vector_data[61];
  double d;
  double ind_end_estimation;
  double nHF;
  int BVAR_obj_mean_vector_size[2];
  int Hardcoded_forecast_size[2];
  int cf_size[2];
  int i;
  int i1;
  int i2;
  int i3;
  int index_completed_quarter;
  int k;
  int last;
  emxInit_real_T(&gap, 1);
  /* This is just to track the date */
  i = gap->size[0];
  gap->size[0] = FEDFUNDS->size[0];
  emxEnsureCapacity_real_T(gap, i);
  last = FEDFUNDS->size[0] - 1;
  for (i = 0; i <= last; i++) {
    gap->data[i] = FEDFUNDS->data[i];
  }
  emxInit_real_T(&b_UMCSENT, 1);
  i = b_UMCSENT->size[0];
  b_UMCSENT->size[0] = UMCSENT->size[0];
  emxEnsureCapacity_real_T(b_UMCSENT, i);
  last = UMCSENT->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_UMCSENT->data[i] = UMCSENT->data[i];
  }
  emxInit_real_T(&b_U2RATE, 1);
  i = b_U2RATE->size[0];
  b_U2RATE->size[0] = U2RATE->size[0];
  emxEnsureCapacity_real_T(b_U2RATE, i);
  last = U2RATE->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_U2RATE->data[i] = U2RATE->data[i];
  }
  emxInit_real_T(&b_CPIAUCSL, 1);
  i = b_CPIAUCSL->size[0];
  b_CPIAUCSL->size[0] = CPIAUCSL->size[0];
  emxEnsureCapacity_real_T(b_CPIAUCSL, i);
  last = CPIAUCSL->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_CPIAUCSL->data[i] = CPIAUCSL->data[i];
  }
  emxInit_real_T(&b_INDPRO, 1);
  i = b_INDPRO->size[0];
  b_INDPRO->size[0] = INDPRO->size[0];
  emxEnsureCapacity_real_T(b_INDPRO, i);
  last = INDPRO->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_INDPRO->data[i] = INDPRO->data[i];
  }
  emxInit_real_T(&b_HOUST, 1);
  i = b_HOUST->size[0];
  b_HOUST->size[0] = HOUST->size[0];
  emxEnsureCapacity_real_T(b_HOUST, i);
  last = HOUST->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_HOUST->data[i] = HOUST->data[i];
  }
  emxInit_real_T(&b_SP500, 1);
  i = b_SP500->size[0];
  b_SP500->size[0] = SP500->size[0];
  emxEnsureCapacity_real_T(b_SP500, i);
  last = SP500->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_SP500->data[i] = SP500->data[i];
  }
  emxInit_real_T(&b_BAA, 1);
  i = b_BAA->size[0];
  b_BAA->size[0] = BAA->size[0];
  emxEnsureCapacity_real_T(b_BAA, i);
  last = BAA->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_BAA->data[i] = BAA->data[i];
  }
  emxInit_real_T(&b_AAA, 1);
  i = b_AAA->size[0];
  b_AAA->size[0] = AAA->size[0];
  emxEnsureCapacity_real_T(b_AAA, i);
  last = AAA->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_AAA->data[i] = AAA->data[i];
  }
  emxInit_real_T(&b_DGS10, 1);
  i = b_DGS10->size[0];
  b_DGS10->size[0] = DGS10->size[0];
  emxEnsureCapacity_real_T(b_DGS10, i);
  last = DGS10->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_DGS10->data[i] = DGS10->data[i];
  }
  emxInit_real_T(&b_DGS1, 1);
  i = b_DGS1->size[0];
  b_DGS1->size[0] = DGS1->size[0];
  emxEnsureCapacity_real_T(b_DGS1, i);
  last = DGS1->size[0] - 1;
  for (i = 0; i <= last; i++) {
    b_DGS1->data[i] = DGS1->data[i];
  }
  emxInit_real_T(&y_mf, 2);
  emxInit_real_T(&rawdata, 2);
  emxInit_boolean_T(&r, 2);
  getdata2(GDPC1, gap, b_UMCSENT, b_U2RATE, b_CPIAUCSL, b_INDPRO, b_HOUST,
           b_SP500, b_BAA, b_AAA, b_DGS10, b_DGS1, y_mf, &nHF, rawdata);
  /* ind_end_estimation = max(find(sum(isfinite(y_mf),2)==size(y_mf,2))); */
  /* check for first non */
  i = r->size[0] * r->size[1];
  r->size[0] = y_mf->size[0];
  r->size[1] = y_mf->size[1];
  emxEnsureCapacity_boolean_T(r, i);
  last = y_mf->size[0] * y_mf->size[1];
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
  for (i = 0; i < last; i++) {
    r->data[i] = rtIsNaN(y_mf->data[i]);
  }
  emxInit_int32_T(&r1, 1);
  emxInit_boolean_T(&r2, 1);
  combineVectorElements(r, r1);
  i = r2->size[0];
  r2->size[0] = r1->size[0];
  emxEnsureCapacity_boolean_T(r2, i);
  last = r1->size[0];
  for (i = 0; i < last; i++) {
    r2->data[i] = (r1->data[i] > 0);
  }
  eml_find(r2, r1);
  i = gap->size[0];
  gap->size[0] = r1->size[0];
  emxEnsureCapacity_real_T(gap, i);
  last = r1->size[0];
  for (i = 0; i < last; i++) {
    gap->data[i] = (double)r1->data[i] - 1.0;
  }
  last = gap->size[0];
  if (gap->size[0] <= 2) {
    if (gap->size[0] == 1) {
      ind_end_estimation = gap->data[0];
    } else if (gap->data[0] > gap->data[gap->size[0] - 1]) {
      ind_end_estimation = gap->data[gap->size[0] - 1];
    } else {
      ind_end_estimation = gap->data[0];
    }
  } else {
    ind_end_estimation = gap->data[0];
    for (k = 2; k <= last; k++) {
      d = gap->data[k - 1];
      if (ind_end_estimation > d) {
        ind_end_estimation = d;
      }
    }
  }
  emxInit_real_T(&b_y_mf, 2);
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
  if (1.0 > ind_end_estimation) {
    last = 0;
  } else {
    last = (int)ind_end_estimation;
  }
  k = y_mf->size[1];
  i = b_y_mf->size[0] * b_y_mf->size[1];
  b_y_mf->size[0] = last;
  b_y_mf->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(b_y_mf, i);
  for (i = 0; i < k; i++) {
    for (i1 = 0; i1 < last; i1++) {
      b_y_mf->data[i1 + b_y_mf->size[0] * i] =
          y_mf->data[i1 + y_mf->size[0] * i];
    }
  }
  emxInit_real_T(&BVAR_obj_A_post, 2);
  emxInit_real_T(&BVAR_obj_SIGMA, 2);
  emxInit_real_T(&BVAR_obj_resid, 2);
  emxInit_real_T(&BVAR_obj_y, 2);
  emxInit_real_T(&BVAR_obj_X, 2);
  Bayes_MF_BN(b_y_mf, nHF, y_mf->size[1], gap, BVAR_obj_mean_vector_data,
              BVAR_obj_mean_vector_size, BVAR_obj_A_post, BVAR_obj_SIGMA,
              BVAR_obj_resid, BVAR_obj_y, BVAR_obj_X);
  /*     %% Produce Output Gap up till latest quarter with full information */
  /* Find quarter where data is complete */
  i = r->size[0] * r->size[1];
  r->size[0] = y_mf->size[0];
  r->size[1] = y_mf->size[1];
  emxEnsureCapacity_boolean_T(r, i);
  last = y_mf->size[0] * y_mf->size[1];
  emxFree_real_T(&b_y_mf);
  emxFree_real_T(&BVAR_obj_X);
  emxFree_real_T(&BVAR_obj_y);
  emxFree_real_T(&BVAR_obj_resid);
  for (i = 0; i < last; i++) {
    r->data[i] = rtIsInf(y_mf->data[i]);
  }
  emxInit_boolean_T(&r3, 2);
  i = r3->size[0] * r3->size[1];
  r3->size[0] = y_mf->size[0];
  r3->size[1] = y_mf->size[1];
  emxEnsureCapacity_boolean_T(r3, i);
  last = y_mf->size[0] * y_mf->size[1];
  for (i = 0; i < last; i++) {
    r3->data[i] = rtIsNaN(y_mf->data[i]);
  }
  emxInit_boolean_T(&r4, 2);
  i = r4->size[0] * r4->size[1];
  r4->size[0] = r->size[0];
  r4->size[1] = r->size[1];
  emxEnsureCapacity_boolean_T(r4, i);
  last = r->size[0] * r->size[1];
  for (i = 0; i < last; i++) {
    r4->data[i] = ((!r->data[i]) && (!r3->data[i]));
  }
  emxFree_boolean_T(&r3);
  emxFree_boolean_T(&r);
  combineVectorElements(r4, r1);
  i = r2->size[0];
  r2->size[0] = r1->size[0];
  emxEnsureCapacity_boolean_T(r2, i);
  last = r1->size[0];
  emxFree_boolean_T(&r4);
  for (i = 0; i < last; i++) {
    r2->data[i] = (r1->data[i] == y_mf->size[1]);
  }
  eml_find(r2, r1);
  i = gap->size[0];
  gap->size[0] = r1->size[0];
  emxEnsureCapacity_real_T(gap, i);
  last = r1->size[0];
  emxFree_boolean_T(&r2);
  for (i = 0; i < last; i++) {
    gap->data[i] = r1->data[i];
  }
  emxFree_int32_T(&r1);
  last = gap->size[0];
  if (gap->size[0] <= 2) {
    if (gap->size[0] == 1) {
      index_completed_quarter = (int)gap->data[0];
    } else if (gap->data[0] < gap->data[gap->size[0] - 1]) {
      index_completed_quarter = (int)gap->data[gap->size[0] - 1];
    } else {
      index_completed_quarter = (int)gap->data[0];
    }
  } else {
    index_completed_quarter = (int)gap->data[0];
    for (k = 2; k <= last; k++) {
      i = (int)gap->data[k - 1];
      if (index_completed_quarter < i) {
        index_completed_quarter = i;
      }
    }
  }
  emxInit_real_T(&c_y_mf, 2);
  last = y_mf->size[1];
  i = c_y_mf->size[0] * c_y_mf->size[1];
  c_y_mf->size[0] = index_completed_quarter;
  c_y_mf->size[1] = y_mf->size[1];
  emxEnsureCapacity_real_T(c_y_mf, i);
  for (i = 0; i < last; i++) {
    for (i1 = 0; i1 < index_completed_quarter; i1++) {
      c_y_mf->data[i1 + c_y_mf->size[0] * i] =
          y_mf->data[i1 + y_mf->size[0] * i];
    }
  }
  BN_state_space(c_y_mf, BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size,
                 BVAR_obj_A_post, y_mf->size[1], gap);
  /* Convert log deviation to percentage deviation */
  /*  Convert log deviation to percentage deviation */
  last = gap->size[0];
  emxFree_real_T(&c_y_mf);
  for (i = 0; i < last; i++) {
    gap->data[i] /= 100.0;
  }
  last = gap->size[0];
  for (k = 0; k < last; k++) {
    gap->data[k] = exp(gap->data[k]);
  }
  /*  I have put 6 quarters of nowcast/forecast. Feel free to change this */
  Hardcoded_forecast_size[0] = 6;
  Hardcoded_forecast_size[1] = y_mf->size[1];
  last = 6 * y_mf->size[1];
  for (i = 0; i < last; i++) {
    Hardcoded_forecast_data[i] = rtNaN;
  }
  /*  Put whatever realized monthly data into the first row */
  if (index_completed_quarter + 1U > (unsigned int)y_mf->size[0]) {
    i = 0;
    i1 = -1;
  } else {
    i = index_completed_quarter;
    i1 = y_mf->size[0] - 1;
  }
  last = y_mf->size[1];
  for (i2 = 0; i2 < last; i2++) {
    k = i1 - i;
    for (i3 = 0; i3 <= k; i3++) {
      Hardcoded_forecast_data[i3 + 6 * i2] =
          y_mf->data[(i + i3) + y_mf->size[0] * i2];
    }
  }
  /*     %% */
  /*  Nowcast or Forecast the Gap */
  last = y_mf->size[1] - 1;
  for (i = 0; i <= last; i++) {
    for (i1 = 0; i1 < index_completed_quarter; i1++) {
      y_mf->data[i1 + index_completed_quarter * i] =
          y_mf->data[i1 + y_mf->size[0] * i];
    }
  }
  i = y_mf->size[0] * y_mf->size[1];
  y_mf->size[0] = index_completed_quarter;
  y_mf->size[1] = last + 1;
  emxEnsureCapacity_real_T(y_mf, i);
  scenario_nowcast(y_mf, Hardcoded_forecast_data, Hardcoded_forecast_size,
                   BVAR_obj_mean_vector_data, BVAR_obj_mean_vector_size,
                   BVAR_obj_A_post, BVAR_obj_SIGMA, b_UMCSENT, cf_data,
                   cf_size);
  /*     %% */
  /*  report_current_quarter_forecast(rawdata,cf,yearlab,index_completed_quarter)
   */
  /*  Reporting the nowcast/forecast output gap */
  /*  forecast_hor = size(Scenario_gap,1)-size(gap,1); */
  /* Quarter =
   * convert_quarter(yearlab(index_completed_quarter+1:index_completed_quarter+forecast_hor));
   */
  emxFree_real_T(&BVAR_obj_SIGMA);
  emxFree_real_T(&BVAR_obj_A_post);
  emxFree_real_T(&y_mf);
  if (index_completed_quarter + 1U > (unsigned int)b_UMCSENT->size[0]) {
    index_completed_quarter = 0;
    i = 0;
  } else {
    i = b_UMCSENT->size[0];
  }
  /*  Display the output gap forecast or nowcast */
  /* Output_gap_forecast_or_nowcast = table(Quarter,Nowcast_or_Forecast_Gap); */
  i1 = ret_val->size[0];
  ret_val->size[0] = (gap->size[0] + i) - index_completed_quarter;
  emxEnsureCapacity_real_T(ret_val, i1);
  last = gap->size[0];
  for (i1 = 0; i1 < last; i1++) {
    ret_val->data[i1] = 100.0 * (gap->data[i1] - 1.0);
  }
  last = i - index_completed_quarter;
  for (i = 0; i < last; i++) {
    ret_val->data[i + gap->size[0]] =
        b_UMCSENT->data[index_completed_quarter + i];
  }
  emxFree_real_T(&b_UMCSENT);
  emxFree_real_T(&gap);
}

/*
 * File trailer for gap_calc.c
 *
 * [EOF]
 */
