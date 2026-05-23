/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: kron.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "kron.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const double B_data[]
 *                const int B_size[2]
 *                emxArray_real_T *K
 * Return Type  : void
 */
void kron(const double B_data[], const int B_size[2], emxArray_real_T *K)
{
  static const signed char A[16] = {1, 0, 0, 0, 0, 2, 0, 0,
                                    0, 0, 3, 0, 0, 0, 0, 4};
  int b_j1;
  int i1;
  int i2;
  int j2;
  int kidx;
  int mb;
  int nb;
  mb = B_size[0];
  nb = B_size[1];
  kidx = K->size[0] * K->size[1];
  K->size[0] = (signed char)(B_size[0] << 2);
  K->size[1] = (signed char)(B_size[1] << 2);
  emxEnsureCapacity_real_T(K, kidx);
  kidx = -1;
  for (b_j1 = 0; b_j1 < 4; b_j1++) {
    for (j2 = 0; j2 < nb; j2++) {
      for (i1 = 0; i1 < 4; i1++) {
        for (i2 = 0; i2 < mb; i2++) {
          K->data[(kidx + i2) + 1] =
              (double)A[i1 + (b_j1 << 2)] * B_data[i2 + B_size[0] * j2];
        }
        kidx += mb;
      }
    }
  }
}

/*
 * File trailer for kron.c
 *
 * [EOF]
 */
