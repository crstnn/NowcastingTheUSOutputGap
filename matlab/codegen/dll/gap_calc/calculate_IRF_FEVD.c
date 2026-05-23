/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: calculate_IRF_FEVD.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "calculate_IRF_FEVD.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "mtimes.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Benjamin Wong
 *  Monash University
 *  Edited July 2019
 *  Calculates Impulse Response Function and Forecast variance decomposition
 *  from a VAR
 *  This function should be used in conjuction with olsvar or the BVAR
 *  function
 *  Inputs
 * phi                The VAR Coefficients
 * A0                 The impact matrix for identification
 * hor                The maximum horizon of the IRF and FEVD
 * varagin            Enter 'FEVD' if want to compute variance decomposition
 *
 *  OUTPUTS
 *  IRF               The estimated impulse response function
 *  FEVD              The calculated variance decomposition
 *  Preliminaries
 *
 * Arguments    : const emxArray_real_T *phi
 *                const emxArray_real_T *A0
 *                emxArray_real_T *IRF
 * Return Type  : void
 */
void calculate_IRF_FEVD(const emxArray_real_T *phi, const emxArray_real_T *A0,
                        emxArray_real_T *IRF)
{
  emxArray_real_T *F;
  emxArray_real_T *aBuffer;
  emxArray_real_T *bigeye;
  emxArray_real_T *c;
  emxArray_real_T *cBuffer;
  emxArray_real_T *result;
  double p;
  double t;
  int i;
  int input_sizes_idx_1;
  int jj;
  int k;
  int loop_ub;
  int n;
  int nb;
  int sizes_idx_1;
  unsigned int unnamed_idx_0;
  unsigned int unnamed_idx_1;
  boolean_T aBufferInUse;
  boolean_T cBufferInUse;
  boolean_T empty_non_axis_sizes;
  p = (double)phi->size[0] / (double)phi->size[1];
  t = (double)phi->size[1] * (double)phi->size[1];
  i = IRF->size[0] * IRF->size[1];
  IRF->size[0] = (int)t;
  IRF->size[1] = 6;
  emxEnsureCapacity_real_T(IRF, i);
  loop_ub = (int)t * 6;
  for (i = 0; i < loop_ub; i++) {
    IRF->data[i] = rtNaN;
  }
  emxInit_real_T(&result, 2);
  emxInit_real_T(&cBuffer, 2);
  /* Construct companion matrix */
  t = (double)phi->size[1] * (p - 1.0);
  if (t < 0.0) {
    t = 0.0;
  }
  input_sizes_idx_1 = (int)t;
  i = cBuffer->size[0] * cBuffer->size[1];
  cBuffer->size[0] = (int)t;
  cBuffer->size[1] = (int)t;
  emxEnsureCapacity_real_T(cBuffer, i);
  loop_ub = (int)t * (int)t;
  for (i = 0; i < loop_ub; i++) {
    cBuffer->data[i] = 0.0;
  }
  if ((int)t > 0) {
    for (k = 0; k < input_sizes_idx_1; k++) {
      cBuffer->data[k + cBuffer->size[0] * k] = 1.0;
    }
  }
  if ((cBuffer->size[0] != 0) && (cBuffer->size[1] != 0)) {
    n = cBuffer->size[0];
  } else if (((int)((double)phi->size[1] * (p - 1.0)) != 0) &&
             (phi->size[1] != 0)) {
    n = (int)((double)phi->size[1] * (p - 1.0));
  } else {
    n = cBuffer->size[0];
    if ((int)((double)phi->size[1] * (p - 1.0)) > cBuffer->size[0]) {
      n = (int)((double)phi->size[1] * (p - 1.0));
    }
  }
  empty_non_axis_sizes = (n == 0);
  if (empty_non_axis_sizes ||
      ((cBuffer->size[0] != 0) && (cBuffer->size[1] != 0))) {
    input_sizes_idx_1 = cBuffer->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      (((int)((double)phi->size[1] * (p - 1.0)) != 0) && (phi->size[1] != 0))) {
    sizes_idx_1 = phi->size[1];
  } else {
    sizes_idx_1 = 0;
  }
  i = result->size[0] * result->size[1];
  result->size[0] = n;
  result->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(result, i);
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (nb = 0; nb < n; nb++) {
      result->data[nb + result->size[0] * i] = cBuffer->data[nb + n * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (nb = 0; nb < n; nb++) {
      result->data[nb + result->size[0] * (i + input_sizes_idx_1)] = 0.0;
    }
  }
  i = cBuffer->size[0] * cBuffer->size[1];
  cBuffer->size[0] = phi->size[1];
  cBuffer->size[1] = phi->size[0];
  emxEnsureCapacity_real_T(cBuffer, i);
  loop_ub = phi->size[0];
  for (i = 0; i < loop_ub; i++) {
    input_sizes_idx_1 = phi->size[1];
    for (nb = 0; nb < input_sizes_idx_1; nb++) {
      cBuffer->data[nb + cBuffer->size[0] * i] =
          phi->data[i + phi->size[0] * nb];
    }
  }
  if ((cBuffer->size[0] != 0) && (cBuffer->size[1] != 0)) {
    n = cBuffer->size[1];
  } else if ((result->size[0] != 0) && (result->size[1] != 0)) {
    n = result->size[1];
  } else {
    n = cBuffer->size[1];
    if (result->size[1] > cBuffer->size[1]) {
      n = result->size[1];
    }
  }
  empty_non_axis_sizes = (n == 0);
  if (empty_non_axis_sizes ||
      ((cBuffer->size[0] != 0) && (cBuffer->size[1] != 0))) {
    input_sizes_idx_1 = cBuffer->size[0];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((result->size[0] != 0) && (result->size[1] != 0))) {
    sizes_idx_1 = result->size[0];
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&F, 2);
  i = F->size[0] * F->size[1];
  F->size[0] = input_sizes_idx_1 + sizes_idx_1;
  F->size[1] = n;
  emxEnsureCapacity_real_T(F, i);
  for (i = 0; i < n; i++) {
    for (nb = 0; nb < input_sizes_idx_1; nb++) {
      F->data[nb + F->size[0] * i] = cBuffer->data[nb + input_sizes_idx_1 * i];
    }
  }
  for (i = 0; i < n; i++) {
    for (nb = 0; nb < sizes_idx_1; nb++) {
      F->data[(nb + input_sizes_idx_1) + F->size[0] * i] =
          result->data[nb + sizes_idx_1 * i];
    }
  }
  input_sizes_idx_1 = phi->size[1];
  i = cBuffer->size[0] * cBuffer->size[1];
  cBuffer->size[0] = phi->size[1];
  cBuffer->size[1] = phi->size[1];
  emxEnsureCapacity_real_T(cBuffer, i);
  loop_ub = phi->size[1] * phi->size[1];
  for (i = 0; i < loop_ub; i++) {
    cBuffer->data[i] = 0.0;
  }
  if (phi->size[1] > 0) {
    for (k = 0; k < input_sizes_idx_1; k++) {
      cBuffer->data[k + cBuffer->size[0] * k] = 1.0;
    }
  }
  if ((cBuffer->size[0] != 0) && (cBuffer->size[1] != 0)) {
    n = cBuffer->size[0];
  } else if ((phi->size[1] != 0) &&
             ((int)((double)phi->size[1] * (p - 1.0)) != 0)) {
    n = phi->size[1];
  } else {
    n = cBuffer->size[0];
    if (phi->size[1] > cBuffer->size[0]) {
      n = phi->size[1];
    }
  }
  empty_non_axis_sizes = (n == 0);
  if (empty_non_axis_sizes ||
      ((cBuffer->size[0] != 0) && (cBuffer->size[1] != 0))) {
    input_sizes_idx_1 = cBuffer->size[1];
  } else {
    input_sizes_idx_1 = 0;
  }
  if (empty_non_axis_sizes ||
      ((phi->size[1] != 0) && ((int)((double)phi->size[1] * (p - 1.0)) != 0))) {
    sizes_idx_1 = (int)((double)phi->size[1] * (p - 1.0));
  } else {
    sizes_idx_1 = 0;
  }
  emxInit_real_T(&bigeye, 2);
  i = bigeye->size[0] * bigeye->size[1];
  bigeye->size[0] = n;
  bigeye->size[1] = input_sizes_idx_1 + sizes_idx_1;
  emxEnsureCapacity_real_T(bigeye, i);
  for (i = 0; i < input_sizes_idx_1; i++) {
    for (nb = 0; nb < n; nb++) {
      bigeye->data[nb + bigeye->size[0] * i] = cBuffer->data[nb + n * i];
    }
  }
  for (i = 0; i < sizes_idx_1; i++) {
    for (nb = 0; nb < n; nb++) {
      bigeye->data[nb + bigeye->size[0] * (i + input_sizes_idx_1)] = 0.0;
    }
  }
  emxInit_real_T(&c, 2);
  loop_ub = F->size[0] * F->size[1];
  unnamed_idx_0 = (unsigned int)F->size[0];
  unnamed_idx_1 = (unsigned int)F->size[1];
  emxInit_real_T(&aBuffer, 2);
  for (jj = 0; jj < 6; jj++) {
    i = result->size[0] * result->size[1];
    result->size[0] = F->size[0];
    result->size[1] = F->size[1];
    emxEnsureCapacity_real_T(result, i);
    for (i = 0; i < loop_ub; i++) {
      result->data[i] = F->data[i];
    }
    n = jj;
    input_sizes_idx_1 = jj;
    sizes_idx_1 = 0;
    nb = -2;
    while (input_sizes_idx_1 > 0) {
      nb++;
      if ((input_sizes_idx_1 & 1) != 0) {
        sizes_idx_1++;
      }
      input_sizes_idx_1 >>= 1;
    }
    i = c->size[0] * c->size[1];
    c->size[0] = (int)unnamed_idx_0;
    c->size[1] = (int)unnamed_idx_1;
    emxEnsureCapacity_real_T(c, i);
    if (jj <= 2) {
      if (jj == 2) {
        d_mtimes(F, F, c);
      } else if (jj == 1) {
        i = c->size[0] * c->size[1];
        c->size[0] = F->size[0];
        c->size[1] = F->size[1];
        emxEnsureCapacity_real_T(c, i);
        input_sizes_idx_1 = F->size[0] * F->size[1];
        for (i = 0; i < input_sizes_idx_1; i++) {
          c->data[i] = F->data[i];
        }
      } else {
        i = c->size[0] * c->size[1];
        c->size[0] = (int)unnamed_idx_0;
        c->size[1] = (int)unnamed_idx_1;
        emxEnsureCapacity_real_T(c, i);
        input_sizes_idx_1 = (int)unnamed_idx_0 * (int)unnamed_idx_1;
        for (i = 0; i < input_sizes_idx_1; i++) {
          c->data[i] = 0.0;
        }
        i = F->size[0];
        for (input_sizes_idx_1 = 0; input_sizes_idx_1 < i;
             input_sizes_idx_1++) {
          c->data[input_sizes_idx_1 + c->size[0] * input_sizes_idx_1] = 1.0;
        }
      }
    } else {
      i = cBuffer->size[0] * cBuffer->size[1];
      cBuffer->size[0] = (int)unnamed_idx_0;
      cBuffer->size[1] = (int)unnamed_idx_1;
      emxEnsureCapacity_real_T(cBuffer, i);
      i = aBuffer->size[0] * aBuffer->size[1];
      aBuffer->size[0] = F->size[0];
      aBuffer->size[1] = F->size[1];
      emxEnsureCapacity_real_T(aBuffer, i);
      empty_non_axis_sizes = true;
      aBufferInUse = false;
      cBufferInUse = ((sizes_idx_1 & 1) == 0);
      for (k = 0; k <= nb; k++) {
        if ((n & 1) != 0) {
          if (empty_non_axis_sizes) {
            empty_non_axis_sizes = false;
            if (cBufferInUse) {
              if (aBufferInUse) {
                input_sizes_idx_1 = cBuffer->size[0];
                sizes_idx_1 = cBuffer->size[1];
                i = cBuffer->size[0] * cBuffer->size[1];
                cBuffer->size[0] = input_sizes_idx_1;
                cBuffer->size[1] = sizes_idx_1;
                emxEnsureCapacity_real_T(cBuffer, i);
                input_sizes_idx_1 *= sizes_idx_1;
                for (i = 0; i < input_sizes_idx_1; i++) {
                  cBuffer->data[i] = aBuffer->data[i];
                }
              } else {
                input_sizes_idx_1 = cBuffer->size[0];
                sizes_idx_1 = cBuffer->size[1];
                i = cBuffer->size[0] * cBuffer->size[1];
                cBuffer->size[0] = input_sizes_idx_1;
                cBuffer->size[1] = sizes_idx_1;
                emxEnsureCapacity_real_T(cBuffer, i);
                input_sizes_idx_1 *= sizes_idx_1;
                for (i = 0; i < input_sizes_idx_1; i++) {
                  cBuffer->data[i] = result->data[i];
                }
              }
            } else if (aBufferInUse) {
              input_sizes_idx_1 = c->size[0];
              sizes_idx_1 = c->size[1];
              i = c->size[0] * c->size[1];
              c->size[0] = input_sizes_idx_1;
              c->size[1] = sizes_idx_1;
              emxEnsureCapacity_real_T(c, i);
              input_sizes_idx_1 *= sizes_idx_1;
              for (i = 0; i < input_sizes_idx_1; i++) {
                c->data[i] = aBuffer->data[i];
              }
            } else {
              input_sizes_idx_1 = c->size[0];
              sizes_idx_1 = c->size[1];
              i = c->size[0] * c->size[1];
              c->size[0] = input_sizes_idx_1;
              c->size[1] = sizes_idx_1;
              emxEnsureCapacity_real_T(c, i);
              input_sizes_idx_1 *= sizes_idx_1;
              for (i = 0; i < input_sizes_idx_1; i++) {
                c->data[i] = result->data[i];
              }
            }
          } else {
            if (aBufferInUse) {
              if (cBufferInUse) {
                d_mtimes(cBuffer, aBuffer, c);
              } else {
                d_mtimes(c, aBuffer, cBuffer);
              }
            } else if (cBufferInUse) {
              d_mtimes(cBuffer, result, c);
            } else {
              d_mtimes(c, result, cBuffer);
            }
            cBufferInUse = !cBufferInUse;
          }
        }
        n >>= 1;
        if (aBufferInUse) {
          d_mtimes(aBuffer, aBuffer, result);
        } else {
          d_mtimes(result, result, aBuffer);
        }
        aBufferInUse = !aBufferInUse;
      }
      if (empty_non_axis_sizes) {
        if (aBufferInUse) {
          input_sizes_idx_1 = c->size[0];
          sizes_idx_1 = c->size[1];
          i = c->size[0] * c->size[1];
          c->size[0] = input_sizes_idx_1;
          c->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(c, i);
          input_sizes_idx_1 *= sizes_idx_1;
          for (i = 0; i < input_sizes_idx_1; i++) {
            c->data[i] = aBuffer->data[i];
          }
        } else {
          input_sizes_idx_1 = c->size[0];
          sizes_idx_1 = c->size[1];
          i = c->size[0] * c->size[1];
          c->size[0] = input_sizes_idx_1;
          c->size[1] = sizes_idx_1;
          emxEnsureCapacity_real_T(c, i);
          input_sizes_idx_1 *= sizes_idx_1;
          for (i = 0; i < input_sizes_idx_1; i++) {
            c->data[i] = result->data[i];
          }
        }
      } else if (aBufferInUse) {
        d_mtimes(cBuffer, aBuffer, c);
      } else {
        d_mtimes(cBuffer, result, c);
      }
    }
    d_mtimes(bigeye, c, result);
    c_mtimes(result, bigeye, aBuffer);
    d_mtimes(aBuffer, A0, cBuffer);
    input_sizes_idx_1 = cBuffer->size[0] * cBuffer->size[1];
    for (i = 0; i < input_sizes_idx_1; i++) {
      IRF->data[i + IRF->size[0] * jj] = cBuffer->data[i];
    }
  }
  emxFree_real_T(&aBuffer);
  emxFree_real_T(&cBuffer);
  emxFree_real_T(&c);
  emxFree_real_T(&result);
  emxFree_real_T(&bigeye);
  emxFree_real_T(&F);
  /*  Calculate Variance Decomposition */
}

/*
 * File trailer for calculate_IRF_FEVD.c
 *
 * [EOF]
 */
