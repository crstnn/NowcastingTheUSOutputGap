/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * diag.c
 *
 * Code generation for function 'diag'
 *
 */

/* Include files */
#include "diag.h"
#include "rt_nonfinite.h"
#include <string.h>

/* Function Definitions */
void diag(const double v_data[], int v_size, double d_data[], int d_size[2])
{
  int j;
  int loop_ub;
  d_size[0] = v_size;
  d_size[1] = v_size;
  loop_ub = v_size * v_size;
  if (loop_ub - 1 >= 0) {
    memset(&d_data[0], 0, (unsigned int)loop_ub * sizeof(double));
  }
  for (j = 0; j < v_size; j++) {
    d_data[j + v_size * j] = v_data[j];
  }
}

/* End of code generation (diag.c) */
