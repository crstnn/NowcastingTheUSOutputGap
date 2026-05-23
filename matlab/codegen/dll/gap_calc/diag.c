/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: diag.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "diag.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
/*
 * Arguments    : const double v_data[]
 *                int v_size
 *                double d_data[]
 *                int d_size[2]
 * Return Type  : void
 */
void diag(const double v_data[], int v_size, double d_data[], int d_size[2])
{
  int loop_ub;
  d_size[0] = (signed char)v_size;
  d_size[1] = (signed char)v_size;
  loop_ub = (signed char)v_size * (signed char)v_size;
  if (0 <= loop_ub - 1) {
    memset(&d_data[0], 0, loop_ub * sizeof(double));
  }
  for (loop_ub = 0; loop_ub < v_size; loop_ub++) {
    d_data[loop_ub + (signed char)v_size * loop_ub] = v_data[loop_ub];
  }
}

/*
 * File trailer for diag.c
 *
 * [EOF]
 */
