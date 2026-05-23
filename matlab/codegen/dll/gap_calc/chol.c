/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: chol.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "chol.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : emxArray_real_T *A
 * Return Type  : void
 */
void cholesky(emxArray_real_T *A)
{
  double c;
  double ssq;
  int i;
  int i1;
  int i2;
  int ia;
  int iac;
  int idxAjj;
  int idxAjp1j;
  int info;
  int ix;
  int j;
  int jmax;
  int k;
  int n;
  boolean_T exitg1;
  n = A->size[1];
  if (A->size[1] != 0) {
    info = 0;
    j = 0;
    exitg1 = false;
    while ((!exitg1) && (j <= n - 1)) {
      idxAjj = j + j * n;
      ssq = 0.0;
      if (j >= 1) {
        for (k = 0; k < j; k++) {
          jmax = j + k * n;
          ssq += A->data[jmax] * A->data[jmax];
        }
      }
      ssq = A->data[idxAjj] - ssq;
      if (ssq > 0.0) {
        ssq = sqrt(ssq);
        A->data[idxAjj] = ssq;
        if (j + 1 < n) {
          jmax = (n - j) - 1;
          k = j + 2;
          idxAjp1j = idxAjj + 2;
          if ((jmax != 0) && (j != 0)) {
            ix = j;
            i = (j + n * (j - 1)) + 2;
            for (iac = k; n < 0 ? iac >= i : iac <= i; iac += n) {
              c = -A->data[ix];
              i1 = (iac + jmax) - 1;
              for (ia = iac; ia <= i1; ia++) {
                i2 = ((idxAjj + ia) - iac) + 1;
                A->data[i2] += A->data[ia - 1] * c;
              }
              ix += n;
            }
          }
          ssq = 1.0 / ssq;
          i = idxAjj + jmax;
          for (k = idxAjp1j; k <= i + 1; k++) {
            A->data[k - 1] *= ssq;
          }
        }
        j++;
      } else {
        A->data[idxAjj] = ssq;
        info = j + 1;
        exitg1 = true;
      }
    }
    if (info == 0) {
      jmax = n;
    } else {
      jmax = info - 1;
    }
    for (j = 2; j <= jmax; j++) {
      for (k = 0; k <= j - 2; k++) {
        A->data[k + A->size[0] * (j - 1)] = 0.0;
      }
    }
  }
}

/*
 * File trailer for chol.c
 *
 * [EOF]
 */
