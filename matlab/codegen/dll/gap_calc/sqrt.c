/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: sqrt.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "sqrt.h"
#include "rt_nonfinite.h"
#include <math.h>

/* Function Definitions */
/*
 * Arguments    : double x_data[]
 *                const int *x_size
 * Return Type  : void
 */
void b_sqrt(double x_data[], const int *x_size)
{
  int k;
  for (k = 0; k < *x_size; k++) {
    x_data[k] = sqrt(x_data[k]);
  }
}

/*
 * File trailer for sqrt.c
 *
 * [EOF]
 */
