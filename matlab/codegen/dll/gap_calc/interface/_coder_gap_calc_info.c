/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: _coder_gap_calc_info.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "_coder_gap_calc_info.h"
#include "emlrt.h"
#include "tmwtypes.h"

/* Function Declarations */
static const mxArray *emlrtMexFcnResolvedFunctionsInfo(void);

/* Function Definitions */
/*
 * Arguments    : void
 * Return Type  : const mxArray *
 */
static const mxArray *emlrtMexFcnResolvedFunctionsInfo(void)
{
  const mxArray *nameCaptureInfo;
  const char_T *data[10] = {
      "789ced5add72d240144e9daa9df1771cc707f001b4a50eb65e09948015d254feac52d325"
      "59d2342189d90dd05e39be800fe28d8fd00b2fbcf4ce1b2fbcd3b157"
      "be810d21345422687ea0e99e19667bfa2d7bf63b877c9c59969a7b529ca328ea3a659bbe"
      "668fd78e5f47c7af9bfdff5fa086ed343ed71fafbafc23d7fc8bd4fc",
      "e07deef9effa23afa91876b1eda8a00507ef14b496a4021597f775481910694a1b0a3da4"
      "2929b02cb560c9ed3096d7a25dd0c0b120ebefcc2ee4e592d9a28c5d"
      "74b243c5ed0cf271e8e2fbedc209dff909f3c179e4c39aa7519d01fe32bb9d7954af2068"
      "a03a6f20acd6d72092b1a6d73513eb26ce019d35b43dc8e33aa37578",
      "80b0a48ae55d58296d38783a5b2fa6ca85549ae3350172ed445d043ac70385bfd71af0d9"
      "f1c967c1938f8d88100b00834450f12e79c6b31141331b0a8ca65e6e"
      "3c9c7af5933741bd6e4cc8c73d1e0dcd5fe8adb7f3f36b6f4a54f1bedf7df331ca788e4d"
      "2b5ed723dea49fc73b1ef16e9ec2a54a196c65929d4ce9199334d806",
      "da7bda64d327fb603df6e1c419b70fcae5bbf711d5fa871eeb9f8de7fa4f1dd67df2b932"
      "868f83a7c13e445c91e6d24ccf9f962e7ff219afe1196f180fa57eae"
      "241e97b06751e9c9db5f5f22d5e7cfe2fdb751c6732ceefacc2f35c49ab098645939bf07"
      "e4179bd9e58eb2161f7d3e6fcf77503aa929a80d8ce9e9f2a1cf78db",
      "9ef186f150ea6627af57b2b8ea71f5c712d1632a783d36c58e4cb389ee83e632ffbc261b"
      "98418d02d1e3d8ebf1654f5e36a243831760fbcceaf12bcf78c37828"
      "75eb27cfaa595cf558b991207a4c05afc7155d6436208d981abd5205c9cde554b5a8e4e2"
      "a3c7871eeb9fd7f38beb2e7f141f074f331cc200430ee98087d3eb93",
      "fd7e9f42973f8aaf8387f37d3a94c458f7cbbf1e93f30bcb82d6e7f5d4623adb6e77c595"
      "fc43766fad24b7f95a959c2fcfac3eeff8e443fa64db489f4cfae459"
      "d261d227ff7dfd59d361bf7db2db1fc5c719110f5560481aa7dabb8d4a9711364c1e07d7"
      "278b63f83a7828f53b9dc408ef6144adcfb56da2cf9605adcfcfd12a",
      "cebd38fe141d0879d045f456a196cc9173e5997fbe23fbdd41e5355590b0a4a940e19a9a"
      "01ad8d4cef5ce3b3cf78ad31bc1d3c947a8e4e66accf37d6df13ddb6"
      "2ce8e75265cac5440518e286914bbddeef68d94ac18c515f4d747b34af5b637839b8d5d6"
      "9b8a7586fae419cdd1d96aff9efc59d56dc933de301e4a3dff4ca6f3",
      "336f6c75fbd28745a2db54f0ba9d31e902bb69e4ba7467a9999371030a4c3246e7d244b7"
      "47f3ba3d8697838feeb6cfae6ecb63783b7838baedd56dc757b7b7be"
      "10ddb62c68dd2e36365f9757d358c8af54560ff20585aec007a4df9e79ddf67b9e4dee7d"
      "0cf325f73e828947ee7dd846ee7dfcdbfa71d5e91d9fbcc8fd0fdbc8",
      "fd8fff8b47ee7fd846ee7f4cb6fe6fdb11aedf",
      ""};
  nameCaptureInfo = NULL;
  emlrtNameCaptureMxArrayR2016a(&data[0], 17544U, &nameCaptureInfo);
  return nameCaptureInfo;
}

/*
 * Arguments    : void
 * Return Type  : mxArray *
 */
mxArray *emlrtMexFcnProperties(void)
{
  mxArray *xEntryPoints;
  mxArray *xInputs;
  mxArray *xResult;
  const char_T *epFieldName[6] = {
      "Name",           "NumberOfInputs", "NumberOfOutputs",
      "ConstantInputs", "FullPath",       "TimeStamp"};
  const char_T *propFieldName[5] = {"Version", "ResolvedFunctions",
                                    "EntryPoints", "CoverageInfo",
                                    "IsPolymorphic"};
  xEntryPoints =
      emlrtCreateStructMatrix(1, 1, 6, (const char_T **)&epFieldName[0]);
  xInputs = emlrtCreateLogicalMatrix(1, 12);
  emlrtSetField(xEntryPoints, 0, (const char_T *)"Name",
                emlrtMxCreateString((const char_T *)"gap_calc"));
  emlrtSetField(xEntryPoints, 0, (const char_T *)"NumberOfInputs",
                emlrtMxCreateDoubleScalar(12.0));
  emlrtSetField(xEntryPoints, 0, (const char_T *)"NumberOfOutputs",
                emlrtMxCreateDoubleScalar(1.0));
  emlrtSetField(xEntryPoints, 0, (const char_T *)"ConstantInputs", xInputs);
  emlrtSetField(
      xEntryPoints, 0, (const char_T *)"FullPath",
      emlrtMxCreateString(
          (const char_T *)"C:"
                          "\\Users\\crstn\\Desktop\\outputGapProject\\Nowcastin"
                          "gTheUSOutputGapBE\\MATLAB_code_v2\\gap_calc.m"));
  emlrtSetField(xEntryPoints, 0, (const char_T *)"TimeStamp",
                emlrtMxCreateDoubleScalar(739572.6530902778));
  xResult =
      emlrtCreateStructMatrix(1, 1, 5, (const char_T **)&propFieldName[0]);
  emlrtSetField(
      xResult, 0, (const char_T *)"Version",
      emlrtMxCreateString((const char_T *)"9.10.0.1739362 (R2021a) Update 5"));
  emlrtSetField(xResult, 0, (const char_T *)"ResolvedFunctions",
                (mxArray *)emlrtMexFcnResolvedFunctionsInfo());
  emlrtSetField(xResult, 0, (const char_T *)"EntryPoints", xEntryPoints);
  return xResult;
}

/*
 * File trailer for _coder_gap_calc_info.c
 *
 * [EOF]
 */
