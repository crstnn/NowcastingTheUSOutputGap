/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mldivide.c
 *
 * Code generation for function 'mldivide'
 *
 */

/* Include files */
#include "mldivide.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "qrsolve.h"
#include "rt_nonfinite.h"
#include "xgeqp3.h"
#include "xzgetrf.h"

/* Function Definitions */
void b_mldivide(const emxArray_real_T *A, emxArray_real_T *B)
{
  emxArray_int32_T *jpvt;
  emxArray_real_T *b_A;
  emxArray_real_T *b_B;
  emxArray_real_T *c_B;
  emxArray_real_T *tau;
  const double *A_data;
  double *B_data;
  double *b_A_data;
  double *b_B_data;
  double *c_B_data;
  int b_i;
  int i;
  int j;
  int jBcol;
  int kAcol;
  int *jpvt_data;
  bool guard1;
  B_data = B->data;
  A_data = A->data;
  emxInit_real_T(&b_A, 2);
  emxInit_real_T(&tau, 1);
  emxInit_int32_T(&jpvt, 2);
  emxInit_real_T(&b_B, 2);
  emxInit_real_T(&c_B, 2);
  guard1 = false;
  if ((A->size[0] == 0) || (A->size[1] == 0)) {
    guard1 = true;
  } else {
    bool b;
    b = ((B->size[0] == 0) || (B->size[1] == 0));
    if (b) {
      guard1 = true;
    } else if (A->size[0] == A->size[1]) {
      double temp;
      int b_unnamed_idx_1;
      int loop_ub;
      int n;
      int nrhs;
      int rankA;
      kAcol = A->size[0];
      n = A->size[1];
      if (kAcol <= n) {
        n = kAcol;
      }
      kAcol = B->size[0];
      if (kAcol <= n) {
        n = kAcol;
      }
      nrhs = B->size[1];
      kAcol = b_A->size[0] * b_A->size[1];
      b_A->size[0] = A->size[0];
      b_A->size[1] = A->size[1];
      emxEnsureCapacity_real_T(b_A, kAcol);
      b_A_data = b_A->data;
      kAcol = A->size[0] * A->size[1];
      for (j = 0; j < kAcol; j++) {
        b_A_data[j] = A_data[j];
      }
      xzgetrf(n, n, b_A, A->size[0], jpvt);
      jpvt_data = jpvt->data;
      b_A_data = b_A->data;
      for (i = 0; i <= n - 2; i++) {
        kAcol = jpvt_data[i];
        if (kAcol != i + 1) {
          for (j = 0; j < nrhs; j++) {
            temp = B_data[i + B->size[0] * j];
            B_data[i + B->size[0] * j] = B_data[(kAcol + B->size[0] * j) - 1];
            B_data[(kAcol + B->size[0] * j) - 1] = temp;
          }
        }
      }
      if (B->size[1] != 0) {
        for (i = 0; i < nrhs; i++) {
          jBcol = B->size[0] * i;
          for (j = 0; j < n; j++) {
            kAcol = b_A->size[0] * j;
            rankA = j + jBcol;
            if (B_data[rankA] != 0.0) {
              for (b_i = j + 2; b_i <= n; b_i++) {
                b_unnamed_idx_1 = (b_i + jBcol) - 1;
                B_data[b_unnamed_idx_1] -=
                    B_data[rankA] * b_A_data[(b_i + kAcol) - 1];
              }
            }
          }
        }
      }
      loop_ub = B->size[0];
      kAcol = c_B->size[0] * c_B->size[1];
      c_B->size[0] = loop_ub;
      c_B->size[1] = nrhs;
      emxEnsureCapacity_real_T(c_B, kAcol);
      b_B_data = c_B->data;
      kAcol = B->size[0] * B->size[1];
      for (i = 0; i < kAcol; i++) {
        b_B_data[i] = B_data[i];
      }
      if (B->size[1] != 0) {
        for (i = 0; i < nrhs; i++) {
          jBcol = B->size[0] * i - 1;
          for (j = n; j >= 1; j--) {
            kAcol = b_A->size[0] * (j - 1) - 1;
            rankA = j + jBcol;
            temp = b_B_data[rankA];
            if (temp != 0.0) {
              b_B_data[rankA] = temp / b_A_data[j + kAcol];
              for (b_i = 0; b_i <= j - 2; b_i++) {
                b_unnamed_idx_1 = (b_i + jBcol) + 1;
                b_B_data[b_unnamed_idx_1] -=
                    b_B_data[rankA] * b_A_data[(b_i + kAcol) + 1];
              }
            }
          }
        }
      }
      for (j = 0; j < nrhs; j++) {
        for (i = 0; i < loop_ub; i++) {
          B_data[i + B->size[0] * j] = b_B_data[i + c_B->size[0] * j];
        }
      }
    } else {
      int b_unnamed_idx_1;
      int rankA;
      kAcol = b_A->size[0] * b_A->size[1];
      b_A->size[0] = A->size[0];
      b_A->size[1] = A->size[1];
      emxEnsureCapacity_real_T(b_A, kAcol);
      b_A_data = b_A->data;
      kAcol = A->size[0] * A->size[1];
      for (j = 0; j < kAcol; j++) {
        b_A_data[j] = A_data[j];
      }
      xgeqp3(b_A, tau, jpvt);
      jpvt_data = jpvt->data;
      b_B_data = tau->data;
      b_A_data = b_A->data;
      rankA = rankFromQR(b_A);
      kAcol = b_B->size[0] * b_B->size[1];
      b_B->size[0] = B->size[0];
      b_unnamed_idx_1 = B->size[1];
      b_B->size[1] = b_unnamed_idx_1;
      emxEnsureCapacity_real_T(b_B, kAcol);
      c_B_data = b_B->data;
      kAcol = B->size[0] * B->size[1];
      for (j = 0; j < kAcol; j++) {
        c_B_data[j] = B_data[j];
      }
      jBcol = b_A->size[1];
      kAcol = B->size[0] * B->size[1];
      B->size[0] = b_A->size[1];
      emxEnsureCapacity_real_T(B, kAcol);
      B_data = B->data;
      for (i = 0; i < b_unnamed_idx_1; i++) {
        for (j = 0; j < jBcol; j++) {
          B_data[j + B->size[0] * i] = 0.0;
        }
      }
      kAcol = b_A->size[0];
      jBcol = b_A->size[1];
      if (kAcol <= jBcol) {
        jBcol = kAcol;
      }
      for (j = 0; j < jBcol; j++) {
        kAcol = b_A->size[0];
        if (b_B_data[j] != 0.0) {
          for (b_i = 0; b_i < b_unnamed_idx_1; b_i++) {
            double temp;
            temp = c_B_data[j + b_B->size[0] * b_i];
            for (i = j + 2; i <= kAcol; i++) {
              temp += b_A_data[(i + b_A->size[0] * j) - 1] *
                      c_B_data[(i + b_B->size[0] * b_i) - 1];
            }
            temp *= b_B_data[j];
            if (temp != 0.0) {
              c_B_data[j + b_B->size[0] * b_i] -= temp;
              for (i = j + 2; i <= kAcol; i++) {
                c_B_data[(i + b_B->size[0] * b_i) - 1] -=
                    b_A_data[(i + b_A->size[0] * j) - 1] * temp;
              }
            }
          }
        }
      }
      for (b_i = 0; b_i < b_unnamed_idx_1; b_i++) {
        for (j = 0; j < rankA; j++) {
          B_data[(jpvt_data[j] + B->size[0] * b_i) - 1] =
              c_B_data[j + b_B->size[0] * b_i];
        }
        for (i = rankA; i >= 1; i--) {
          kAcol = jpvt_data[i - 1];
          B_data[(kAcol + B->size[0] * b_i) - 1] /=
              b_A_data[(i + b_A->size[0] * (i - 1)) - 1];
          for (j = 0; j <= i - 2; j++) {
            B_data[(jpvt_data[j] + B->size[0] * b_i) - 1] -=
                B_data[(kAcol + B->size[0] * b_i) - 1] *
                b_A_data[j + b_A->size[0] * (i - 1)];
          }
        }
      }
    }
  }
  if (guard1) {
    unsigned int unnamed_idx_1;
    unnamed_idx_1 = (unsigned int)B->size[1];
    jBcol = A->size[1];
    kAcol = B->size[0] * B->size[1];
    B->size[0] = A->size[1];
    B->size[1] = (int)unnamed_idx_1;
    emxEnsureCapacity_real_T(B, kAcol);
    B_data = B->data;
    kAcol = (int)unnamed_idx_1;
    for (j = 0; j < kAcol; j++) {
      for (i = 0; i < jBcol; i++) {
        B_data[i + B->size[0] * j] = 0.0;
      }
    }
  }
  emxFree_real_T(&c_B);
  emxFree_real_T(&b_B);
  emxFree_int32_T(&jpvt);
  emxFree_real_T(&tau);
  emxFree_real_T(&b_A);
}

