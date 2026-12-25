/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * repmat.c
 *
 * Code generation for function 'repmat'
 *
 */

/* Include files */
#include "repmat.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void b_repmat(const double a_data[], const int a_size[2], double varargin_1,
              emxArray_real_T *b)
{
  double *b_data;
  int i;
  int i1;
  int ibmat;
  int itilerow;
  int jcol;
  i = (int)varargin_1;
  ibmat = b->size[0] * b->size[1];
  b->size[0] = (int)varargin_1;
  i1 = a_size[1];
  b->size[1] = a_size[1];
  emxEnsureCapacity_real_T(b, ibmat);
  b_data = b->data;
  for (jcol = 0; jcol < i1; jcol++) {
    ibmat = jcol * (int)varargin_1;
    for (itilerow = 0; itilerow < i; itilerow++) {
      b_data[ibmat + itilerow] = a_data[jcol];
    }
  }
}

int c_repmat(const double a_data[], int a_size, double b_data[])
{
  int b_size;
  int itilerow;
  int k;
  b_size = a_size * 3;
  for (itilerow = 0; itilerow < 3; itilerow++) {
    int ibcol;
    ibcol = itilerow * a_size;
    for (k = 0; k < a_size; k++) {
      b_data[ibcol + k] = a_data[k];
    }
  }
  return b_size;
}

void d_repmat(const double a_data[], const int a_size[2], double b_data[],
              int b_size[2])
{
  int i;
  int jcol;
  b_size[0] = 4;
  i = a_size[1];
  b_size[1] = a_size[1];
  for (jcol = 0; jcol < i; jcol++) {
    double d;
    int ibmat;
    ibmat = jcol << 2;
    d = a_data[jcol];
    b_data[ibmat] = d;
    b_data[ibmat + 1] = d;
    b_data[ibmat + 2] = d;
    b_data[ibmat + 3] = d;
  }
}

void e_repmat(const double a_data[], const int a_size[2], double b_data[],
              int b_size[2])
{
  int i;
  int itilerow;
  int jcol;
  b_size[0] = 6;
  i = a_size[1];
  b_size[1] = a_size[1];
  for (jcol = 0; jcol < i; jcol++) {
    int ibmat;
    ibmat = jcol * 6;
    for (itilerow = 0; itilerow < 6; itilerow++) {
      b_data[ibmat + itilerow] = a_data[jcol];
    }
  }
}

void repmat(const double a_data[], const int a_size[2], double b_data[],
            int b_size[2])
{
  int jcol;
  int jtilecol;
  int ncols;
  b_size[0] = 1;
  b_size[1] = a_size[1] * 3;
  ncols = a_size[1];
  for (jtilecol = 0; jtilecol < 3; jtilecol++) {
    int ibtile;
    ibtile = jtilecol * ncols;
    for (jcol = 0; jcol < ncols; jcol++) {
      b_data[ibtile + jcol] = a_data[jcol];
    }
  }
}

/* End of code generation (repmat.c) */
