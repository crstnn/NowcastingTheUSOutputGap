/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: _coder_gap_calc_api.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "_coder_gap_calc_api.h"
#include "_coder_gap_calc_mex.h"

/* Variable Definitions */
emlrtCTX emlrtRootTLSGlobal = NULL;

emlrtContext emlrtContextGlobal = {
    true,                                                 /* bFirstTime */
    false,                                                /* bInitialized */
    131610U,                                              /* fVersionInfo */
    NULL,                                                 /* fErrorFunction */
    "gap_calc",                                           /* fFunctionName */
    NULL,                                                 /* fRTCallStack */
    false,                                                /* bDebugMode */
    {2045744189U, 2170104910U, 2743257031U, 4284093946U}, /* fSigWrd */
    NULL                                                  /* fSigMem */
};

/* Function Declarations */
static void b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
                               const emlrtMsgIdentifier *parentId,
                               emxArray_real_T *y);

static void c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
                               const emlrtMsgIdentifier *msgId,
                               emxArray_real_T *ret);

static void emlrt_marshallIn(const emlrtStack *sp, const mxArray *GDPC1,
                             const char_T *identifier, emxArray_real_T *y);

static const mxArray *emlrt_marshallOut(const emxArray_real_T *u);

static void emxEnsureCapacity_real_T(emxArray_real_T *emxArray,
                                     int32_T oldNumel);

static void emxFree_real_T(emxArray_real_T **pEmxArray);

static void emxInit_real_T(const emlrtStack *sp, emxArray_real_T **pEmxArray,
                           int32_T numDimensions, boolean_T doPush);

/* Function Definitions */
/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *u
 *                const emlrtMsgIdentifier *parentId
 *                emxArray_real_T *y
 * Return Type  : void
 */
