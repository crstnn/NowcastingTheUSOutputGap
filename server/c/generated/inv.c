/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * inv.c
 *
 * Code generation for function 'inv'
 *
 */

/* Include files */
#include "inv.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include "xzgetrf.h"

/* Function Definitions */
void inv(const emxArray_real_T *x, emxArray_real_T *y)
{
  emxArray_int32_T *ipiv;
  emxArray_int32_T *p;
  emxArray_real_T *b_x;
  const double *x_data;
  double *b_x_data;
  double *y_data;
  int i;
  int j;
  int k;
  int *ipiv_data;
  int *p_data;
  x_data = x->data;
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    int yk;
    yk = y->size[0] * y->size[1];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    emxEnsureCapacity_real_T(y, yk);
    y_data = y->data;
    yk = x->size[0] * x->size[1];
    for (k = 0; k < yk; k++) {
      y_data[k] = x_data[k];
    }
  } else {
    int kAcol;
    int n;
    int pipk;
    int yk;
    n = x->size[0];
    yk = y->size[0] * y->size[1];
    y->size[0] = x->size[0];
    y->size[1] = x->size[1];
    emxEnsureCapacity_real_T(y, yk);
    y_data = y->data;
    kAcol = x->size[0] * x->size[1];
    for (k = 0; k < kAcol; k++) {
      y_data[k] = 0.0;
    }
    emxInit_real_T(&b_x, 2);
    yk = b_x->size[0] * b_x->size[1];
    b_x->size[0] = x->size[0];
    b_x->size[1] = x->size[1];
    emxEnsureCapacity_real_T(b_x, yk);
    b_x_data = b_x->data;
    for (k = 0; k < kAcol; k++) {
      b_x_data[k] = x_data[k];
    }
    emxInit_int32_T(&ipiv, 2);
    xzgetrf(x->size[0], x->size[0], b_x, x->size[0], ipiv);
    ipiv_data = ipiv->data;
    b_x_data = b_x->data;
    emxInit_int32_T(&p, 2);
    yk = p->size[0] * p->size[1];
    p->size[0] = 1;
    p->size[1] = x->size[0];
    emxEnsureCapacity_int32_T(p, yk);
    p_data = p->data;
    p_data[0] = 1;
    yk = 1;
    for (k = 2; k <= n; k++) {
      yk++;
      p_data[k - 1] = yk;
    }
    yk = ipiv->size[1];
    for (k = 0; k < yk; k++) {
      kAcol = ipiv_data[k];
      if (kAcol > k + 1) {
        pipk = p_data[kAcol - 1];
        p_data[kAcol - 1] = p_data[k];
        p_data[k] = pipk;
      }
    }
    emxFree_int32_T(&ipiv);
    for (k = 0; k < n; k++) {
      yk = p_data[k];
      y_data[k + y->size[0] * (yk - 1)] = 1.0;
      for (j = k + 1; j <= n; j++) {
        if (y_data[(j + y->size[0] * (yk - 1)) - 1] != 0.0) {
          for (i = j + 1; i <= n; i++) {
            y_data[(i + y->size[0] * (yk - 1)) - 1] -=
                y_data[(j + y->size[0] * (yk - 1)) - 1] *
                b_x_data[(i + b_x->size[0] * (j - 1)) - 1];
          }
        }
      }
    }
    emxFree_int32_T(&p);
    for (k = 0; k < n; k++) {
      yk = x->size[0] * k - 1;
      for (j = n; j >= 1; j--) {
        double d;
        kAcol = x->size[0] * (j - 1) - 1;
        pipk = j + yk;
        d = y_data[pipk];
        if (d != 0.0) {
          y_data[pipk] = d / b_x_data[j + kAcol];
          for (i = 0; i <= j - 2; i++) {
            int b_i;
            b_i = (i + yk) + 1;
            y_data[b_i] -= y_data[pipk] * b_x_data[(i + kAcol) + 1];
          }
        }
      }
    }
    emxFree_real_T(&b_x);
  }
}

/* End of code generation (inv.c) */
