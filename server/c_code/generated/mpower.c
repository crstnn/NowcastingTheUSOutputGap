/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mpower.c
 *
 * Code generation for function 'mpower'
 *
 */

/* Include files */
#include "mpower.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void mpower(const emxArray_real_T *a, double b, emxArray_real_T *c)
{
  emxArray_real_T *aBuffer;
  emxArray_real_T *b_a;
  emxArray_real_T *cBuffer;
  const double *a_data;
  double *aBuffer_data;
  double *b_a_data;
  double *cBuffer_data;
  double *c_data;
  int b_k;
  int b_n;
  int i;
  int i1;
  int i2;
  int i3;
  int k;
  int loop_ub;
  int n;
  int nb;
  int nbitson;
  a_data = a->data;
  emxInit_real_T(&b_a, 2);
  i = a->size[0];
  n = b_a->size[0] * b_a->size[1];
  b_a->size[0] = a->size[0];
  i1 = a->size[1];
  b_a->size[1] = a->size[1];
  emxEnsureCapacity_real_T(b_a, n);
  b_a_data = b_a->data;
  loop_ub = a->size[0] * a->size[1];
  for (k = 0; k < loop_ub; k++) {
    b_a_data[k] = a_data[k];
  }
  b_n = (int)b;
  n = (int)b;
  nbitson = 0;
  nb = -1;
  while (n > 0) {
    nb++;
    if (((unsigned int)n & 1U) != 0U) {
      nbitson++;
    }
    n >>= 1;
  }
  n = c->size[0] * c->size[1];
  c->size[0] = a->size[0];
  c->size[1] = a->size[1];
  emxEnsureCapacity_real_T(c, n);
  c_data = c->data;
  if (b <= 2.0) {
    if (b == 2.0) {
      n = c->size[0] * c->size[1];
      c->size[0] = a->size[0];
      c->size[1] = a->size[1];
      emxEnsureCapacity_real_T(c, n);
      c_data = c->data;
      for (i2 = 0; i2 < i1; i2++) {
        for (k = 0; k < i; k++) {
          c_data[k + c->size[0] * i2] = 0.0;
        }
        for (k = 0; k < i1; k++) {
          double d;
          d = a_data[k + a->size[0] * i2];
          for (i3 = 0; i3 < i; i3++) {
            c_data[i3 + c->size[0] * i2] += a_data[i3 + a->size[0] * k] * d;
          }
        }
      }
    } else if (b == 1.0) {
      n = c->size[0] * c->size[1];
      c->size[0] = a->size[0];
      c->size[1] = a->size[1];
      emxEnsureCapacity_real_T(c, n);
      c_data = c->data;
      for (k = 0; k < loop_ub; k++) {
        c_data[k] = a_data[k];
      }
    } else {
      bool first;
      first = false;
      for (k = 0; k < loop_ub; k++) {
        if (first || rtIsNaN(a_data[k])) {
          first = true;
        }
      }
      if (first) {
        n = c->size[0] * c->size[1];
        c->size[0] = a->size[0];
        c->size[1] = a->size[1];
        emxEnsureCapacity_real_T(c, n);
        c_data = c->data;
        n = a->size[0] * a->size[1];
        for (k = 0; k < n; k++) {
          c_data[k] = rtNaN;
        }
      } else {
        n = c->size[0] * c->size[1];
        c->size[0] = a->size[0];
        c->size[1] = a->size[1];
        emxEnsureCapacity_real_T(c, n);
        c_data = c->data;
        n = a->size[0] * a->size[1];
        for (k = 0; k < n; k++) {
          c_data[k] = 0.0;
        }
        for (k = 0; k < i; k++) {
          c_data[k + c->size[0] * k] = 1.0;
        }
      }
    }
  } else {
    double d;
    bool aBufferInUse;
    bool cBufferInUse;
    bool first;
    emxInit_real_T(&cBuffer, 2);
    n = cBuffer->size[0] * cBuffer->size[1];
    cBuffer->size[0] = a->size[0];
    cBuffer->size[1] = a->size[1];
    emxEnsureCapacity_real_T(cBuffer, n);
    cBuffer_data = cBuffer->data;
    emxInit_real_T(&aBuffer, 2);
    n = aBuffer->size[0] * aBuffer->size[1];
    aBuffer->size[0] = a->size[0];
    aBuffer->size[1] = a->size[1];
    emxEnsureCapacity_real_T(aBuffer, n);
    aBuffer_data = aBuffer->data;
    first = true;
    aBufferInUse = false;
    cBufferInUse = (((unsigned int)nbitson & 1U) == 0U);
    for (b_k = 0; b_k < nb; b_k++) {
      if (((unsigned int)b_n & 1U) != 0U) {
        if (first) {
          first = false;
          if (cBufferInUse) {
            if (aBufferInUse) {
              nbitson = cBuffer->size[0];
              loop_ub = cBuffer->size[1];
              n = cBuffer->size[0] * cBuffer->size[1];
              cBuffer->size[0] = nbitson;
              cBuffer->size[1] = loop_ub;
              emxEnsureCapacity_real_T(cBuffer, n);
              cBuffer_data = cBuffer->data;
              n = nbitson * loop_ub;
              for (k = 0; k < n; k++) {
                cBuffer_data[k] = aBuffer_data[k];
              }
            } else {
              nbitson = cBuffer->size[0];
              loop_ub = cBuffer->size[1];
              n = cBuffer->size[0] * cBuffer->size[1];
              cBuffer->size[0] = nbitson;
              cBuffer->size[1] = loop_ub;
              emxEnsureCapacity_real_T(cBuffer, n);
              cBuffer_data = cBuffer->data;
              n = nbitson * loop_ub;
              for (k = 0; k < n; k++) {
                cBuffer_data[k] = b_a_data[k];
              }
            }
          } else if (aBufferInUse) {
            nbitson = c->size[0];
            loop_ub = c->size[1];
            n = c->size[0] * c->size[1];
            c->size[0] = nbitson;
            c->size[1] = loop_ub;
            emxEnsureCapacity_real_T(c, n);
            c_data = c->data;
            n = nbitson * loop_ub;
            for (k = 0; k < n; k++) {
              c_data[k] = aBuffer_data[k];
            }
          } else {
            nbitson = c->size[0];
            loop_ub = c->size[1];
            n = c->size[0] * c->size[1];
            c->size[0] = nbitson;
            c->size[1] = loop_ub;
            emxEnsureCapacity_real_T(c, n);
            c_data = c->data;
            n = nbitson * loop_ub;
            for (k = 0; k < n; k++) {
              c_data[k] = b_a_data[k];
            }
          }
        } else {
          if (aBufferInUse) {
            if (cBufferInUse) {
              nbitson = cBuffer->size[0];
              loop_ub = cBuffer->size[1];
              n = c->size[0] * c->size[1];
              c->size[0] = cBuffer->size[0];
              c->size[1] = i1;
              emxEnsureCapacity_real_T(c, n);
              c_data = c->data;
              for (i2 = 0; i2 < i1; i2++) {
                for (k = 0; k < nbitson; k++) {
                  c_data[k + c->size[0] * i2] = 0.0;
                }
                for (k = 0; k < loop_ub; k++) {
                  d = aBuffer_data[k + aBuffer->size[0] * i2];
                  for (i3 = 0; i3 < nbitson; i3++) {
                    c_data[i3 + c->size[0] * i2] +=
                        cBuffer_data[i3 + cBuffer->size[0] * k] * d;
                  }
                }
              }
            } else {
              nbitson = c->size[0];
              loop_ub = c->size[1];
              n = cBuffer->size[0] * cBuffer->size[1];
              cBuffer->size[0] = c->size[0];
              cBuffer->size[1] = i1;
              emxEnsureCapacity_real_T(cBuffer, n);
              cBuffer_data = cBuffer->data;
              for (i2 = 0; i2 < i1; i2++) {
                for (k = 0; k < nbitson; k++) {
                  cBuffer_data[k + cBuffer->size[0] * i2] = 0.0;
                }
                for (k = 0; k < loop_ub; k++) {
                  d = aBuffer_data[k + aBuffer->size[0] * i2];
                  for (i3 = 0; i3 < nbitson; i3++) {
                    cBuffer_data[i3 + cBuffer->size[0] * i2] +=
                        c_data[i3 + c->size[0] * k] * d;
                  }
                }
              }
            }
          } else if (cBufferInUse) {
            nbitson = cBuffer->size[0];
            loop_ub = cBuffer->size[1];
            n = c->size[0] * c->size[1];
            c->size[0] = cBuffer->size[0];
            c->size[1] = i1;
            emxEnsureCapacity_real_T(c, n);
            c_data = c->data;
            for (i2 = 0; i2 < i1; i2++) {
              for (k = 0; k < nbitson; k++) {
                c_data[k + c->size[0] * i2] = 0.0;
              }
              for (k = 0; k < loop_ub; k++) {
                d = b_a_data[k + b_a->size[0] * i2];
                for (i3 = 0; i3 < nbitson; i3++) {
                  c_data[i3 + c->size[0] * i2] +=
                      cBuffer_data[i3 + cBuffer->size[0] * k] * d;
                }
              }
            }
          } else {
            nbitson = c->size[0];
            loop_ub = c->size[1];
            n = cBuffer->size[0] * cBuffer->size[1];
            cBuffer->size[0] = c->size[0];
            cBuffer->size[1] = i1;
            emxEnsureCapacity_real_T(cBuffer, n);
            cBuffer_data = cBuffer->data;
            for (i2 = 0; i2 < i1; i2++) {
              for (k = 0; k < nbitson; k++) {
                cBuffer_data[k + cBuffer->size[0] * i2] = 0.0;
              }
              for (k = 0; k < loop_ub; k++) {
                d = b_a_data[k + b_a->size[0] * i2];
                for (i3 = 0; i3 < nbitson; i3++) {
                  cBuffer_data[i3 + cBuffer->size[0] * i2] +=
                      c_data[i3 + c->size[0] * k] * d;
                }
              }
            }
          }
          cBufferInUse = !cBufferInUse;
        }
      }
      b_n >>= 1;
      if (aBufferInUse) {
        n = b_a->size[0] * b_a->size[1];
        b_a->size[0] = i;
        b_a->size[1] = i1;
        emxEnsureCapacity_real_T(b_a, n);
        b_a_data = b_a->data;
        for (i2 = 0; i2 < i1; i2++) {
          for (k = 0; k < i; k++) {
            b_a_data[k + b_a->size[0] * i2] = 0.0;
          }
          for (k = 0; k < i1; k++) {
            d = aBuffer_data[k + aBuffer->size[0] * i2];
            for (i3 = 0; i3 < i; i3++) {
              b_a_data[i3 + b_a->size[0] * i2] +=
                  aBuffer_data[i3 + aBuffer->size[0] * k] * d;
            }
          }
        }
      } else {
        n = aBuffer->size[0] * aBuffer->size[1];
        aBuffer->size[0] = i;
        aBuffer->size[1] = i1;
        emxEnsureCapacity_real_T(aBuffer, n);
        aBuffer_data = aBuffer->data;
        for (i2 = 0; i2 < i1; i2++) {
          for (k = 0; k < i; k++) {
            aBuffer_data[k + aBuffer->size[0] * i2] = 0.0;
          }
          for (k = 0; k < i1; k++) {
            d = b_a_data[k + b_a->size[0] * i2];
            for (i3 = 0; i3 < i; i3++) {
              aBuffer_data[i3 + aBuffer->size[0] * i2] +=
                  b_a_data[i3 + b_a->size[0] * k] * d;
            }
          }
        }
      }
      aBufferInUse = !aBufferInUse;
    }
    if (first) {
      if (aBufferInUse) {
        nbitson = c->size[0];
        loop_ub = c->size[1];
        n = c->size[0] * c->size[1];
        c->size[0] = nbitson;
        c->size[1] = loop_ub;
        emxEnsureCapacity_real_T(c, n);
        c_data = c->data;
        n = nbitson * loop_ub;
        for (k = 0; k < n; k++) {
          c_data[k] = aBuffer_data[k];
        }
      } else {
        nbitson = c->size[0];
        loop_ub = c->size[1];
        n = c->size[0] * c->size[1];
        c->size[0] = nbitson;
        c->size[1] = loop_ub;
        emxEnsureCapacity_real_T(c, n);
        c_data = c->data;
        n = nbitson * loop_ub;
        for (k = 0; k < n; k++) {
          c_data[k] = b_a_data[k];
        }
      }
    } else if (aBufferInUse) {
      nbitson = cBuffer->size[0];
      loop_ub = cBuffer->size[1];
      n = c->size[0] * c->size[1];
      c->size[0] = cBuffer->size[0];
      c->size[1] = a->size[1];
      emxEnsureCapacity_real_T(c, n);
      c_data = c->data;
      for (i2 = 0; i2 < i1; i2++) {
        for (k = 0; k < nbitson; k++) {
          c_data[k + c->size[0] * i2] = 0.0;
        }
        for (k = 0; k < loop_ub; k++) {
          d = aBuffer_data[k + aBuffer->size[0] * i2];
          for (i3 = 0; i3 < nbitson; i3++) {
            c_data[i3 + c->size[0] * i2] +=
                cBuffer_data[i3 + cBuffer->size[0] * k] * d;
          }
        }
      }
    } else {
      nbitson = cBuffer->size[0];
      loop_ub = cBuffer->size[1];
      n = c->size[0] * c->size[1];
      c->size[0] = cBuffer->size[0];
      c->size[1] = a->size[1];
      emxEnsureCapacity_real_T(c, n);
      c_data = c->data;
      for (i2 = 0; i2 < i1; i2++) {
        for (k = 0; k < nbitson; k++) {
          c_data[k + c->size[0] * i2] = 0.0;
        }
        for (k = 0; k < loop_ub; k++) {
          d = b_a_data[k + b_a->size[0] * i2];
          for (i3 = 0; i3 < nbitson; i3++) {
            c_data[i3 + c->size[0] * i2] +=
                cBuffer_data[i3 + cBuffer->size[0] * k] * d;
          }
        }
      }
    }
    emxFree_real_T(&aBuffer);
    emxFree_real_T(&cBuffer);
  }
  emxFree_real_T(&b_a);
}

/* End of code generation (mpower.c) */
