/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * xzsvdc.c
 *
 * Code generation for function 'xzsvdc'
 *
 */

/* Include files */
#include "xzsvdc.h"
#include "gap_calc_emxutil.h"
#include "gap_calc_types.h"
#include "rt_nonfinite.h"
#include "xaxpy.h"
#include "xdotc.h"
#include "xnrm2.h"
#include "xrotg.h"
#include "xzlangeM.h"
#include "xzlascl.h"
#include <math.h>
#include <string.h>

/* Function Definitions */
int xzsvdc(emxArray_real_T *A, emxArray_real_T *U, double S_data[],
           emxArray_real_T *V)
{
  emxArray_real_T *Vf;
  emxArray_real_T *x;
  double e_data[186];
  double s_data[186];
  double work_data[186];
  double anrm;
  double b;
  double cscale;
  double f;
  double nrm;
  double rt;
  double scale;
  double sm;
  double sn;
  double snorm;
  double sqds;
  double *A_data;
  double *U_data;
  double *Vf_data;
  double *x_data;
  int S_size;
  int b_loop_ub;
  int b_q;
  int jj;
  int k;
  int loop_ub;
  int m;
  int n;
  int nct;
  int nmq;
  int nrt;
  int ns;
  int p;
  int pmq;
  int q;
  int qp1;
  int qp1jj;
  int qp1q;
  int qq;
  bool doscale;
  bool guard1;
  A_data = A->data;
  n = A->size[0];
  p = A->size[1];
  qp1jj = A->size[0] + 1;
  ns = A->size[1];
  if (qp1jj <= ns) {
    ns = qp1jj;
  }
  qp1jj = A->size[0];
  S_size = A->size[1];
  if (qp1jj <= S_size) {
    S_size = qp1jj;
  }
  memset(&s_data[0], 0, (unsigned int)ns * sizeof(double));
  memset(&e_data[0], 0, (unsigned int)p * sizeof(double));
  memset(&work_data[0], 0, (unsigned int)n * sizeof(double));
  qp1jj = U->size[0] * U->size[1];
  U->size[0] = A->size[0];
  U->size[1] = S_size;
  emxEnsureCapacity_real_T(U, qp1jj);
  U_data = U->data;
  qp1jj = A->size[0] * S_size;
  for (k = 0; k < qp1jj; k++) {
    U_data[k] = 0.0;
  }
  emxInit_real_T(&Vf, 2);
  qp1jj = Vf->size[0] * Vf->size[1];
  Vf->size[0] = A->size[1];
  Vf->size[1] = A->size[1];
  emxEnsureCapacity_real_T(Vf, qp1jj);
  Vf_data = Vf->data;
  qp1jj = A->size[1] * A->size[1];
  for (k = 0; k < qp1jj; k++) {
    Vf_data[k] = 0.0;
  }
  doscale = false;
  anrm = xzlangeM(A);
  cscale = anrm;
  guard1 = false;
  if ((anrm > 0.0) && (anrm < 6.717876107567089E-139)) {
    doscale = true;
    cscale = 6.717876107567089E-139;
    guard1 = true;
  } else if (anrm > 1.488565707357403E+138) {
    doscale = true;
    cscale = 1.488565707357403E+138;
    guard1 = true;
  }
  if (guard1) {
    b_xzlascl(anrm, cscale, A->size[0], A->size[1], A, A->size[0]);
    A_data = A->data;
  }
  if (A->size[1] >= 2) {
    qp1jj = A->size[1] - 2;
  } else {
    qp1jj = 0;
  }
  nrt = A->size[0];
  if (qp1jj <= nrt) {
    nrt = qp1jj;
  }
  if (A->size[0] >= 1) {
    qp1jj = A->size[0] - 1;
  } else {
    qp1jj = 0;
  }
  nct = A->size[1];
  if (qp1jj <= nct) {
    nct = qp1jj;
  }
  if (nct >= nrt) {
    loop_ub = nct;
  } else {
    loop_ub = nrt;
  }
  emxInit_real_T(&x, 2);
  for (q = 0; q < loop_ub; q++) {
    bool apply_transform;
    qp1 = q + 2;
    qq = (q + n * q) + 1;
    nmq = n - q;
    apply_transform = false;
    if (q + 1 <= nct) {
      nrm = xnrm2(nmq, A, qq);
      if (nrm > 0.0) {
        apply_transform = true;
        b_loop_ub = A->size[0] * A->size[1];
        if (A_data[qq - 1] < 0.0) {
          nrm = -nrm;
        }
        s_data[q] = nrm;
        if (fabs(nrm) >= 1.0020841800044864E-292) {
          nrm = 1.0 / nrm;
          qp1jj = A->size[0];
          ns = x->size[0] * x->size[1];
          x->size[0] = A->size[0];
          qp1q = A->size[1];
          x->size[1] = A->size[1];
          emxEnsureCapacity_real_T(x, ns);
          x_data = x->data;
          for (k = 0; k < b_loop_ub; k++) {
            x_data[k] = A_data[k];
          }
          ns = qq + nmq;
          for (k = qq; k < ns; k++) {
            x_data[k - 1] *= nrm;
          }
          ns = A->size[0] * A->size[1];
          A->size[0] = qp1jj;
          A->size[1] = qp1q;
          emxEnsureCapacity_real_T(A, ns);
          A_data = A->data;
          for (jj = 0; jj < b_loop_ub; jj++) {
            A_data[jj] = x_data[jj];
          }
        } else {
          ns = qq + nmq;
          for (k = qq; k < ns; k++) {
            A_data[k - 1] /= s_data[q];
          }
        }
        A_data[qq - 1]++;
        s_data[q] = -s_data[q];
      } else {
        s_data[q] = 0.0;
      }
    }
    for (jj = qp1; jj <= p; jj++) {
      ns = q + n * (jj - 1);
      if (apply_transform) {
        xaxpy(nmq, -(xdotc(nmq, A, qq, A, ns + 1) / A_data[q + A->size[0] * q]),
              qq, A, ns + 1);
        A_data = A->data;
      }
      e_data[jj - 1] = A_data[ns];
    }
    if (q + 1 <= nct) {
      for (k = q + 1; k <= n; k++) {
        U_data[(k + U->size[0] * q) - 1] = A_data[(k + A->size[0] * q) - 1];
      }
    }
    if (q + 1 <= nrt) {
      pmq = p - q;
      nrm = b_xnrm2(pmq - 1, e_data, q + 2);
      if (nrm == 0.0) {
        e_data[q] = 0.0;
      } else {
        if (e_data[q + 1] < 0.0) {
          e_data[q] = -nrm;
        } else {
          e_data[q] = nrm;
        }
        nrm = e_data[q];
        if (fabs(e_data[q]) >= 1.0020841800044864E-292) {
          nrm = 1.0 / e_data[q];
          ns = q + pmq;
          for (jj = qp1; jj <= ns; jj++) {
            e_data[jj - 1] *= nrm;
          }
        } else {
          ns = q + pmq;
          for (jj = qp1; jj <= ns; jj++) {
            e_data[jj - 1] /= nrm;
          }
        }
        e_data[q + 1]++;
        e_data[q] = -e_data[q];
        if (q + 2 <= n) {
          if (qp1 <= n) {
            memset(&work_data[qp1 + -1], 0,
                   (unsigned int)((n - qp1) + 1) * sizeof(double));
          }
          for (jj = qp1; jj <= p; jj++) {
            b_xaxpy(nmq - 1, e_data[jj - 1], A, (q + n * (jj - 1)) + 2,
                    work_data, q + 2);
          }
          for (jj = qp1; jj <= p; jj++) {
            c_xaxpy(nmq - 1, -e_data[jj - 1] / e_data[q + 1], work_data, q + 2,
                    A, (q + n * (jj - 1)) + 2);
            A_data = A->data;
          }
        }
      }
      for (jj = qp1; jj <= p; jj++) {
        Vf_data[(jj + Vf->size[0] * q) - 1] = e_data[jj - 1];
      }
    }
  }
  if (p <= n + 1) {
    m = p - 1;
  } else {
    m = n;
  }
  if (nct < p) {
    s_data[nct] = A_data[nct + A->size[0] * nct];
  }
  if (n < m + 1) {
    s_data[m] = 0.0;
  }
  if (nrt < m) {
    e_data[nrt] = A_data[nrt + A->size[0] * m];
  }
  e_data[m] = 0.0;
  if (nct + 1 <= S_size) {
    for (jj = nct + 1; jj <= S_size; jj++) {
      for (k = 0; k < n; k++) {
        U_data[k + U->size[0] * (jj - 1)] = 0.0;
      }
      U_data[(jj + U->size[0] * (jj - 1)) - 1] = 1.0;
    }
  }
  for (q = nct; q >= 1; q--) {
    nmq = n - q;
    qq = (q + n * (q - 1)) - 1;
    if (s_data[q - 1] != 0.0) {
      for (jj = q + 1; jj <= S_size; jj++) {
        ns = q + n * (jj - 1);
        xaxpy(nmq + 1, -(xdotc(nmq + 1, U, qq + 1, U, ns) / U_data[qq]), qq + 1,
              U, ns);
        U_data = U->data;
      }
      for (k = q; k <= n; k++) {
        U_data[(k + U->size[0] * (q - 1)) - 1] =
            -U_data[(k + U->size[0] * (q - 1)) - 1];
      }
      U_data[qq]++;
      for (jj = 0; jj <= q - 2; jj++) {
        U_data[jj + U->size[0] * (q - 1)] = 0.0;
      }
    } else {
      for (k = 0; k < n; k++) {
        U_data[k + U->size[0] * (q - 1)] = 0.0;
      }
      U_data[qq] = 1.0;
    }
  }
  emxInit_real_T(&A, 2);
  for (b_q = p; b_q >= 1; b_q--) {
    if ((b_q <= nrt) && (e_data[b_q - 1] != 0.0)) {
      pmq = p - b_q;
      qp1q = (b_q + p * (b_q - 1)) + 1;
      for (q = b_q + 1; q <= p; q++) {
        qp1jj = (b_q + p * (q - 1)) + 1;
        ns = A->size[0] * A->size[1];
        A->size[0] = Vf->size[0];
        A->size[1] = Vf->size[1];
        emxEnsureCapacity_real_T(A, ns);
        A_data = A->data;
        ns = Vf->size[0] * Vf->size[1];
        for (k = 0; k < ns; k++) {
          A_data[k] = Vf_data[k];
        }
        xaxpy(pmq, -(xdotc(pmq, Vf, qp1q, Vf, qp1jj) / Vf_data[qp1q - 1]), qp1q,
              A, qp1jj);
        A_data = A->data;
        ns = Vf->size[0] * Vf->size[1];
        Vf->size[0] = A->size[0];
        Vf->size[1] = A->size[1];
        emxEnsureCapacity_real_T(Vf, ns);
        Vf_data = Vf->data;
        ns = A->size[0] * A->size[1];
        for (jj = 0; jj < ns; jj++) {
          Vf_data[jj] = A_data[jj];
        }
      }
    }
    for (k = 0; k < p; k++) {
      Vf_data[k + Vf->size[0] * (b_q - 1)] = 0.0;
    }
    Vf_data[(b_q + Vf->size[0] * (b_q - 1)) - 1] = 1.0;
  }
  emxFree_real_T(&A);
  nrt = m;
  nct = 0;
  snorm = 0.0;
  for (q = 0; q <= m; q++) {
    nrm = s_data[q];
    if (nrm != 0.0) {
      rt = fabs(nrm);
      nrm /= rt;
      s_data[q] = rt;
      if (q < m) {
        e_data[q] /= nrm;
      }
      if (q + 1 <= n) {
        qp1jj = n * q;
        pmq = U->size[0];
        ns = x->size[0] * x->size[1];
        x->size[0] = U->size[0];
        qp1q = U->size[1];
        x->size[1] = U->size[1];
        emxEnsureCapacity_real_T(x, ns);
        x_data = x->data;
        b_loop_ub = U->size[0] * U->size[1];
        for (k = 0; k < b_loop_ub; k++) {
          x_data[k] = U_data[k];
        }
        ns = qp1jj + n;
        for (k = qp1jj + 1; k <= ns; k++) {
          x_data[k - 1] *= nrm;
        }
        ns = U->size[0] * U->size[1];
        U->size[0] = pmq;
        U->size[1] = qp1q;
        emxEnsureCapacity_real_T(U, ns);
        U_data = U->data;
        for (k = 0; k < b_loop_ub; k++) {
          U_data[k] = x_data[k];
        }
      }
    }
    if (q < m) {
      nrm = e_data[q];
      if (nrm != 0.0) {
        rt = fabs(nrm);
        nrm = rt / nrm;
        e_data[q] = rt;
        s_data[q + 1] *= nrm;
        ns = p * (q + 1);
        qp1jj = ns + p;
        for (jj = ns + 1; jj <= qp1jj; jj++) {
          Vf_data[jj - 1] *= nrm;
        }
      }
    }
    snorm = fmax(snorm, fmax(fabs(s_data[q]), fabs(e_data[q])));
  }
  while ((m + 1 > 0) && (nct < 75)) {
    bool exitg1;
    nmq = m;
    exitg1 = false;
    while (!(exitg1 || (nmq == 0))) {
      nrm = fabs(e_data[nmq - 1]);
      if ((nrm <= 2.220446049250313E-16 *
                      (fabs(s_data[nmq - 1]) + fabs(s_data[nmq]))) ||
          (nrm <= 1.0020841800044864E-292) ||
          ((nct > 20) && (nrm <= 2.220446049250313E-16 * snorm))) {
        e_data[nmq - 1] = 0.0;
        exitg1 = true;
      } else {
        nmq--;
      }
    }
    if (nmq == m) {
      qp1jj = 4;
    } else {
      qp1q = m + 1;
      ns = m + 1;
      exitg1 = false;
      while (!exitg1 && (ns >= nmq)) {
        qp1q = ns;
        if (ns == nmq) {
          exitg1 = true;
        } else {
          nrm = 0.0;
          if (ns < m + 1) {
            nrm = fabs(e_data[ns - 1]);
          }
          if (ns > nmq + 1) {
            nrm += fabs(e_data[ns - 2]);
          }
          rt = fabs(s_data[ns - 1]);
          if ((rt <= 2.220446049250313E-16 * nrm) ||
              (rt <= 1.0020841800044864E-292)) {
            s_data[ns - 1] = 0.0;
            exitg1 = true;
          } else {
            ns--;
          }
        }
      }
      if (qp1q == nmq) {
        qp1jj = 3;
      } else if (qp1q == m + 1) {
        qp1jj = 1;
      } else {
        qp1jj = 2;
        nmq = qp1q;
      }
    }
    switch (qp1jj) {
    case 1:
      f = e_data[m - 1];
      e_data[m - 1] = 0.0;
      for (k = m; k >= nmq + 1; k--) {
        sqds = xrotg(&s_data[k - 1], &f, &b);
        if (k > nmq + 1) {
          nrm = e_data[k - 2];
          f = -b * nrm;
          e_data[k - 2] = nrm * sqds;
        }
        ns = p * (k - 1);
        qp1jj = p * m;
        for (jj = 0; jj < p; jj++) {
          qp1q = qp1jj + jj;
          nrm = Vf_data[qp1q];
          pmq = ns + jj;
          rt = Vf_data[pmq];
          Vf_data[qp1q] = sqds * nrm - b * rt;
          Vf_data[pmq] = sqds * rt + b * nrm;
        }
      }
      break;
    case 2:
      f = e_data[nmq - 1];
      e_data[nmq - 1] = 0.0;
      for (q = nmq + 1; q <= m + 1; q++) {
        sqds = xrotg(&s_data[q - 1], &f, &b);
        nrm = e_data[q - 1];
        f = -b * nrm;
        e_data[q - 1] = nrm * sqds;
        qq = U->size[0];
        ns = x->size[0] * x->size[1];
        x->size[0] = U->size[0];
        b_loop_ub = U->size[1];
        x->size[1] = U->size[1];
        emxEnsureCapacity_real_T(x, ns);
        x_data = x->data;
        loop_ub = U->size[0] * U->size[1];
        for (k = 0; k < loop_ub; k++) {
          x_data[k] = U_data[k];
        }
        ns = n * (q - 1);
        qp1jj = n * (nmq - 1);
        for (jj = 0; jj < n; jj++) {
          pmq = qp1jj + jj;
          nrm = x_data[pmq];
          qp1q = ns + jj;
          rt = x_data[qp1q];
          x_data[pmq] = sqds * nrm - b * rt;
          x_data[qp1q] = sqds * rt + b * nrm;
        }
        ns = U->size[0] * U->size[1];
        U->size[0] = qq;
        U->size[1] = b_loop_ub;
        emxEnsureCapacity_real_T(U, ns);
        U_data = U->data;
        for (jj = 0; jj < loop_ub; jj++) {
          U_data[jj] = x_data[jj];
        }
      }
      break;
    case 3:
      nrm = s_data[m - 1];
      rt = e_data[m - 1];
      scale = fmax(fmax(fmax(fmax(fabs(s_data[m]), fabs(nrm)), fabs(rt)),
                        fabs(s_data[nmq])),
                   fabs(e_data[nmq]));
      sm = s_data[m] / scale;
      nrm /= scale;
      rt /= scale;
      sqds = s_data[nmq] / scale;
      b = ((nrm + sm) * (nrm - sm) + rt * rt) / 2.0;
      nrm = sm * rt;
      nrm *= nrm;
      if ((b != 0.0) || (nrm != 0.0)) {
        rt = sqrt(b * b + nrm);
        if (b < 0.0) {
          rt = -rt;
        }
        rt = nrm / (b + rt);
      } else {
        rt = 0.0;
      }
      f = (sqds + sm) * (sqds - sm) + rt;
      sqds *= e_data[nmq] / scale;
      for (q = nmq + 1; q <= m; q++) {
        sm = xrotg(&f, &sqds, &sn);
        if (q > nmq + 1) {
          e_data[q - 2] = f;
        }
        nrm = e_data[q - 1];
        rt = s_data[q - 1];
        e_data[q - 1] = sm * nrm - sn * rt;
        scale = sn * s_data[q];
        s_data[q] *= sm;
        ns = p * (q - 1);
        qp1q = p * q;
        for (k = 0; k < p; k++) {
          pmq = qp1q + k;
          b = Vf_data[pmq];
          qp1jj = ns + k;
          sqds = Vf_data[qp1jj];
          Vf_data[pmq] = sm * b - sn * sqds;
          Vf_data[qp1jj] = sm * sqds + sn * b;
        }
        s_data[q - 1] = sm * rt + sn * nrm;
        b = xrotg(&s_data[q - 1], &scale, &sm);
        nrm = e_data[q - 1];
        f = b * nrm + sm * s_data[q];
        s_data[q] = -sm * nrm + b * s_data[q];
        sqds = sm * e_data[q];
        e_data[q] *= b;
        if (q < n) {
          loop_ub = U->size[0];
          ns = x->size[0] * x->size[1];
          x->size[0] = U->size[0];
          qq = U->size[1];
          x->size[1] = U->size[1];
          emxEnsureCapacity_real_T(x, ns);
          x_data = x->data;
          b_loop_ub = U->size[0] * U->size[1];
          for (k = 0; k < b_loop_ub; k++) {
            x_data[k] = U_data[k];
          }
          ns = n * (q - 1);
          qp1jj = n * q;
          for (jj = 0; jj < n; jj++) {
            pmq = qp1jj + jj;
            nrm = x_data[pmq];
            qp1q = ns + jj;
            rt = x_data[qp1q];
            x_data[pmq] = b * nrm - sm * rt;
            x_data[qp1q] = b * rt + sm * nrm;
          }
          ns = U->size[0] * U->size[1];
          U->size[0] = loop_ub;
          U->size[1] = qq;
          emxEnsureCapacity_real_T(U, ns);
          U_data = U->data;
          for (jj = 0; jj < b_loop_ub; jj++) {
            U_data[jj] = x_data[jj];
          }
        }
      }
      e_data[m - 1] = f;
      nct++;
      break;
    default:
      if (s_data[nmq] < 0.0) {
        s_data[nmq] = -s_data[nmq];
        ns = p * nmq;
        qp1jj = ns + p;
        for (k = ns + 1; k <= qp1jj; k++) {
          Vf_data[k - 1] = -Vf_data[k - 1];
        }
      }
      qp1 = nmq + 1;
      while ((nmq + 1 < nrt + 1) && (s_data[nmq] < s_data[qp1])) {
        rt = s_data[nmq];
        s_data[nmq] = s_data[qp1];
        s_data[qp1] = rt;
        if (nmq + 1 < p) {
          ns = p * nmq;
          qp1jj = p * (nmq + 1);
          for (k = 0; k < p; k++) {
            qp1q = ns + k;
            nrm = Vf_data[qp1q];
            pmq = qp1jj + k;
            Vf_data[qp1q] = Vf_data[pmq];
            Vf_data[pmq] = nrm;
          }
        }
        if (nmq + 1 < n) {
          qp1q = n * nmq;
          pmq = n * (nmq + 1);
          b_loop_ub = U->size[0];
          ns = x->size[0] * x->size[1];
          x->size[0] = U->size[0];
          loop_ub = U->size[1];
          x->size[1] = U->size[1];
          emxEnsureCapacity_real_T(x, ns);
          x_data = x->data;
          qq = U->size[0] * U->size[1];
          for (k = 0; k < qq; k++) {
            x_data[k] = U_data[k];
          }
          for (k = 0; k < n; k++) {
            ns = qp1q + k;
            nrm = x_data[ns];
            qp1jj = pmq + k;
            x_data[ns] = x_data[qp1jj];
            x_data[qp1jj] = nrm;
          }
          ns = U->size[0] * U->size[1];
          U->size[0] = b_loop_ub;
          U->size[1] = loop_ub;
          emxEnsureCapacity_real_T(U, ns);
          U_data = U->data;
          for (jj = 0; jj < qq; jj++) {
            U_data[jj] = x_data[jj];
          }
        }
        nmq = qp1;
        qp1++;
      }
      nct = 0;
      m--;
      break;
    }
  }
  emxFree_real_T(&x);
  memcpy(&S_data[0], &s_data[0], (unsigned int)S_size * sizeof(double));
  if (doscale) {
    xzlascl(cscale, anrm, S_size, S_data);
  }
  qp1jj = V->size[0] * V->size[1];
  V->size[0] = p;
  V->size[1] = S_size;
  emxEnsureCapacity_real_T(V, qp1jj);
  A_data = V->data;
  for (k = 0; k < S_size; k++) {
    for (jj = 0; jj < p; jj++) {
      A_data[jj + V->size[0] * k] = Vf_data[jj + Vf->size[0] * k];
    }
  }
  emxFree_real_T(&Vf);
  return S_size;
}

/* End of code generation (xzsvdc.c) */
