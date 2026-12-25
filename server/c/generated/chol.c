/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * chol.c
 *
 * Code generation for function 'chol'
 *
 */

/* Include files */
#include "chol.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
void chol(emxArray_real_T *A)
{
  double *A_data;
  int b_k;
  int k;
  int mrows;
  int n;
  int nmj;
  A_data = A->data;
  mrows = A->size[0];
  nmj = A->size[0];
  n = A->size[1];
  if (nmj <= n) {
    n = nmj;
  }
  if (n != 0) {
    int info;
    int j;
    bool exitg1;
    info = 0;
    j = 0;
    exitg1 = false;
    while (!exitg1 && (j <= n - 1)) {
      double c;
      double ssq;
      int idxAjj;
      idxAjj = j + j * mrows;
      ssq = 0.0;
      if (j >= 1) {
        for (k = 0; k < j; k++) {
          c = A_data[j + k * mrows];
          ssq += c * c;
        }
      }
      ssq = A_data[idxAjj] - ssq;
      if (ssq > 0.0) {
        ssq = sqrt(ssq);
        A_data[idxAjj] = ssq;
        if (j + 1 < n) {
          nmj = (n - j) - 1;
          if ((nmj != 0) && (j != 0)) {
            int i;
            int ix;
            ix = j;
            i = (j + mrows * (j - 1)) + 2;
            for (k = j + 2; mrows < 0 ? k >= i : k <= i; k += mrows) {
              int i1;
              c = -A_data[ix];
              i1 = k + nmj;
              for (b_k = k; b_k < i1; b_k++) {
                int i2;
                i2 = ((idxAjj + b_k) - k) + 1;
                A_data[i2] += A_data[b_k - 1] * c;
              }
              ix += mrows;
            }
          }
          ssq = 1.0 / ssq;
          nmj += idxAjj;
          for (b_k = idxAjj + 2; b_k <= nmj + 1; b_k++) {
            A_data[b_k - 1] *= ssq;
          }
        }
        j++;
      } else {
        A_data[idxAjj] = ssq;
        info = j + 1;
        exitg1 = true;
      }
    }
    if (info != 0) {
      n = info - 1;
    }
    for (k = 2; k <= n; k++) {
      for (b_k = 0; b_k <= k - 2; b_k++) {
        A_data[b_k + A->size[0] * (k - 1)] = 0.0;
      }
    }
  }
}

/* End of code generation (chol.c) */
