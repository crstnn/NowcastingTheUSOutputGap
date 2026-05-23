/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: repmat.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/* Include Files */
#include "repmat.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
/*
 * Arguments    : const double a_data[]
 *                const int a_size[2]
 *                double varargin_1
 *                emxArray_real_T *b
 * Return Type  : void
 */
void b_repmat(const double a_data[], const int a_size[2], double varargin_1,
              emxArray_real_T *b)
{
  int i;
  int ibmat;
  int itilerow;
  int jcol;
  int ncols;
  i = (int)varargin_1;
  ncols = b->size[0] * b->size[1];
  b->size[0] = (int)varargin_1;
  b->size[1] = a_size[1];
  emxEnsureCapacity_real_T(b, ncols);
  ncols = a_size[1];
  for (jcol = 0; jcol < ncols; jcol++) {
    ibmat = jcol * (int)varargin_1;
    for (itilerow = 0; itilerow < i; itilerow++) {
      b->data[ibmat + itilerow] = a_data[jcol];
    }
  }
}

/*
 * Arguments    : const double a_data[]
 *                int a_size
 *                double b_data[]
 *                int *b_size
 * Return Type  : void
 */
void c_repmat(const double a_data[], int a_size, double b_data[], int *b_size)
{
  int ibcol;
  int itilerow;
  int k;
  *b_size = (signed char)(a_size * 3);
  for (itilerow = 0; itilerow < 3; itilerow++) {
    ibcol = itilerow * a_size;
    for (k = 0; k < a_size; k++) {
      b_data[ibcol + k] = a_data[k];
    }
  }
}

/*
 * Arguments    : const double a_data[]
 *                const int a_size[2]
 *                double b_data[]
 *                int b_size[2]
 * Return Type  : void
 */
void repmat(const double a_data[], const int a_size[2], double b_data[],
            int b_size[2])
{
  int ibtile;
  int jcol;
  int jtilecol;
  int ncols;
  b_size[0] = 1;
  b_size[1] = (signed char)(a_size[1] * 3);
  ncols = a_size[1];
  for (jtilecol = 0; jtilecol < 3; jtilecol++) {
    ibtile = jtilecol * ncols;
    for (jcol = 0; jcol < ncols; jcol++) {
      b_data[ibtile + jcol] = a_data[jcol];
    }
  }
}

/*
 * File trailer for repmat.c
 *
 * [EOF]
 */