void mldivide(const emxArray_real_T *A, emxArray_real_T *B)
{
  emxArray_int32_T *jpvt;
  emxArray_real_T *b_A;
  emxArray_real_T *b_B;
  emxArray_real_T *tau;
  const double *A_data;
  double *B_data;
  double *b_A_data;
  double *b_B_data;
  double *tau_data;
  int b_i;
  int i;
  int *jpvt_data;
  B_data = B->data;
  A_data = A->data;
  emxInit_real_T(&b_A, 2);
  emxInit_real_T(&tau, 1);
  emxInit_int32_T(&jpvt, 2);
  emxInit_real_T(&b_B, 1);
  if ((A->size[0] == 0) || (A->size[1] == 0) || (B->size[0] == 0)) {
    int b_kAcol;
    int kAcol;
    kAcol = A->size[1];
    b_kAcol = B->size[0];
    B->size[0] = A->size[1];
    emxEnsureCapacity_real_T(B, b_kAcol);
    B_data = B->data;
    for (i = 0; i < kAcol; i++) {
      B_data[i] = 0.0;
    }
  } else if (A->size[0] == A->size[1]) {
    double temp;
    int LDA;
    int b_kAcol;
    int n;
    b_kAcol = A->size[0];
    n = A->size[1];
    if (b_kAcol <= n) {
      n = b_kAcol;
    }
    b_kAcol = B->size[0];
    if (b_kAcol <= n) {
      n = b_kAcol;
    }
    b_kAcol = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, b_kAcol);
    b_A_data = b_A->data;
    b_kAcol = A->size[0] * A->size[1];
    for (i = 0; i < b_kAcol; i++) {
      b_A_data[i] = A_data[i];
    }
    xzgetrf(n, n, b_A, A->size[0], jpvt);
    jpvt_data = jpvt->data;
    b_A_data = b_A->data;
    LDA = b_A->size[0];
    for (i = 0; i <= n - 2; i++) {
      b_kAcol = jpvt_data[i];
      if (b_kAcol != i + 1) {
        temp = B_data[i];
        B_data[i] = B_data[b_kAcol - 1];
        B_data[b_kAcol - 1] = temp;
      }
    }
    for (i = 0; i < n; i++) {
      b_kAcol = LDA * i;
      if (B_data[i] != 0.0) {
        for (b_i = i + 2; b_i <= n; b_i++) {
          B_data[b_i - 1] -= B_data[i] * b_A_data[(b_i + b_kAcol) - 1];
        }
      }
    }
    for (i = n; i >= 1; i--) {
      int kAcol;
      kAcol = LDA * (i - 1);
      temp = B_data[i - 1];
      if (temp != 0.0) {
        temp /= b_A_data[(i + kAcol) - 1];
        B_data[i - 1] = temp;
        for (b_i = 0; b_i <= i - 2; b_i++) {
          B_data[b_i] -= B_data[i - 1] * b_A_data[b_i + kAcol];
        }
      }
    }
  } else {
    int LDA;
    int b_kAcol;
    int kAcol;
    b_kAcol = b_A->size[0] * b_A->size[1];
    b_A->size[0] = A->size[0];
    b_A->size[1] = A->size[1];
    emxEnsureCapacity_real_T(b_A, b_kAcol);
    b_A_data = b_A->data;
    b_kAcol = A->size[0] * A->size[1];
    for (i = 0; i < b_kAcol; i++) {
      b_A_data[i] = A_data[i];
    }
    xgeqp3(b_A, tau, jpvt);
    jpvt_data = jpvt->data;
    tau_data = tau->data;
    b_A_data = b_A->data;
    LDA = rankFromQR(b_A);
    kAcol = B->size[0];
    b_kAcol = b_B->size[0];
    b_B->size[0] = kAcol;
    emxEnsureCapacity_real_T(b_B, b_kAcol);
    b_B_data = b_B->data;
    for (i = 0; i < kAcol; i++) {
      b_B_data[i] = B_data[i];
    }
    kAcol = b_A->size[1];
    b_kAcol = B->size[0];
    B->size[0] = b_A->size[1];
    emxEnsureCapacity_real_T(B, b_kAcol);
    B_data = B->data;
    for (i = 0; i < kAcol; i++) {
      B_data[i] = 0.0;
    }
    b_kAcol = b_A->size[0];
    kAcol = b_A->size[1];
    if (b_kAcol <= kAcol) {
      kAcol = b_kAcol;
    }
    for (b_i = 0; b_i < kAcol; b_i++) {
      b_kAcol = b_A->size[0];
      if (tau_data[b_i] != 0.0) {
        double temp;
        temp = b_B_data[b_i];
        for (i = b_i + 2; i <= b_kAcol; i++) {
          temp += b_A_data[(i + b_A->size[0] * b_i) - 1] * b_B_data[i - 1];
        }
        temp *= tau_data[b_i];
        if (temp != 0.0) {
          b_B_data[b_i] -= temp;
          for (i = b_i + 2; i <= b_kAcol; i++) {
            b_B_data[i - 1] -= b_A_data[(i + b_A->size[0] * b_i) - 1] * temp;
          }
        }
      }
    }
    for (i = 0; i < LDA; i++) {
      B_data[jpvt_data[i] - 1] = b_B_data[i];
    }
    for (i = LDA; i >= 1; i--) {
      b_kAcol = jpvt_data[i - 1];
      B_data[b_kAcol - 1] /= b_A_data[(i + b_A->size[0] * (i - 1)) - 1];
      for (b_i = 0; b_i <= i - 2; b_i++) {
        B_data[jpvt_data[b_i] - 1] -=
            B_data[b_kAcol - 1] * b_A_data[b_i + b_A->size[0] * (i - 1)];
      }
    }
  }
  emxFree_real_T(&b_B);
  emxFree_int32_T(&jpvt);
  emxFree_real_T(&tau);
  emxFree_real_T(&b_A);
}

/* End of code generation (mldivide.c) */