static void b_emlrt_marshallIn(const emlrtStack *sp, const mxArray *u,
                               const emlrtMsgIdentifier *parentId,
                               emxArray_real_T *y)
{
  c_emlrt_marshallIn(sp, emlrtAlias(u), parentId, y);
  emlrtDestroyArray(&u);
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *src
 *                const emlrtMsgIdentifier *msgId
 *                emxArray_real_T *ret
 * Return Type  : void
 */
static void c_emlrt_marshallIn(const emlrtStack *sp, const mxArray *src,
                               const emlrtMsgIdentifier *msgId,
                               emxArray_real_T *ret)
{
  static const int32_T dims = -1;
  int32_T i;
  int32_T i1;
  const boolean_T b = true;
  emlrtCheckVsBuiltInR2012b((emlrtCTX)sp, msgId, src, (const char_T *)"double",
                            false, 1U, (void *)&dims, &b, &i);
  ret->allocatedSize = i;
  i1 = ret->size[0];
  ret->size[0] = i;
  emxEnsureCapacity_real_T(ret, i1);
  ret->data = (real_T *)emlrtMxGetData(src);
  ret->canFreeData = false;
  emlrtDestroyArray(&src);
}

/*
 * Arguments    : const emlrtStack *sp
 *                const mxArray *GDPC1
 *                const char_T *identifier
 *                emxArray_real_T *y
 * Return Type  : void
 */
static void emlrt_marshallIn(const emlrtStack *sp, const mxArray *GDPC1,
                             const char_T *identifier, emxArray_real_T *y)
{
  emlrtMsgIdentifier thisId;
  thisId.fIdentifier = (const char_T *)identifier;
  thisId.fParent = NULL;
  thisId.bParentIsCell = false;
  b_emlrt_marshallIn(sp, emlrtAlias(GDPC1), &thisId, y);
  emlrtDestroyArray(&GDPC1);
}

/*
 * Arguments    : const emxArray_real_T *u
 * Return Type  : const mxArray *
 */
static const mxArray *emlrt_marshallOut(const emxArray_real_T *u)
{
  static const int32_T i = 0;
  const mxArray *m;
  const mxArray *y;
  y = NULL;
  m = emlrtCreateNumericArray(1, (const void *)&i, mxDOUBLE_CLASS, mxREAL);
  emlrtMxSetData((mxArray *)m, &u->data[0]);
  emlrtSetDimensions((mxArray *)m, &u->size[0], 1);
  emlrtAssign(&y, m);
  return y;
}

/*
 * Arguments    : emxArray_real_T *emxArray
 *                int32_T oldNumel
 * Return Type  : void
 */
static void emxEnsureCapacity_real_T(emxArray_real_T *emxArray,
                                     int32_T oldNumel)
{
  int32_T i;
  int32_T newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }
  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }
  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }
    while (i < newNumel) {
      if (i > 1073741823) {
        i = MAX_int32_T;
      } else {
        i *= 2;
      }
    }
    newData = emlrtCallocMex((uint32_T)i, sizeof(real_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(real_T) * oldNumel);
      if (emxArray->canFreeData) {
        emlrtFreeMex(emxArray->data);
      }
    }
    emxArray->data = (real_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

/*
 * Arguments    : emxArray_real_T **pEmxArray
 * Return Type  : void
 */
static void emxFree_real_T(emxArray_real_T **pEmxArray)
{
  if (*pEmxArray != (emxArray_real_T *)NULL) {
    if (((*pEmxArray)->data != (real_T *)NULL) && (*pEmxArray)->canFreeData) {
      emlrtFreeMex((*pEmxArray)->data);
    }
    emlrtFreeMex((*pEmxArray)->size);
    emlrtFreeMex(*pEmxArray);
    *pEmxArray = (emxArray_real_T *)NULL;
  }
}

/*
 * Arguments    : const emlrtStack *sp
 *                emxArray_real_T **pEmxArray
 *                int32_T numDimensions
 *                boolean_T doPush
 * Return Type  : void
 */
static void emxInit_real_T(const emlrtStack *sp, emxArray_real_T **pEmxArray,
                           int32_T numDimensions, boolean_T doPush)
{
  emxArray_real_T *emxArray;
  int32_T i;
  *pEmxArray = (emxArray_real_T *)emlrtMallocMex(sizeof(emxArray_real_T));
  if (doPush) {
    emlrtPushHeapReferenceStackR2021a((emlrtCTX)sp, false, (void *)pEmxArray,
                                      (void *)&emxFree_real_T, NULL, NULL,
                                      NULL);
  }
  emxArray = *pEmxArray;
  emxArray->data = (real_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int32_T *)emlrtMallocMex(sizeof(int32_T) * numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

/*
 * Arguments    : const mxArray * const prhs[12]
 *                const mxArray **plhs
 * Return Type  : void
 */
void gap_calc_api(const mxArray *const prhs[12], const mxArray **plhs)
{
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  emxArray_real_T *AAA;
  emxArray_real_T *BAA;
  emxArray_real_T *CPIAUCSL;
  emxArray_real_T *DGS1;
  emxArray_real_T *DGS10;
  emxArray_real_T *FEDFUNDS;
  emxArray_real_T *GDPC1;
  emxArray_real_T *HOUST;
  emxArray_real_T *INDPRO;
  emxArray_real_T *SP500;
  emxArray_real_T *U2RATE;
  emxArray_real_T *UMCSENT;
  emxArray_real_T *ret_val;
  st.tls = emlrtRootTLSGlobal;
  emlrtHeapReferenceStackEnterFcnR2012b(&st);
  emxInit_real_T(&st, &GDPC1, 1, true);
  emxInit_real_T(&st, &FEDFUNDS, 1, true);
  emxInit_real_T(&st, &UMCSENT, 1, true);
  emxInit_real_T(&st, &U2RATE, 1, true);
  emxInit_real_T(&st, &CPIAUCSL, 1, true);
  emxInit_real_T(&st, &INDPRO, 1, true);
  emxInit_real_T(&st, &HOUST, 1, true);
  emxInit_real_T(&st, &SP500, 1, true);
  emxInit_real_T(&st, &BAA, 1, true);
  emxInit_real_T(&st, &AAA, 1, true);
  emxInit_real_T(&st, &DGS10, 1, true);
  emxInit_real_T(&st, &DGS1, 1, true);
  emxInit_real_T(&st, &ret_val, 1, true);
  /* Marshall function inputs */
  GDPC1->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[0]), "GDPC1", GDPC1);
  FEDFUNDS->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[1]), "FEDFUNDS", FEDFUNDS);
  UMCSENT->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[2]), "UMCSENT", UMCSENT);
  U2RATE->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[3]), "U2RATE", U2RATE);
  CPIAUCSL->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[4]), "CPIAUCSL", CPIAUCSL);
  INDPRO->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[5]), "INDPRO", INDPRO);
  HOUST->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[6]), "HOUST", HOUST);
  SP500->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[7]), "SP500", SP500);
  BAA->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[8]), "BAA", BAA);
  AAA->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[9]), "AAA", AAA);
  DGS10->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[10]), "DGS10", DGS10);
  DGS1->canFreeData = false;
  emlrt_marshallIn(&st, emlrtAlias(prhs[11]), "DGS1", DGS1);
  /* Invoke the target function */
  gap_calc(GDPC1, FEDFUNDS, UMCSENT, U2RATE, CPIAUCSL, INDPRO, HOUST, SP500,
           BAA, AAA, DGS10, DGS1, ret_val);
  /* Marshall function outputs */
  ret_val->canFreeData = false;
  *plhs = emlrt_marshallOut(ret_val);
  emxFree_real_T(&ret_val);
  emxFree_real_T(&DGS1);
  emxFree_real_T(&DGS10);
  emxFree_real_T(&AAA);
  emxFree_real_T(&BAA);
  emxFree_real_T(&SP500);
  emxFree_real_T(&HOUST);
  emxFree_real_T(&INDPRO);
  emxFree_real_T(&CPIAUCSL);
  emxFree_real_T(&U2RATE);
  emxFree_real_T(&UMCSENT);
  emxFree_real_T(&FEDFUNDS);
  emxFree_real_T(&GDPC1);
  emlrtHeapReferenceStackLeaveFcnR2012b(&st);
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void gap_calc_atexit(void)
{
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtEnterRtStackR2012b(&st);
  emlrtLeaveRtStackR2012b(&st);
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
  gap_calc_xil_terminate();
  gap_calc_xil_shutdown();
  emlrtExitTimeCleanup(&emlrtContextGlobal);
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void gap_calc_initialize(void)
{
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  mexFunctionCreateRootTLS();
  st.tls = emlrtRootTLSGlobal;
  emlrtClearAllocCountR2012b(&st, false, 0U, NULL);
  emlrtEnterRtStackR2012b(&st);
  emlrtFirstTimeR2012b(emlrtRootTLSGlobal);
}

/*
 * Arguments    : void
 * Return Type  : void
 */
void gap_calc_terminate(void)
{
  emlrtStack st = {
      NULL, /* site */
      NULL, /* tls */
      NULL  /* prev */
  };
  st.tls = emlrtRootTLSGlobal;
  emlrtLeaveRtStackR2012b(&st);
  emlrtDestroyRootTLS(&emlrtRootTLSGlobal);
}

/*
 * File trailer for _coder_gap_calc_api.c
 *
 * [EOF]
 */
