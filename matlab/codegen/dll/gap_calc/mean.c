/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: mean.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "mean.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const emxArray_real_T *x
 *                double y_data[]
 *                int y_size[2]
 * Return Type  : void
 */
void b_mean(const emxArray_real_T *x, double y_data[], int y_size[2])
{
  double bsum;
  int firstBlockLength;
  int hi;
  int ib;
  int k;
  int lastBlockLength;
  int nblocks;
  int npages;
  int xblockoffset;
  int xi;
  int xpageoffset;
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    y_size[1] = x->size[1];
    npages = x->size[1];
    if (0 <= npages - 1) {
      memset(&y_data[0], 0, npages * sizeof(double));
    }
  } else {
    npages = x->size[1];
    y_size[1] = x->size[1];
    if (x->size[0] <= 1024) {
      firstBlockLength = x->size[0];
      lastBlockLength = 0;
      nblocks = 1;
    } else {
      firstBlockLength = 1024;
      nblocks = x->size[0] / 1024;
      lastBlockLength = x->size[0] - (nblocks << 10);
      if (lastBlockLength > 0) {
        nblocks++;
      } else {
        lastBlockLength = 1024;
      }
    }
    for (xi = 0; xi < npages; xi++) {
      xpageoffset = xi * x->size[0];
      y_data[xi] = x->data[xpageoffset];
      for (k = 2; k <= firstBlockLength; k++) {
        y_data[xi] += x->data[(xpageoffset + k) - 1];
      }
      for (ib = 2; ib <= nblocks; ib++) {
        xblockoffset = xpageoffset + ((ib - 1) << 10);
        bsum = x->data[xblockoffset];
        if (ib == nblocks) {
          hi = lastBlockLength;
        } else {
          hi = 1024;
        }
        for (k = 2; k <= hi; k++) {
          bsum += x->data[(xblockoffset + k) - 1];
        }
        y_data[xi] += bsum;
      }
    }
  }
  y_size[0] = 1;
  npages = y_size[1] - 1;
  for (firstBlockLength = 0; firstBlockLength <= npages; firstBlockLength++) {
    y_data[firstBlockLength] /= (double)x->size[0];
  }
}

/*
 * Arguments    : const double x[40]
 * Return Type  : double
 */
double mean(const double x[40])
{
  double y;
  int k;
  y = x[0];
  for (k = 0; k < 39; k++) {
    y += x[k + 1];
  }
  y /= 40.0;
  return y;
}

/*
 * File trailer for mean.c
 *
 * [EOF]
 */
