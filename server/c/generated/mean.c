/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * mean.c
 *
 * Code generation for function 'mean'
 *
 */

/* Include files */
#include "mean.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void b_mean(const emxArray_real_T *x, double y_data[], int y_size[2])
{
  const double *x_data;
  int b_k;
  int k;
  int xblockoffset;
  int xi;
  x_data = x->data;
  if ((x->size[0] == 0) || (x->size[1] == 0)) {
    y_size[1] = x->size[1];
    xblockoffset = x->size[1];
    if (xblockoffset - 1 >= 0) {
      memset(&y_data[0], 0, (unsigned int)xblockoffset * sizeof(double));
    }
  } else {
    int firstBlockLength;
    int i;
    int lastBlockLength;
    int nblocks;
    i = x->size[1];
    y_size[1] = x->size[1];
    if (x->size[0] <= 1024) {
      firstBlockLength = x->size[0];
      lastBlockLength = 0;
      nblocks = 1;
    } else {
      firstBlockLength = 1024;
      nblocks = (int)((unsigned int)x->size[0] >> 10);
      lastBlockLength = x->size[0] - (nblocks << 10);
      if (lastBlockLength > 0) {
        nblocks++;
      } else {
        lastBlockLength = 1024;
      }
    }
    for (xi = 0; xi < i; xi++) {
      int xpageoffset;
      xpageoffset = xi * x->size[0];
      y_data[xi] = x_data[xpageoffset];
      for (k = 2; k <= firstBlockLength; k++) {
        y_data[xi] += x_data[(xpageoffset + k) - 1];
      }
      for (k = 2; k <= nblocks; k++) {
        double bsum;
        int hi;
        xblockoffset = xpageoffset + ((k - 1) << 10);
        bsum = x_data[xblockoffset];
        if (k == nblocks) {
          hi = lastBlockLength;
        } else {
          hi = 1024;
        }
        for (b_k = 2; b_k <= hi; b_k++) {
          bsum += x_data[(xblockoffset + b_k) - 1];
        }
        y_data[xi] += bsum;
      }
    }
  }
  xblockoffset = y_size[1];
  y_size[0] = 1;
  for (k = 0; k < xblockoffset; k++) {
    y_data[k] /= (double)x->size[0];
  }
}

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

/* End of code generation (mean.c) */
