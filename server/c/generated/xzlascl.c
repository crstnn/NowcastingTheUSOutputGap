/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xzlascl.c
 *
 * Code generation for function 'xzlascl'
 *
 */

/* Include files */
#include "xzlascl.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Definitions */
void b_xzlascl(double cfrom, double cto, int m, int n, emxArray_real_T *A,
               int lda)
{
  double cfromc;
  double ctoc;
  double *A_data;
  int i;
  int j;
  bool notdone;
  A_data = A->data;
  cfromc = cfrom;
  ctoc = cto;
  notdone = true;
  while (notdone) {
    double cfrom1;
    double cto1;
    double mul;
    cfrom1 = cfromc * 2.004168360008973E-292;
    cto1 = ctoc / 4.9896007738368E+291;
    if ((cfrom1 > ctoc) && (ctoc != 0.0)) {
      mul = 2.004168360008973E-292;
      cfromc = cfrom1;
    } else if (cto1 > cfromc) {
      mul = 4.9896007738368E+291;
      ctoc = cto1;
    } else {
      mul = ctoc / cfromc;
      notdone = false;
    }
    for (j = 0; j < n; j++) {
      int offset;
      offset = j * lda - 1;
      for (i = 0; i < m; i++) {
        int b_i;
        b_i = (offset + i) + 1;
        A_data[b_i] *= mul;
      }
    }
  }
}

void xzlascl(double cfrom, double cto, int m, double A_data[])
{
  double cfromc;
  double ctoc;
  int i;
  bool notdone;
  cfromc = cfrom;
  ctoc = cto;
  notdone = true;
  while (notdone) {
    double cfrom1;
    double cto1;
    double mul;
    cfrom1 = cfromc * 2.004168360008973E-292;
    cto1 = ctoc / 4.9896007738368E+291;
    if ((cfrom1 > ctoc) && (ctoc != 0.0)) {
      mul = 2.004168360008973E-292;
      cfromc = cfrom1;
    } else if (cto1 > cfromc) {
      mul = 4.9896007738368E+291;
      ctoc = cto1;
    } else {
      mul = ctoc / cfromc;
      notdone = false;
    }
    for (i = 0; i < m; i++) {
      A_data[i] *= mul;
    }
  }
}

/* End of code generation (xzlascl.c) */
