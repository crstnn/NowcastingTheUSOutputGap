/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xzgetrf.c
 *
 * Code generation for function 'xzgetrf'
 *
 */

/* Include files */
#include "xzgetrf.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
int xzgetrf(int m, int n, emxArray_real_T *A, int lda, emxArray_int32_T *ipiv)
{
  double *A_data;
  int ijA;
  int info;
  int j;
  int jy;
  int k;
  int yk;
  int *ipiv_data;
  A_data = A->data;
  if (m <= n) {
    jy = m;
  } else {
    jy = n;
  }
  yk = ipiv->size[0] * ipiv->size[1];
  ipiv->size[0] = 1;
  ipiv->size[1] = jy;
  emxEnsureCapacity_int32_T(ipiv, yk);
  ipiv_data = ipiv->data;
  if (jy > 0) {
    ipiv_data[0] = 1;
    yk = 1;
    for (k = 2; k <= jy; k++) {
      yk++;
      ipiv_data[k - 1] = yk;
    }
  }
  info = 0;
  if ((m >= 1) && (n >= 1)) {
    int u0;
    u0 = m - 1;
    if (u0 > n) {
      u0 = n;
    }
    for (j = 0; j < u0; j++) {
      double temp;
      int b;
      int jA;
      int mmj;
      mmj = m - j;
      b = j * (lda + 1);
      if (mmj - 1 < 0) {
        yk = -1;
      } else {
        yk = 0;
        if (mmj - 1 > 0) {
          temp = fabs(A_data[b]);
          for (k = 2; k <= mmj; k++) {
            double s;
            s = fabs(A_data[(b + k) - 1]);
            if (s > temp) {
              yk = k - 1;
              temp = s;
            }
          }
        }
      }
      if (A_data[b + yk] != 0.0) {
        if (yk != 0) {
          jy = j + yk;
          ipiv_data[j] = jy + 1;
          for (k = 0; k < n; k++) {
            yk = k * lda;
            jA = j + yk;
            temp = A_data[jA];
            yk += jy;
            A_data[jA] = A_data[yk];
            A_data[yk] = temp;
          }
        }
        yk = b + mmj;
        for (k = b + 2; k <= yk; k++) {
          A_data[k - 1] /= A_data[b];
        }
      } else {
        info = j + 1;
      }
      yk = n - j;
      jy = b + lda;
      jA = jy;
      for (k = 0; k <= yk - 2; k++) {
        temp = A_data[jy + k * lda];
        if (temp != 0.0) {
          int i;
          i = mmj + jA;
          for (ijA = jA + 2; ijA <= i; ijA++) {
            A_data[ijA - 1] += A_data[((b + ijA) - jA) - 1] * -temp;
          }
        }
        jA += lda;
      }
    }
    if ((info == 0) && (m <= n) &&
        !(A_data[(m + A->size[0] * (m - 1)) - 1] != 0.0)) {
      info = m;
    }
  }
  return info;
}

/* End of code generation (xzgetrf.c) */
