/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * olsvar.h
 *
 * Code generation for function 'olsvar'
 *
 */

#ifndef OLSVAR_H
#define OLSVAR_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
double b_olsvar(const emxArray_real_T *y, emxArray_real_T *A,
                emxArray_real_T *U, emxArray_real_T *invXX, emxArray_real_T *X);

double olsvar(const emxArray_real_T *y, emxArray_real_T *A, emxArray_real_T *U,
              emxArray_real_T *invXX, emxArray_real_T *X);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (olsvar.h) */
