/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * calculate_IRF_FEVD.h
 *
 * Code generation for function 'calculate_IRF_FEVD'
 *
 */

#ifndef CALCULATE_IRF_FEVD_H
#define CALCULATE_IRF_FEVD_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void calculate_IRF_FEVD(const emxArray_real_T *phi, const emxArray_real_T *A0,
                        emxArray_real_T *IRF);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (calculate_IRF_FEVD.h) */
