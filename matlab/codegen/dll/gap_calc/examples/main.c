/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 * File: main.c
 *
 * MATLAB Coder version            : 5.2
 * C/C++ source code generated on  : 23-May-2026 13:46:08
 */

/*************************************************************************/
/* This automatically generated example C main file shows how to call    */
/* entry-point functions that MATLAB Coder generated. You must customize */
/* this file for your application. Do not modify this file directly.     */
/* Instead, make a copy of this file, modify it, and integrate it into   */
/* your development environment.                                         */
/*                                                                       */
/* This file initializes entry-point function arguments to a default     */
/* size and value before calling the entry-point functions. It does      */
/* not store or use any values returned from the entry-point functions.  */
/* If necessary, it does pre-allocate memory for returned values.        */
/* You can use this file as a starting point for a main function that    */
/* you can deploy in your application.                                   */
/*                                                                       */
/* After you copy the file, and before you deploy it, you must make the  */
/* following changes:                                                    */
/* * For variable-size function arguments, change the example sizes to   */
/* the sizes that your application requires.                             */
/* * Change the example values of function arguments to the values that  */
/* your application requires.                                            */
/* * If the entry-point functions return values, store these values or   */
/* otherwise use them as required by your application.                   */
/*                                                                       */
/*************************************************************************/

/* Include Files */
#include "main.h"
#include "gap_calc.h"
#include "gap_calc_emxAPI.h"
#include "gap_calc_terminate.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"

/* Function Declarations */
static emxArray_real_T *argInit_Unboundedx1_real_T(void);

static double argInit_real_T(void);

static void main_gap_calc(void);

/* Function Definitions */
/*
 * Arguments    : void
 * Return Type  : emxArray_real_T *
 */
static emxArray_real_T *argInit_Unboundedx1_real_T(void)
{
  emxArray_real_T *result;
  const int i = 2;
  int idx0;
  /* Set the size of the array.
Change this size to the value that the application requires. */
  result = emxCreateND_real_T(1, &i);
  /* Loop over the array to initialize each element. */
  for (idx0 = 0; idx0 < result->size[0U]; idx0++) {
    /* Set the value of the array element.
Change this value to the value that the application requires. */
    result->data[idx0] = argInit_real_T();
  }
  return result;
}

/*
 * Arguments    : void
 * Return Type  : double
 */
static double argInit_real_T(void)
{
  return 0.0;
}

/*
 * Arguments    : void
 * Return Type  : void
 */
static void main_gap_calc(void)
{
  emxArray_real_T *AAA;
  emxArray_real_T *BAA;
  emxArray_real_T *CPIAUCSL;
  emxArray_real_T *DGS1;
  emxArray_real_T *DGS10;
  emxArray_real_T *FEDFUNDS;
  emxArray_real_T *GDPC1;
  emxArray_real_T *HOUST;
  emxArray_real_T *INDPRO;
  emxArray_real_T *SP500;
  emxArray_real_T *U2RATE;
  emxArray_real_T *UMCSENT;
  emxArray_real_T *ret_val;
  emxInitArray_real_T(&ret_val, 1);
  /* Initialize function 'gap_calc' input arguments. */
  /* Initialize function input argument 'GDPC1'. */
  GDPC1 = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'FEDFUNDS'. */
  FEDFUNDS = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'UMCSENT'. */
  UMCSENT = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'U2RATE'. */
  U2RATE = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'CPIAUCSL'. */
  CPIAUCSL = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'INDPRO'. */
  INDPRO = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'HOUST'. */
  HOUST = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'SP500'. */
  SP500 = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'BAA'. */
  BAA = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'AAA'. */
  AAA = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'DGS10'. */
  DGS10 = argInit_Unboundedx1_real_T();
  /* Initialize function input argument 'DGS1'. */
  DGS1 = argInit_Unboundedx1_real_T();
  /* Call the entry-point 'gap_calc'. */
  gap_calc(GDPC1, FEDFUNDS, UMCSENT, U2RATE, CPIAUCSL, INDPRO, HOUST, SP500,
           BAA, AAA, DGS10, DGS1, ret_val);
  emxDestroyArray_real_T(ret_val);
  emxDestroyArray_real_T(DGS1);
  emxDestroyArray_real_T(DGS10);
  emxDestroyArray_real_T(AAA);
  emxDestroyArray_real_T(BAA);
  emxDestroyArray_real_T(SP500);
  emxDestroyArray_real_T(HOUST);
  emxDestroyArray_real_T(INDPRO);
  emxDestroyArray_real_T(CPIAUCSL);
  emxDestroyArray_real_T(U2RATE);
  emxDestroyArray_real_T(UMCSENT);
  emxDestroyArray_real_T(FEDFUNDS);
  emxDestroyArray_real_T(GDPC1);
}

/*
 * Arguments    : int argc
 *                char **argv
 * Return Type  : int
 */
int main(int argc, char **argv)
{
  (void)argc;
  (void)argv;
  /* The initialize function is being called automatically from your entry-point
   * function. So, a call to initialize is not included here. */
  /* Invoke the entry-point functions.
You can call entry-point functions multiple times. */
  main_gap_calc();
  /* Terminate the application.
You do not need to do this more than one time. */
  gap_calc_terminate();
  return 0;
}

/*
 * File trailer for main.c
 *
 * [EOF]
 */
