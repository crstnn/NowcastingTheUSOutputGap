/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Bayes_MF_BN.h
 *
 * Code generation for function 'Bayes_MF_BN'
 *
 */

#ifndef BAYES_MF_BN_H
#define BAYES_MF_BN_H

/* Include files */
#include "gap_calc_types.h"
#include "rtwtypes.h"
#include <stddef.h>
#include <stdlib.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Function Declarations */
void Bayes_MF_BN(const emxArray_real_T *y_mf, double nHF, double target_var,
                 emxArray_real_T *MF_BN_cycle,
                 double BVAR_obj_mean_vector_data[],
                 int BVAR_obj_mean_vector_size[2],
                 emxArray_real_T *BVAR_obj_A_post,
                 emxArray_real_T *BVAR_obj_SIGMA,
                 emxArray_real_T *BVAR_obj_resid, emxArray_real_T *BVAR_obj_y,
                 emxArray_real_T *BVAR_obj_X);

void binary_expand_op_3(const emxArray_real_T *in1, const emxArray_real_T *in2,
                        emxArray_real_T *in3);

#ifdef __cplusplus
}
#endif

#endif
/* End of code generation (Bayes_MF_BN.h) */
