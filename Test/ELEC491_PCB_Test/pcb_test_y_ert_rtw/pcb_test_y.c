/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: pcb_test_y.c
 *
 * Code generated for Simulink model 'pcb_test_y'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 26.2 (R2026b) 22-May-2026
 * C/C++ source code generated on : Tue Dec 22 21:33:50 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "pcb_test_y.h"
#include "stm32g4xx_ll_iwdg.h"
#include "main.h"
#include "mw_stm32_utils.h"
#include "mw_stm32_i2c_ll.h"
#include "pcb_test_y_types.h"
#include "rtwtypes.h"
#include <math.h>
#include "pcb_test_y_private.h"
#include <string.h>
#include <stddef.h>
#include "stm_adc_ll.h"
#include "stm_timer_ll.h"
#include "rt_nonfinite.h"

/* Block signals and states (default storage) */
DW_pcb_test_y_T pcb_test_y_DW;

/* Real-time model */
static RT_MODEL_pcb_test_y_T pcb_test_y_M_;
RT_MODEL_pcb_test_y_T *const pcb_test_y_M = &pcb_test_y_M_;

/* Forward declaration for local functions */
static real_T pcb_test_y_mod(real_T x);
static real_T pcb_test_y_rt_powd_snf(real_T u0, real_T u1);
static void pcb_test_y_whole_d(uint8_T b[96], real_T *n, real32_T x);
static void pcb_test_y_whole(uint8_T b[96], real_T *n, real_T x);
static void pcb_test_y_num(uint8_T b[96], real_T *n, real32_T x);
static void pcb_test_y_whole_dd(uint8_T b[96], real_T *n, uint16_T x);
static void pcb_test_y_num_e(uint8_T b[96], real_T *n, real32_T x, real_T dec);
static void pcb_test_y_temp(uint8_T b[96], real_T *n, real32_T T);
static void pcb_test_y_message(uint8_T b[96], real_T *n, uint8_T m);
static void pcb_test_y_SystemCore_setup(stm32cube_blocks_AnalogInput__T *obj);
static void pcb_test_y_SystemCore_setup_l(stm32cube_blocks_AnalogInput__T *obj);
static void pcb_test_y_SystemCore_setup_l4(stm32cube_blocks_UARTRead_pcb_T *obj);
static void pcb_test_y_UARTWrite_setupImpl(stm32cube_blocks_UARTWrite_pc_T *obj);
static void pcb_test_y_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_pc_T *obj);
static void pcb_test_y_SystemCore_setup_l4q(stm32cube_blocks_I2CControlle_T *obj);
static void pcb_test__I2CDrvBlock_setupImpl(stm32cube_blocks_I2CControl_l_T *obj);
static void rate_monotonic_scheduler(void);

/*
 * Set which subrates need to run this base step (base rate always runs).
 * This function must be called prior to calling the model step function
 * in order to remember which rates need to run this base step.  The
 * buffering of events allows for overlapping preemption.
 */
void pcb_test_y_SetEventsForThisBaseStep(boolean_T *eventFlags)
{
  /* Task runs when its counter is zero, computed via rtmStepTask macro */
  eventFlags[1] = ((boolean_T)rtmStepTask(pcb_test_y_M, 1));
}

/*
 *         This function updates active task flag for each subrate
 *         and rate transition flags for tasks that exchange data.
 *         The function assumes rate-monotonic multitasking scheduler.
 *         The function must be called at model base rate so that
 *         the generated code self-manages all its subrates and rate
 *         transition flags.
 */
static void rate_monotonic_scheduler(void)
{
  /* To ensure a deterministic data transfer between two rates,
   * data is transferred at the priority of a fast task and the frequency
   * of the slow task.  The following flags indicate when the data transfer
   * happens.  That is, a rate interaction flag is set true when both rates
   * will run, and false otherwise.
   */

  /* tid 0 shares data with slower tid rate: 1 */
  pcb_test_y_M->Timing.RateInteraction.TID0_1 =
    (pcb_test_y_M->Timing.TaskCounters.TID[1] == 0);

  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (pcb_test_y_M->Timing.TaskCounters.TID[1])++;
  if ((pcb_test_y_M->Timing.TaskCounters.TID[1]) > 99) {/* Sample time: [0.1s, 0.0s] */
    pcb_test_y_M->Timing.TaskCounters.TID[1] = 0;
  }
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/Report' */
static real_T pcb_test_y_mod(real_T x)
{
  real_T r;
  if (rtIsNaN(x)) {
    r = (rtNaN);
  } else if (rtIsInf(x)) {
    r = (rtNaN);
  } else {
    r = fmod(x, 500.0);
    if (r == 0.0) {
      r = 0.0;
    } else if (r < 0.0) {
      r += 500.0;
    }
  }

  return r;
}

static real_T pcb_test_y_rt_powd_snf(real_T u0, real_T u1)
{
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    pcb_test_y_DW.d1 = fabs(u0);
    pcb_test_y_DW.d2 = fabs(u1);
    if (rtIsInf(u1)) {
      if (pcb_test_y_DW.d1 == 1.0) {
        y = 1.0;
      } else if (pcb_test_y_DW.d1 > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (pcb_test_y_DW.d2 == 0.0) {
      y = 1.0;
    } else if (pcb_test_y_DW.d2 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_whole_d(uint8_T b[96], real_T *n, real32_T x)
{
  real_T d_tmp;
  int32_T k;
  boolean_T show;
  pcb_test_y_DW.q_k = x;
  show = false;
  for (k = 0; k < 7; k++) {
    d_tmp = pcb_test_y_rt_powd_snf(10.0, 6.0 - (real_T)k);
    pcb_test_y_DW.d_cx = floor(pcb_test_y_DW.q_k / d_tmp);
    pcb_test_y_DW.q_k -= d_tmp * pcb_test_y_DW.d_cx;
    show = (show || (pcb_test_y_DW.d_cx > 0.0) || (6 - k == 0));
    if (show && (*n < 96.0)) {
      (*n)++;
      if (pcb_test_y_DW.d_cx + 48.0 < 256.0) {
        if (pcb_test_y_DW.d_cx + 48.0 >= 0.0) {
          b[(int32_T)*n - 1] = (uint8_T)(pcb_test_y_DW.d_cx + 48.0);
        } else {
          b[(int32_T)*n - 1] = 0U;
        }
      } else {
        b[(int32_T)*n - 1] = MAX_uint8_T;
      }
    }
  }
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_whole(uint8_T b[96], real_T *n, real_T x)
{
  int32_T k;
  boolean_T show;
  pcb_test_y_DW.q = x;
  show = false;
  for (k = 0; k < 7; k++) {
    pcb_test_y_DW.d_tmp = pcb_test_y_rt_powd_snf(10.0, 6.0 - (real_T)k);
    pcb_test_y_DW.d_c = floor(pcb_test_y_DW.q / pcb_test_y_DW.d_tmp);
    pcb_test_y_DW.q -= pcb_test_y_DW.d_tmp * pcb_test_y_DW.d_c;
    show = (show || (pcb_test_y_DW.d_c > 0.0) || (6 - k == 0));
    if (show && (*n < 96.0)) {
      (*n)++;
      if (pcb_test_y_DW.d_c + 48.0 < 256.0) {
        if (pcb_test_y_DW.d_c + 48.0 >= 0.0) {
          b[(int32_T)*n - 1] = (uint8_T)(pcb_test_y_DW.d_c + 48.0);
        } else {
          b[(int32_T)*n - 1] = 0U;
        }
      } else {
        b[(int32_T)*n - 1] = MAX_uint8_T;
      }
    }
  }
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_num(uint8_T b[96], real_T *n, real32_T x)
{
  int32_T q;
  if (x < 0.0F) {
    pcb_test_y_DW.b_n = *n;
    if (*n < 96.0) {
      pcb_test_y_DW.b_n = *n + 1.0;
      b[(int32_T)(*n + 1.0) - 1] = 45U;
    }

    *n = pcb_test_y_DW.b_n;
  } else {
    pcb_test_y_DW.b_n = *n;
    if (*n < 96.0) {
      pcb_test_y_DW.b_n = *n + 1.0;
      b[(int32_T)(*n + 1.0) - 1] = 43U;
    }

    *n = pcb_test_y_DW.b_n;
  }

  q = (int32_T)fmin(rt_roundd_snf(fabs(x) * 10.0), 9.999999E+6);
  pcb_test_y_whole(b, &pcb_test_y_DW.b_n, floor((real_T)q / 10.0));
  if (pcb_test_y_DW.b_n < 96.0) {
    pcb_test_y_DW.b_n++;
    b[(int32_T)pcb_test_y_DW.b_n - 1] = 46U;
  }

  *n = pcb_test_y_DW.b_n;
  if (pcb_test_y_DW.b_n < 96.0) {
    *n = pcb_test_y_DW.b_n + 1.0;
    b[(int32_T)(pcb_test_y_DW.b_n + 1.0) - 1] = (uint8_T)(fmod(q, 10.0) + 48.0);
  }
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_whole_dd(uint8_T b[96], real_T *n, uint16_T x)
{
  real_T d_tmp;
  int32_T k;
  boolean_T show;
  pcb_test_y_DW.q_b = x;
  show = false;
  for (k = 0; k < 7; k++) {
    d_tmp = pcb_test_y_rt_powd_snf(10.0, 6.0 - (real_T)k);
    pcb_test_y_DW.d_p = floor(pcb_test_y_DW.q_b / d_tmp);
    pcb_test_y_DW.q_b -= d_tmp * pcb_test_y_DW.d_p;
    show = (show || (pcb_test_y_DW.d_p > 0.0) || (6 - k == 0));
    if (show && (*n < 96.0)) {
      (*n)++;
      if (pcb_test_y_DW.d_p + 48.0 < 256.0) {
        if (pcb_test_y_DW.d_p + 48.0 >= 0.0) {
          b[(int32_T)*n - 1] = (uint8_T)(pcb_test_y_DW.d_p + 48.0);
        } else {
          b[(int32_T)*n - 1] = 0U;
        }
      } else {
        b[(int32_T)*n - 1] = MAX_uint8_T;
      }
    }
  }
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_num_e(uint8_T b[96], real_T *n, real32_T x, real_T dec)
{
  int32_T c;
  int32_T q;
  if (x < 0.0F) {
    pcb_test_y_DW.s = *n;
    if (*n < 96.0) {
      pcb_test_y_DW.s = *n + 1.0;
      b[(int32_T)(*n + 1.0) - 1] = 45U;
    }

    *n = pcb_test_y_DW.s;
  } else {
    pcb_test_y_DW.s = *n;
    if (*n < 96.0) {
      pcb_test_y_DW.s = *n + 1.0;
      b[(int32_T)(*n + 1.0) - 1] = 43U;
    }

    *n = pcb_test_y_DW.s;
  }

  pcb_test_y_DW.s = pcb_test_y_rt_powd_snf(10.0, dec);
  q = (int32_T)fmin(rt_roundd_snf(fabs(x) * pcb_test_y_DW.s), 9.999999E+6);
  pcb_test_y_DW.d_m = *n;
  pcb_test_y_DW.r = (real_T)q / pcb_test_y_DW.s;
  pcb_test_y_whole(b, &pcb_test_y_DW.d_m, floor(pcb_test_y_DW.r));
  if (pcb_test_y_DW.d_m < 96.0) {
    pcb_test_y_DW.d_m++;
    b[(int32_T)pcb_test_y_DW.d_m - 1] = 46U;
  }

  *n = pcb_test_y_DW.d_m;
  if (pcb_test_y_DW.s == 0.0) {
    pcb_test_y_DW.r = q;
    if (q == 0) {
      pcb_test_y_DW.r = 0.0;
    }
  } else if (rtIsNaN(pcb_test_y_DW.s)) {
    pcb_test_y_DW.r = (rtNaN);
  } else if (rtIsInf(pcb_test_y_DW.s)) {
    if (q > 0) {
      pcb_test_y_DW.r = q;
    } else {
      pcb_test_y_DW.r = 0.0;
    }
  } else {
    if (pcb_test_y_DW.s > floor(pcb_test_y_DW.s)) {
      if (fabs(pcb_test_y_DW.r - floor(pcb_test_y_DW.r + 0.5)) >
          2.220446049250313E-16 * pcb_test_y_DW.r) {
        pcb_test_y_DW.r = fmod(q, pcb_test_y_DW.s);
      } else {
        pcb_test_y_DW.r = 0.0;
      }
    } else {
      pcb_test_y_DW.r = fmod(q, pcb_test_y_DW.s);
    }

    if (pcb_test_y_DW.r == 0.0) {
      pcb_test_y_DW.r = pcb_test_y_DW.s * 0.0;
    }
  }

  c = (int32_T)-(-1.0 - (dec - 1.0));
  for (q = 0; q < c; q++) {
    pcb_test_y_DW.s = pcb_test_y_rt_powd_snf(10.0, (dec - 1.0) - (real_T)q);
    pcb_test_y_DW.d_m = floor(pcb_test_y_DW.r / pcb_test_y_DW.s);
    pcb_test_y_DW.r -= pcb_test_y_DW.d_m * pcb_test_y_DW.s;
    if (*n < 96.0) {
      (*n)++;
      if (pcb_test_y_DW.d_m + 48.0 < 256.0) {
        if (pcb_test_y_DW.d_m + 48.0 >= 0.0) {
          b[(int32_T)*n - 1] = (uint8_T)(pcb_test_y_DW.d_m + 48.0);
        } else {
          b[(int32_T)*n - 1] = 0U;
        }
      } else {
        b[(int32_T)*n - 1] = MAX_uint8_T;
      }
    }
  }
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_temp(uint8_T b[96], real_T *n, real32_T T)
{
  int32_T b_k;
  static const char_T d[5] = { 'S', 'H', 'O', 'R', 'T' };

  if (T < -90.0F) {
    pcb_test_y_DW.d_n = *n;
    if (*n < 96.0) {
      pcb_test_y_DW.d_n = *n + 1.0;
      b[(int32_T)(*n + 1.0) - 1] = 110U;
    }

    if (pcb_test_y_DW.d_n < 96.0) {
      pcb_test_y_DW.d_n++;
      b[(int32_T)pcb_test_y_DW.d_n - 1] = 111U;
    }

    if (pcb_test_y_DW.d_n < 96.0) {
      pcb_test_y_DW.d_n++;
      b[(int32_T)pcb_test_y_DW.d_n - 1] = 110U;
    }

    if (pcb_test_y_DW.d_n < 96.0) {
      pcb_test_y_DW.d_n++;
      b[(int32_T)pcb_test_y_DW.d_n - 1] = 101U;
    }

    *n = pcb_test_y_DW.d_n;
  } else if (T > 190.0F) {
    pcb_test_y_DW.d_n = *n;
    for (b_k = 0; b_k < 5; b_k++) {
      if (pcb_test_y_DW.d_n < 96.0) {
        pcb_test_y_DW.d_n++;
        b[(int32_T)pcb_test_y_DW.d_n - 1] = (uint8_T)d[b_k];
      }
    }

    *n = pcb_test_y_DW.d_n;
  } else {
    pcb_test_y_DW.d_n = *n;
    pcb_test_y_num(b, &pcb_test_y_DW.d_n, T);
    if (pcb_test_y_DW.d_n < 96.0) {
      pcb_test_y_DW.d_n++;
      b[(int32_T)pcb_test_y_DW.d_n - 1] = 67U;
    }

    *n = pcb_test_y_DW.d_n;
  }
}

/* Function for MATLAB Function: '<Root>/Report' */
static void pcb_test_y_message(uint8_T b[96], real_T *n, uint8_T m)
{
  int32_T k;
  static const char_T c[35] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', '2', ' ',
    'm', 'i', 'n', 'u', 't', 'e', 's', ' ', 'w', 'i', 't', 'h', 'o', 'u', 't',
    ' ', 'a', ' ', 'c', 'o', 'm', 'm', 'a', 'n', 'd' };

  static const char_T d[43] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', 'c', 'o',
    'i', 'l', ' ', 't', 'o', 'o', ' ', 'h', 'o', 't', ',', ' ', 'o', 'r', ' ',
    'i', 't', 's', ' ', 'N', 'T', 'C', ' ', 'i', 's', ' ', 's', 'h', 'o', 'r',
    't', 'e', 'd' };

  static const char_T e[45] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', 'd', 'r',
    'i', 'v', 'e', 'r', ' ', 't', 'o', 'o', ' ', 'h', 'o', 't', ',', ' ', 'o',
    'r', ' ', 'i', 't', 's', ' ', 'N', 'T', 'C', ' ', 'i', 's', ' ', 's', 'h',
    'o', 'r', 't', 'e', 'd' };

  static const char_T f[29] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', 'o', 'v',
    'e', 'r', '-', 'c', 'u', 'r', 'r', 'e', 'n', 't', ' ', '(', 'I', 'P', 'R',
    'O', 'P', 'I', ')' };

  static const char_T g[29] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', 'o', 'v',
    'e', 'r', '-', 'c', 'u', 'r', 'r', 'e', 'n', 't', ' ', '(', 'I', 'N', 'A',
    '2', '4', '0', ')' };

  static const char_T h[26] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', 's', 't',
    'o', 'p', ' ', 's', 'w', 'i', 't', 'c', 'h', ' ', 'o', 'p', 'e', 'n', 'e',
    'd' };

  static const char_T i[33] = { '>', ' ', 'T', 'R', 'I', 'P', ':', ' ', 'd', 'r',
    'i', 'v', 'e', 'r', ' ', 'f', 'a', 'u', 'l', 't', ' ', '(', 'n', 'F', 'A',
    'U', 'L', 'T', ' ', 'l', 'o', 'w', ')' };

  static const char_T j[23] = { '>', ' ', 'R', 'E', 'F', 'U', 'S', 'E', 'D', ':',
    ' ', 's', 'e', 'n', 'd', ' ', 'S', ' ', 'f', 'i', 'r', 's', 't' };

  static const char_T l[42] = { '>', ' ', 'R', 'E', 'F', 'U', 'S', 'E', 'D', ':',
    ' ', 'a', 'b', 'o', 'v', 'e', ' ', 't', 'h', 'e', ' ', 'l', 'i', 'm', 'i',
    't', ' ', 'i', 'n', ' ', 'T', 'e', 's', 't', '_', 'C', 'o', 'n', 't', 'r',
    'o', 'l' };

  static const char_T o[24] = { '>', ' ', 'R', 'E', 'F', 'U', 'S', 'E', 'D', ':',
    ' ', 's', 'e', 'n', 'd', ' ', 'E', '1', ' ', 'f', 'i', 'r', 's', 't' };

  static const char_T p[37] = { '>', ' ', 'R', 'E', 'F', 'U', 'S', 'E', 'D', ':',
    ' ', 's', 't', 'o', 'p', ' ', 's', 'w', 'i', 't', 'c', 'h', ' ', '(', 'J',
    '2', '0', '4', ')', ' ', 'i', 's', ' ', 'o', 'p', 'e', 'n' };

  static const char_T q[9] = { '>', ' ', 'f', 'a', 'n', ' ', 'o', 'f', 'f' };

  static const char_T r[8] = { '>', ' ', 'f', 'a', 'n', ' ', 'o', 'n' };

  static const char_T s[44] = { '>', ' ', 'l', 'a', 'm', 'p', ' ', 't', 'e', 's',
    't', ':', ' ', 'y', 'e', 'l', 'l', 'o', 'w', ',', ' ', 'g', 'r', 'e', 'e',
    'n', ',', ' ', 'r', 'e', 'd', ',', ' ', 'b', 'u', 'z', 'z', 'e', 'r', ',',
    ' ', 'f', 'a', 'n' };

  static const char_T t[13] = { '>', ' ', 'c', 'u', 'r', 'r', 'e', 'n', 't', ' ',
    's', 'e', 't' };

  static const char_T u[10] = { '>', ' ', 'd', 'u', 't', 'y', ' ', 's', 'e', 't'
  };

  static const char_T v[18] = { '>', ' ', 'S', 'T', 'O', 'P', ',', ' ', 'd', 'r',
    'i', 'v', 'e', 'r', ' ', 'o', 'f', 'f' };

  static const char_T w[41] = { '>', ' ', 'd', 'r', 'i', 'v', 'e', 'r', ' ', 'O',
    'N', ',', ' ', '0', ' ', 'V', ' ', 'o', 'n', ' ', 't', 'h', 'e', ' ', 'c',
    'o', 'i', 'l', '.', ' ', 'N', 'o', 'w', ' ', 'D', ' ', 'o', 'r', ' ', 'I',
    '.' };

  static const char_T x[46] = { '>', ' ', 'n', 'o', 't', ' ', 'u', 'n', 'd', 'e',
    'r', 's', 't', 'o', 'o', 'd', '.', ' ', 'U', 's', 'e', ' ', 'L', ' ', 'F',
    '1', ' ', 'F', '0', ' ', 'E', '1', ' ', 'E', '0', ' ', 'D', '1', '0', ' ',
    'I', '0', '.', '5', ' ', 'S' };

  switch (m) {
   case 1U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 41; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)w[k];
        }
      }

      *n = t_n;
    }
    break;

   case 2U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 18; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)v[k];
        }
      }

      *n = t_n;
    }
    break;

   case 3U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 10; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)u[k];
        }
      }

      *n = t_n;
    }
    break;

   case 4U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 13; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)t[k];
        }
      }

      *n = t_n;
    }
    break;

   case 5U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 44; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)s[k];
        }
      }

      *n = t_n;
    }
    break;

   case 6U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 8; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)r[k];
        }
      }

      *n = t_n;
    }
    break;

   case 7U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 9; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)q[k];
        }
      }

      *n = t_n;
    }
    break;

   case 10U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 37; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)p[k];
        }
      }

      *n = t_n;
    }
    break;

   case 11U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 24; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)o[k];
        }
      }

      *n = t_n;
    }
    break;

   case 12U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 42; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)l[k];
        }
      }

      *n = t_n;
    }
    break;

   case 14U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 23; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)j[k];
        }
      }

      *n = t_n;
    }
    break;

   case 20U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 33; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)i[k];
        }
      }

      *n = t_n;
    }
    break;

   case 21U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 26; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)h[k];
        }
      }

      *n = t_n;
    }
    break;

   case 22U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 29; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)g[k];
        }
      }

      *n = t_n;
    }
    break;

   case 23U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 29; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)f[k];
        }
      }

      *n = t_n;
    }
    break;

   case 24U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 45; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)e[k];
        }
      }

      *n = t_n;
    }
    break;

   case 25U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 43; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)d[k];
        }
      }

      *n = t_n;
    }
    break;

   case 26U:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 35; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)c[k];
        }
      }

      *n = t_n;
    }
    break;

   default:
    {
      real_T t_n;
      t_n = *n;
      for (k = 0; k < 46; k++) {
        if (t_n < 96.0) {
          t_n++;
          b[(int32_T)t_n - 1] = (uint8_T)x[k];
        }
      }

      *n = t_n;
    }
    break;
  }
}

static void pcb_test_y_SystemCore_setup(stm32cube_blocks_AnalogInput__T *obj)
{
  void * internalBufferPtr;
  ADC_Type_T adcStructLoc;
  obj->isSetupComplete = false;

  /* Start for MATLABSystem: '<S19>/Analog to Digital Converter' */
  obj->isInitialized = 1;
  internalBufferPtr = (void *)(NULL);

  /* Start for MATLABSystem: '<S19>/Analog to Digital Converter' */
  adcStructLoc.RegularNoOfConversion = 0U;
  adcStructLoc.InternalBufferPtr = internalBufferPtr;
  adcStructLoc.peripheralPtr = ADC2;
  adcStructLoc.dmaPeripheralPtr = NULL;
  adcStructLoc.dmastream = 0;
  adcStructLoc.DataTransferMode = ADC_DR_TRANSFER;
  adcStructLoc.DmaTransferMode = ADC_DMA_TRANSFER_LIMITED;

  /* Start for MATLABSystem: '<S19>/Analog to Digital Converter' */
  adcStructLoc.InternalBufferSize = 4U;
  adcStructLoc.InjectedNoOfConversion = 4U;
  obj->ADCHandle = ADC_Handle_Init(&adcStructLoc, ADC_NORMAL_MODE, 0,
    ADC_TRIGGER_AND_READ, LL_ADC_INJ_SEQ_SCAN_ENABLE_4RANKS);
  enableADCAutomaticCalibrationOffset(obj->ADCHandle, 2);
  enableADC(obj->ADCHandle);
  startADCConversionForExternalTrigger(obj->ADCHandle, 0);
  obj->isSetupComplete = true;
  obj->TunablePropsChanged = false;
}

static void pcb_test_y_SystemCore_setup_l(stm32cube_blocks_AnalogInput__T *obj)
{
  void * internalBufferPtr;
  ADC_Type_T adcStructLoc;
  obj->isSetupComplete = false;

  /* Start for MATLABSystem: '<S21>/Analog to Digital Converter' */
  obj->isInitialized = 1;
  internalBufferPtr = (void *)(NULL);

  /* Start for MATLABSystem: '<S21>/Analog to Digital Converter' */
  adcStructLoc.RegularNoOfConversion = 0U;
  adcStructLoc.InternalBufferPtr = internalBufferPtr;
  adcStructLoc.peripheralPtr = ADC3;
  adcStructLoc.dmaPeripheralPtr = NULL;
  adcStructLoc.dmastream = 0;
  adcStructLoc.DataTransferMode = ADC_DR_TRANSFER;
  adcStructLoc.DmaTransferMode = ADC_DMA_TRANSFER_LIMITED;

  /* Start for MATLABSystem: '<S21>/Analog to Digital Converter' */
  adcStructLoc.InternalBufferSize = 2U;
  adcStructLoc.InjectedNoOfConversion = 2U;
  obj->ADCHandle = ADC_Handle_Init(&adcStructLoc, ADC_NORMAL_MODE, 0,
    ADC_TRIGGER_AND_READ, LL_ADC_INJ_SEQ_SCAN_ENABLE_2RANKS);
  enableADCAutomaticCalibrationOffset(obj->ADCHandle, 2);
  enableADC(obj->ADCHandle);
  startADCConversionForExternalTrigger(obj->ADCHandle, 0);
  obj->isSetupComplete = true;
  obj->TunablePropsChanged = false;
}

static void pcb_test_y_SystemCore_setup_l4(stm32cube_blocks_UARTRead_pcb_T *obj)
{
  uint8_T * rxBufferPtr;
  UART_Type_T b;

  /* Start for MATLABSystem: '<Root>/LPUART1 Read' */
  obj->isInitialized = 1;
  rxBufferPtr = (void*)(&obj->UARTInternalBuffer[0]);
  b.enableRxOrTx = 1.0;
  b.mode = UART_RX_INTERRUPT_MODE;
  b.peripheralPtr = LPUART1;
  b.rxdmaPeripheralPtr = NULL;
  b.rxdmastream = 0;
  b.disableDMAIntOnError = false;

  /* Start for MATLABSystem: '<Root>/LPUART1 Read' */
  b.buffer.rxBufferSize = 128U;
  b.buffer.rxBufferPtr = rxBufferPtr;

  /* Start for MATLABSystem: '<Root>/LPUART1 Read' */
  obj->UARTHandle = MW_LPUART_Initialize(&b);
  obj->isSetupComplete = true;
}

static void pcb_test_y_UARTWrite_setupImpl(stm32cube_blocks_UARTWrite_pc_T *obj)
{
  uint8_T * txBufferPtr;
  UART_Type_T b;
  txBufferPtr = (void*)(&obj->UARTInternalBuffer[0]);

  /* Start for MATLABSystem: '<Root>/LPUART1 Write' */
  b.enableRxOrTx = 2U;
  b.mode = UART_TX_INTERRUPT_MODE;
  b.peripheralPtr = LPUART1;
  b.txdmaPeripheralPtr = NULL;
  b.txdmastream = 0;

  /* Start for MATLABSystem: '<Root>/LPUART1 Write' */
  b.buffer.txBufferSize = 128U;
  b.buffer.txBufferPtr = txBufferPtr;

  /* Start for MATLABSystem: '<Root>/LPUART1 Write' */
  obj->UARTHandle = MW_LPUART_Initialize(&b);
}

static void pcb_test_y_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_pc_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;
  b.PeripheralPtr = TIM1;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<S35>/PWM Output' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel1(obj->TimerHandle, ENABLE_CH);
  enableTimerChannel3(obj->TimerHandle, ENABLE_CH);

  /* Start for MATLABSystem: '<S35>/PWM Output' */
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<S35>/PWM Output' */
    enableCounter(obj->TimerHandle, false);
  }
}

static void pcb_test_y_SystemCore_setup_l4q(stm32cube_blocks_I2CControlle_T *obj)
{
  STM32_I2C_DataBufferSturct_T * c_rxBufferStructPtr;
  STM32_I2C_DataBufferSturct_T * c_txBufferStructPtr;
  STM32_I2C_ModuleStruct_T * c_h_i2c;
  STM32_I2C_Struct_T * i2cBlockStruct_loc;
  STM32_I2C_ModuleStruct_T b;
  obj->isSetupComplete = false;

  /* Start for MATLABSystem: '<Root>/RM3100 read 0x24' */
  obj->isInitialized = 1;
  b.instance = I2C1;
  b.txCommunicationMode = MW_I2C_COMMUNICATION_POLLING;
  b.rxCommunicationMode = MW_I2C_COMMUNICATION_POLLING;
  c_h_i2c = NULL;
  c_rxBufferStructPtr = NULL;
  c_txBufferStructPtr = NULL;

  /* Start for MATLABSystem: '<Root>/RM3100 read 0x24' */
  obj->MW_I2C_BlockStruct.h_i2c = c_h_i2c;
  obj->MW_I2C_BlockStruct.rxBufferStructPtr = c_rxBufferStructPtr;
  obj->MW_I2C_BlockStruct.txBufferStructPtr = c_txBufferStructPtr;
  i2cBlockStruct_loc = (STM32_I2C_Struct_T *)(&obj->MW_I2C_BlockStruct);
  obj->MW_I2C_HANDLE = I2C_Init(&b, i2cBlockStruct_loc);
  obj->isSetupComplete = true;
  obj->TunablePropsChanged = false;
}

static void pcb_test__I2CDrvBlock_setupImpl(stm32cube_blocks_I2CControl_l_T *obj)
{
  STM32_I2C_DataBufferSturct_T * c_rxBufferStructPtr;
  STM32_I2C_DataBufferSturct_T * c_txBufferStructPtr;
  STM32_I2C_ModuleStruct_T * c_h_i2c;
  STM32_I2C_Struct_T * i2cBlockStruct_loc;
  STM32_I2C_ModuleStruct_T b;
  b.instance = I2C1;
  b.txCommunicationMode = MW_I2C_COMMUNICATION_POLLING;
  b.rxCommunicationMode = MW_I2C_COMMUNICATION_POLLING;
  c_h_i2c = NULL;
  c_rxBufferStructPtr = NULL;
  c_txBufferStructPtr = NULL;

  /* Start for MATLABSystem: '<Root>/RM3100 start (0x00 = 0x70)' */
  obj->MW_I2C_BlockStruct.h_i2c = c_h_i2c;
  obj->MW_I2C_BlockStruct.rxBufferStructPtr = c_rxBufferStructPtr;
  obj->MW_I2C_BlockStruct.txBufferStructPtr = c_txBufferStructPtr;
  i2cBlockStruct_loc = (STM32_I2C_Struct_T *)(&obj->MW_I2C_BlockStruct);
  obj->MW_I2C_HANDLE = I2C_Init(&b, i2cBlockStruct_loc);
}

/* Model step function for TID0 */
void pcb_test_y_step0(void)            /* Sample time: [0.001s, 0.0s] */
{
  int32_T b_k;
  int32_T p;
  int32_T sgn;
  int32_T why;
  real32_T rtb_meas_idx_0;
  real32_T rtb_meas_idx_1;
  real32_T rtb_val;
  uint32_T dataBytesToRead;
  uint32_T pinReadLoc;
  uint16_T rtb_len_0;
  uint8_T b;
  uint8_T rtb_buzzer;
  uint8_T rtb_en;
  uint8_T rtb_fan;
  uint8_T rtb_led_idx_0;
  uint8_T rtb_led_idx_1;
  uint8_T rtb_led_idx_2;
  boolean_T rtb_DigitalPortRead;
  boolean_T rtb_DigitalPortRead_o;
  boolean_T running;
  static const char_T b_0[54] = { '>', ' ', 'P', 'C', 'B', ' ', 't', 'e', 's',
    't', ',', ' ', 'Y', ' ', 'a', 'x', 'i', 's', '.', ' ', 'C', 'o', 'm', 'm',
    'a', 'n', 'd', 's', ':', ' ', 'L', ' ', 'F', '1', ' ', 'F', '0', ' ', 'E',
    '1', ' ', 'E', '0', ' ', 'D', '1', '0', ' ', 'I', '0', '.', '5', ' ', 'S' };

  static const char_T d[6] = { ' ', 'd', 'u', 't', 'y', '=' };

  static const char_T f[9] = { 'A', ' ', 'I', 'P', 'R', 'O', 'P', 'I', '=' };

  static const char_T g[7] = { 'A', ' ', 'c', 'o', 'i', 'l', '=' };

  static const char_T h[5] = { ' ', 'd', 'r', 'v', '=' };

  static const char_T i[10] = { ' ', 'n', 'F', 'A', 'U', 'L', 'T', '=', 'o', 'k'
  };

  static const char_T j[10] = { ' ', 's', 'w', '=', 'c', 'l', 'o', 's', 'e', 'd'
  };

  static const char_T l[8] = { ' ', 's', 'w', '=', 'O', 'P', 'E', 'N' };

  static const char_T m[11] = { ' ', 'n', 'F', 'A', 'U', 'L', 'T', '=', 'L', 'O',
    'W' };

  static const uint8_T r[96] = { 32U, 32U, 32U, 32U, 32U, 66U, 61U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

  static const char_T t[7] = { ' ', 'r', 'a', 'w', ' ', 'I', '=' };

  static const char_T u[6] = { ' ', 'z', 'e', 'r', 'o', '=' };

  static const char_T v[8] = { ' ', 'i', 'p', 'r', 'o', 'p', 'i', '=' };

  static const char_T w[6] = { ' ', 'c', 'o', 'i', 'l', '=' };

  static const uint8_T x[96] = { 32U, 32U, 32U, 32U, 32U, 66U, 61U, 70U, 65U,
    73U, 76U, 69U, 68U, 40U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U,
    0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

  int32_T exitg1;
  boolean_T guard1;

  {                                    /* Sample time: [0.001s, 0.0s] */
    rate_monotonic_scheduler();
  }

  /* MATLABSystem: '<S19>/Analog to Digital Converter' */
  if (pcb_test_y_DW.obj_p.TunablePropsChanged) {
    pcb_test_y_DW.obj_p.TunablePropsChanged = false;
  }

  injectedReadADCNormal(pcb_test_y_DW.obj_p.ADCHandle, ADC_TRIGGER_AND_READ,
                        &pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[0]);

  /* MATLABSystem: '<S21>/Analog to Digital Converter' */
  if (pcb_test_y_DW.obj_c.TunablePropsChanged) {
    pcb_test_y_DW.obj_c.TunablePropsChanged = false;
  }

  injectedReadADCNormal(pcb_test_y_DW.obj_c.ADCHandle, ADC_TRIGGER_AND_READ,
                        &pcb_test_y_DW.rtb_AnalogtoDigitalConverter_f[0]);

  /* MATLAB Function: '<Root>/Read_Sensors' incorporates:
   *  MATLABSystem: '<S19>/Analog to Digital Converter'
   *  MATLABSystem: '<S21>/Analog to Digital Converter'
   */
  if (pcb_test_y_DW.n < 500.0) {
    pcb_test_y_DW.total += (real_T)
      pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[0];
    pcb_test_y_DW.n++;
    if (pcb_test_y_DW.n == 500.0) {
      pcb_test_y_DW.zero = pcb_test_y_DW.total / 500.0;
    }
  }

  if (pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[1] > 4055) {
    pcb_test_y_DW.T = -99.0;
  } else if (pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[1] < 40) {
    pcb_test_y_DW.T = 199.0;
  } else {
    pcb_test_y_DW.T = 1.0 / (log((real_T)
      pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[1] / (4095.0 - (real_T)
      pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[1])) / 3988.0 +
      0.0033540164346805303) - 273.15;
  }

  if (pcb_test_y_DW.rtb_AnalogtoDigitalConverter_f[0] > 4055) {
    pcb_test_y_DW.b_T = -99.0;
  } else if (pcb_test_y_DW.rtb_AnalogtoDigitalConverter_f[0] < 40) {
    pcb_test_y_DW.b_T = 199.0;
  } else {
    pcb_test_y_DW.b_T = 1.0 / (log((real_T)
      pcb_test_y_DW.rtb_AnalogtoDigitalConverter_f[0] / (4095.0 - (real_T)
      pcb_test_y_DW.rtb_AnalogtoDigitalConverter_f[0])) / 3940.0 +
      0.0033540164346805303) - 273.15;
  }

  rtb_meas_idx_0 = (real32_T)(((real_T)
    pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[0] - pcb_test_y_DW.zero) *
    0.0008058608058608059 / 0.2);
  rtb_meas_idx_1 = (real32_T)((real_T)
    pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[3] * 0.0008058608058608059 /
    0.509);
  pcb_test_y_DW.d = rt_roundd_snf(pcb_test_y_DW.zero);

  /* MATLABSystem: '<Root>/LPUART1 Read' */
  dataBytesToRead = getBytesToBeReadFromBuffer(pcb_test_y_DW.obj.UARTHandle, 32U,
    0U);
  if (dataBytesToRead > 0U) {
    MW_LPUART_ReceiveUsingBuffer(pcb_test_y_DW.obj.UARTHandle,
      &pcb_test_y_DW.rtb_LPUART1Read_o1_g[0], dataBytesToRead, &pinReadLoc);
  } else {
    MW_LPUART_GetReadErrorStatus(pcb_test_y_DW.obj.UARTHandle);
    pinReadLoc = 0U;
  }

  /* MATLAB Function: '<Root>/Test_Command' incorporates:
   *  MATLABSystem: '<Root>/LPUART1 Read'
   * */
  rtb_en = 0U;
  rtb_val = 0.0F;
  why = (int32_T)fmin(pinReadLoc, 32.0);
  for (pcb_test_y_DW.i = 0; pcb_test_y_DW.i < why; pcb_test_y_DW.i++) {
    b = pcb_test_y_DW.rtb_LPUART1Read_o1_g[pcb_test_y_DW.i];
    if ((b >= 97) && (b <= 122)) {
      b = (uint8_T)(b - 32);
    }

    if (b == 83) {
      rtb_en = 83U;
      rtb_val = 0.0F;
      pcb_test_y_DW.cnt = 0.0;
    } else if ((b == 10) || (b == 13)) {
      if ((pcb_test_y_DW.cnt > 0.0) && (rtb_en != 83)) {
        rtb_en = pcb_test_y_DW.buf[0];
        rtb_val = 0.0F;
        if (pcb_test_y_DW.buf[0] == 76) {
          if (pcb_test_y_DW.cnt > 1.0) {
            rtb_en = 63U;
          }
        } else if ((pcb_test_y_DW.buf[0] != 70) && (pcb_test_y_DW.buf[0] != 69) &&
                   (pcb_test_y_DW.buf[0] != 68) && (pcb_test_y_DW.buf[0] != 73))
        {
          rtb_en = 63U;
        } else {
          sgn = 1;
          p = 2;
          pcb_test_y_DW.x = 0.0;
          pcb_test_y_DW.scale = 0.0;
          pcb_test_y_DW.digits = 0.0;
          if ((pcb_test_y_DW.cnt >= 2.0) && ((pcb_test_y_DW.buf[1] == 45) ||
               (pcb_test_y_DW.buf[1] == 43))) {
            if (pcb_test_y_DW.buf[1] == 45) {
              sgn = -1;
            }

            p = 3;
          }

          b_k = 0;
          do {
            exitg1 = 0;
            if (b_k <= (int32_T)((1.0 - (real_T)p) + pcb_test_y_DW.cnt) - 1) {
              b = pcb_test_y_DW.buf[(int32_T)((real_T)p + (real_T)b_k) - 1];
              if ((b >= 48) && (b <= 57)) {
                pcb_test_y_DW.digits++;
                if (pcb_test_y_DW.scale == 0.0) {
                  pcb_test_y_DW.x = ((real_T)b - 48.0) + 10.0 * pcb_test_y_DW.x;
                } else {
                  pcb_test_y_DW.x += ((real_T)b - 48.0) * pcb_test_y_DW.scale;
                  pcb_test_y_DW.scale /= 10.0;
                }

                b_k++;
              } else if (b == 46) {
                if (pcb_test_y_DW.scale == 0.0) {
                  pcb_test_y_DW.scale = 0.1;
                  b_k++;
                } else {
                  rtb_en = 63U;
                  exitg1 = 1;
                }
              } else {
                rtb_en = 63U;
                exitg1 = 1;
              }
            } else {
              if (pcb_test_y_DW.digits == 0.0) {
                rtb_en = 63U;
              } else {
                rtb_val = (real32_T)((real_T)sgn * pcb_test_y_DW.x);
              }

              exitg1 = 1;
            }
          } while (exitg1 == 0);
        }
      }

      pcb_test_y_DW.cnt = 0.0;
    } else if ((b == 8) || (b == 127)) {
      pcb_test_y_DW.cnt = fmax(pcb_test_y_DW.cnt - 1.0, 0.0);
    } else if ((b > 32) && (pcb_test_y_DW.cnt < 16.0)) {
      pcb_test_y_DW.cnt++;
      pcb_test_y_DW.buf[(int32_T)pcb_test_y_DW.cnt - 1] = b;
    }
  }

  /* MATLABSystem: '<S39>/Digital Port Read' */
  pinReadLoc = LL_GPIO_ReadInputPort(GPIOB);
  rtb_DigitalPortRead = ((pinReadLoc & 32768U) != 0U);

  /* MATLABSystem: '<S37>/Digital Port Read' */
  pinReadLoc = LL_GPIO_ReadInputPort(GPIOB);
  rtb_DigitalPortRead_o = ((pinReadLoc & 32U) != 0U);

  /* MATLAB Function: '<Root>/Test_Control' incorporates:
   *  MATLAB Function: '<Root>/Read_Sensors'
   *  MATLAB Function: '<Root>/Test_Command'
   */
  b = 0U;
  running = ((pcb_test_y_DW.phase == 1.0) || (pcb_test_y_DW.phase == 2.0));
  pcb_test_y_DW.quiet++;
  if (rtb_en != 0) {
    pcb_test_y_DW.quiet = 0.0;
  }

  switch (rtb_en) {
   case 83U:
    if (running) {
      pcb_test_y_DW.phase = 3.0;
      pcb_test_y_DW.t = 0.0;
    }

    pcb_test_y_DW.panel = 0.0;
    b = 2U;
    break;

   case 69U:
    if (rtb_val == 0.0F) {
      if (running) {
        pcb_test_y_DW.phase = 3.0;
        pcb_test_y_DW.t = 0.0;
      }

      b = 2U;
    } else if (rtb_val != 1.0F) {
      b = 13U;
    } else if (!rtb_DigitalPortRead_o) {
      b = 10U;
    } else {
      if (pcb_test_y_DW.phase == 0.0) {
        pcb_test_y_DW.phase = 1.0;
        pcb_test_y_DW.t = 0.0;
        pcb_test_y_DW.trip = 0.0;
        pcb_test_y_DW.panel = 0.0;
        pcb_test_y_DW.mode = 0.0;
        pcb_test_y_DW.dset = 0.0;
        pcb_test_y_DW.duty = 0.0;
        pcb_test_y_DW.iset = 0.0;
        pcb_test_y_DW.iref = 0.0;
        pcb_test_y_DW.integ = 0.0;
        pcb_test_y_DW.bad[0] = 0.0;
        pcb_test_y_DW.bad[1] = 0.0;
        pcb_test_y_DW.bad[2] = 0.0;
        pcb_test_y_DW.bad[3] = 0.0;
      }

      b = 1U;
    }
    break;

   case 68U:
    if (pcb_test_y_DW.phase != 2.0) {
      b = 11U;
    } else if (fabs(rtb_val) > 30.0) {
      b = 12U;
    } else {
      pcb_test_y_DW.mode = 0.0;
      pcb_test_y_DW.dset = rtb_val;
      b = 3U;
    }
    break;

   case 73U:
    if (pcb_test_y_DW.phase != 2.0) {
      b = 11U;
    } else if (fabs(rtb_val) > 1.0) {
      b = 12U;
    } else {
      if (pcb_test_y_DW.mode == 0.0) {
        pcb_test_y_DW.iref = rtb_meas_idx_0;
        pcb_test_y_DW.integ = pcb_test_y_DW.duty / 100.0 * 48.0;
      }

      pcb_test_y_DW.mode = 1.0;
      pcb_test_y_DW.iset = rtb_val;
      b = 4U;
    }
    break;

   case 70U:
    if ((rtb_val == 0.0F) || (rtb_val == 1.0F)) {
      pcb_test_y_DW.fanOn = (rtb_val == 1.0F);
      b = (uint8_T)(7 - (int32_T)rtb_val);
    } else {
      b = 13U;
    }
    break;

   case 76U:
    if (pcb_test_y_DW.phase == 0.0) {
      pcb_test_y_DW.panel = 1.0;
      b = 5U;
    } else {
      b = 14U;
    }
    break;

   case 63U:
    b = 13U;
    break;
  }

  if ((pcb_test_y_DW.phase == 1.0) || (pcb_test_y_DW.phase == 2.0)) {
    pcb_test_y_DW.bad[0] = (real_T)(!rtb_DigitalPortRead &&
      (!(pcb_test_y_DW.phase == 1.0) || !(pcb_test_y_DW.t < 4.0))) *
      (pcb_test_y_DW.bad[0] + 1.0);
    pcb_test_y_DW.bad[1] = (pcb_test_y_DW.bad[1] + 1.0) * (real_T)
      !rtb_DigitalPortRead_o;
    pcb_test_y_DW.bad[2] = (pcb_test_y_DW.bad[2] + 1.0) * (real_T)(fabs
      (rtb_meas_idx_0) > 2.0);
    pcb_test_y_DW.bad[3] = (pcb_test_y_DW.bad[3] + 1.0) * (real_T)
      (rtb_meas_idx_1 > 2.0F);
    guard1 = false;
    if (pcb_test_y_DW.bad[1] >= 2.0) {
      why = 21;
      guard1 = true;
    } else if (pcb_test_y_DW.bad[0] >= 2.0) {
      why = 20;
      guard1 = true;
    } else if (pcb_test_y_DW.bad[2] >= 2.0) {
      why = 22;
      guard1 = true;
    } else if (pcb_test_y_DW.bad[3] >= 2.0) {
      why = 23;
      guard1 = true;
    } else if ((real32_T)pcb_test_y_DW.b_T > 90.0F) {
      why = 24;
      guard1 = true;
    } else if ((real32_T)pcb_test_y_DW.T > 45.0F) {
      why = 25;
      guard1 = true;
    } else if (pcb_test_y_DW.quiet > 120000.0) {
      why = 26;
      guard1 = true;
    }

    if (guard1) {
      pcb_test_y_DW.trip = why;
      b = (uint8_T)why;
      pcb_test_y_DW.beep = 150.0;
      pcb_test_y_DW.phase = 3.0;
      pcb_test_y_DW.t = 0.0;
    }
  }

  rtb_en = 0U;
  pcb_test_y_DW.x = 0.0;
  pcb_test_y_DW.scale = 0.0;
  switch ((int32_T)pcb_test_y_DW.phase) {
   case 1:
    rtb_en = 1U;
    pcb_test_y_DW.x = 100.0;
    pcb_test_y_DW.scale = 100.0;
    pcb_test_y_DW.t++;
    if (pcb_test_y_DW.t >= 6.0) {
      pcb_test_y_DW.phase = 2.0;
    }
    break;

   case 2:
    rtb_en = 1U;
    if (pcb_test_y_DW.mode == 0.0) {
      pcb_test_y_DW.duty += fmin(fmax(pcb_test_y_DW.dset - pcb_test_y_DW.duty,
        -0.1), 0.1);
    } else {
      pcb_test_y_DW.iref += fmin(fmax(pcb_test_y_DW.iset - pcb_test_y_DW.iref,
        -0.002), 0.002);
      pcb_test_y_DW.x = pcb_test_y_DW.iref - rtb_meas_idx_0;
      pcb_test_y_DW.integ = fmin(fmax(0.61 * pcb_test_y_DW.x +
        pcb_test_y_DW.integ, -14.399999999999999), 14.399999999999999);
      pcb_test_y_DW.duty = fmin(fmax(1.3 * pcb_test_y_DW.x + pcb_test_y_DW.integ,
        -14.399999999999999), 14.399999999999999) / 48.0 * 100.0;
    }

    if (pcb_test_y_DW.duty >= 0.0) {
      pcb_test_y_DW.x = 100.0;
      pcb_test_y_DW.scale = 100.0 - pcb_test_y_DW.duty;
    } else {
      pcb_test_y_DW.x = pcb_test_y_DW.duty + 100.0;
      pcb_test_y_DW.scale = 100.0;
    }
    break;

   case 3:
    rtb_en = 1U;
    pcb_test_y_DW.x = 100.0;
    pcb_test_y_DW.scale = 100.0;
    pcb_test_y_DW.duty = 0.0;
    pcb_test_y_DW.t++;
    if (pcb_test_y_DW.t >= 20.0) {
      pcb_test_y_DW.phase = 0.0;
    }
    break;
  }

  rtb_led_idx_0 = (uint8_T)((pcb_test_y_DW.phase == 0.0) && (pcb_test_y_DW.trip ==
    0.0));
  rtb_led_idx_1 = (uint8_T)((pcb_test_y_DW.phase == 1.0) || (pcb_test_y_DW.phase
    == 2.0));
  rtb_led_idx_2 = (uint8_T)(pcb_test_y_DW.trip != 0.0);
  rtb_buzzer = (uint8_T)(pcb_test_y_DW.beep > 0.0);
  pcb_test_y_DW.beep = fmax(pcb_test_y_DW.beep - 1.0, 0.0);
  rtb_fan = (uint8_T)(pcb_test_y_DW.fanOn || (((real32_T)pcb_test_y_DW.b_T >
    45.0F) && ((real32_T)pcb_test_y_DW.b_T < 150.0F)));
  if (pcb_test_y_DW.panel > 0.0) {
    rtb_led_idx_0 = (uint8_T)(pcb_test_y_DW.panel <= 1000.0);
    rtb_led_idx_1 = (uint8_T)((pcb_test_y_DW.panel > 1000.0) &&
      (pcb_test_y_DW.panel <= 2000.0));
    rtb_led_idx_2 = (uint8_T)((pcb_test_y_DW.panel > 2000.0) &&
      (pcb_test_y_DW.panel <= 3000.0));
    rtb_buzzer = (uint8_T)((pcb_test_y_DW.panel > 3000.0) &&
      (pcb_test_y_DW.panel <= 3300.0));
    rtb_fan = (uint8_T)(pcb_test_y_DW.panel > 4000.0);
    pcb_test_y_DW.panel++;
    if (pcb_test_y_DW.panel > 7000.0) {
      pcb_test_y_DW.panel = 0.0;
    }
  }

  /* RateTransition: '<Root>/RT' */
  if (pcb_test_y_M->Timing.RateInteraction.TID0_1) {
    /* RateTransition: '<Root>/RT' */
    pcb_test_y_DW.RT_a[0] = pcb_test_y_DW.RT_Buffer0[0];
    pcb_test_y_DW.RT_a[1] = pcb_test_y_DW.RT_Buffer0[1];
    pcb_test_y_DW.RT_a[2] = pcb_test_y_DW.RT_Buffer0[2];
    pcb_test_y_DW.RT_a[3] = pcb_test_y_DW.RT_Buffer0[3];
  }

  /* End of RateTransition: '<Root>/RT' */

  /* MATLAB Function: '<Root>/Report' incorporates:
   *  MATLAB Function: '<Root>/Read_Sensors'
   *  MATLAB Function: '<Root>/Test_Control'
   *  MATLABSystem: '<S19>/Analog to Digital Converter'
   *  MATLABSystem: '<S21>/Analog to Digital Converter'
   *  RateTransition: '<Root>/RT'
   */
  if ((b != 0) && ((pcb_test_y_DW.pend < 20) || (b >= 20))) {
    pcb_test_y_DW.pend = b;
  }

  if (pcb_test_y_DW.tick == 0.0) {
    pcb_test_y_DW.want[0] = true;
  }

  if (pcb_test_y_DW.tick == 250.0) {
    pcb_test_y_DW.want[1] = true;
  }

  pcb_test_y_DW.tick = pcb_test_y_mod(pcb_test_y_DW.tick + 1.0);
  memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
  pcb_test_y_DW.digits = 0.0;
  if (pcb_test_y_DW.gap > 0.0) {
    pcb_test_y_DW.gap--;
  } else if (pcb_test_y_DW.hello) {
    pcb_test_y_DW.hello = false;
    memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
    for (why = 0; why < 54; why++) {
      pcb_test_y_DW.bytes[why] = (uint8_T)b_0[why];
    }

    pcb_test_y_DW.digits = 54.0;
  } else if (pcb_test_y_DW.pend != 0) {
    memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
    pcb_test_y_message(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                       pcb_test_y_DW.pend);
    pcb_test_y_DW.pend = 0U;
  } else if (pcb_test_y_DW.want[0]) {
    pcb_test_y_DW.want[0] = false;
    if (((real32_T)pcb_test_y_DW.phase == 0.0F) && ((real32_T)pcb_test_y_DW.trip
         != 0.0F)) {
      memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
      pcb_test_y_DW.bytes[0] = 84U;
      pcb_test_y_DW.bytes[1] = 82U;
      pcb_test_y_DW.bytes[2] = 73U;
      pcb_test_y_DW.bytes[3] = 80U;
    } else if ((real32_T)pcb_test_y_DW.phase == 0.0F) {
      memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
      pcb_test_y_DW.bytes[0] = 79U;
      pcb_test_y_DW.bytes[1] = 70U;
      pcb_test_y_DW.bytes[2] = 70U;
      pcb_test_y_DW.bytes[3] = 32U;
    } else if ((real32_T)pcb_test_y_DW.phase == 2.0F) {
      memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
      pcb_test_y_DW.bytes[0] = 79U;
      pcb_test_y_DW.bytes[1] = 78U;
      pcb_test_y_DW.bytes[2] = 32U;
      pcb_test_y_DW.bytes[3] = 32U;
    } else {
      memset(&pcb_test_y_DW.bytes[0], 0, 96U * sizeof(uint8_T));
      pcb_test_y_DW.bytes[0] = 46U;
      pcb_test_y_DW.bytes[1] = 46U;
      pcb_test_y_DW.bytes[2] = 46U;
      pcb_test_y_DW.bytes[3] = 32U;
    }

    for (why = 0; why < 6; why++) {
      pcb_test_y_DW.bytes[why + 4] = (uint8_T)d[why];
    }

    pcb_test_y_DW.digits = 10.0;
    pcb_test_y_num(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits, (real32_T)
                   pcb_test_y_DW.duty);
    if (pcb_test_y_DW.digits < 96.0) {
      pcb_test_y_DW.digits++;
      pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 37U;
    }

    if (pcb_test_y_DW.digits < 96.0) {
      pcb_test_y_DW.digits++;
      pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 32U;
    }

    if (pcb_test_y_DW.digits < 96.0) {
      pcb_test_y_DW.digits++;
      pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 73U;
    }

    if (pcb_test_y_DW.digits < 96.0) {
      pcb_test_y_DW.digits++;
      pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 61U;
    }

    pcb_test_y_num_e(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits, rtb_meas_idx_0,
                     3.0);
    for (why = 0; why < 9; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)f[why];
      }
    }

    pcb_test_y_num_e(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits, rtb_meas_idx_1,
                     3.0);
    for (why = 0; why < 7; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)g[why];
      }
    }

    pcb_test_y_temp(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits, (real32_T)
                    pcb_test_y_DW.T);
    for (why = 0; why < 5; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)h[why];
      }
    }

    pcb_test_y_temp(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits, (real32_T)
                    pcb_test_y_DW.b_T);
    if (rtb_DigitalPortRead) {
      for (why = 0; why < 10; why++) {
        if (pcb_test_y_DW.digits < 96.0) {
          pcb_test_y_DW.digits++;
          pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)
            i[why];
        }
      }
    } else {
      for (why = 0; why < 11; why++) {
        if (pcb_test_y_DW.digits < 96.0) {
          pcb_test_y_DW.digits++;
          pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)
            m[why];
        }
      }
    }

    if (rtb_DigitalPortRead_o) {
      for (why = 0; why < 10; why++) {
        if (pcb_test_y_DW.digits < 96.0) {
          pcb_test_y_DW.digits++;
          pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)
            j[why];
        }
      }
    } else {
      for (why = 0; why < 8; why++) {
        if (pcb_test_y_DW.digits < 96.0) {
          pcb_test_y_DW.digits++;
          pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)
            l[why];
        }
      }
    }
  } else if (pcb_test_y_DW.want[1]) {
    pcb_test_y_DW.want[1] = false;
    if (pcb_test_y_DW.RT_a[3] == 0.0F) {
      memcpy(&pcb_test_y_DW.bytes[0], &r[0], 96U * sizeof(uint8_T));
      pcb_test_y_DW.digits = 7.0;
      pcb_test_y_num(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                     pcb_test_y_DW.RT_a[0]);
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 44U;
      }

      pcb_test_y_num(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                     pcb_test_y_DW.RT_a[1]);
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 44U;
      }

      pcb_test_y_num(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                     pcb_test_y_DW.RT_a[2]);
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 117U;
      }

      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 84U;
      }
    } else {
      memcpy(&pcb_test_y_DW.bytes[0], &x[0], 96U * sizeof(uint8_T));
      pcb_test_y_DW.digits = 14.0;
      pcb_test_y_whole_d(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                         pcb_test_y_DW.RT_a[3]);
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = 41U;
      }
    }

    for (why = 0; why < 7; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)t[why];
      }
    }

    pcb_test_y_whole_dd(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                        pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[0]);
    for (why = 0; why < 6; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)u[why];
      }
    }

    /* MATLAB Function: '<Root>/Read_Sensors' incorporates:
     *  MATLABSystem: '<S19>/Analog to Digital Converter'
     *  RateTransition: '<Root>/RT'
     */
    if (pcb_test_y_DW.d < 65536.0) {
      if (pcb_test_y_DW.d >= 0.0) {
        rtb_len_0 = (uint16_T)pcb_test_y_DW.d;
      } else {
        rtb_len_0 = 0U;
      }
    } else {
      rtb_len_0 = MAX_uint16_T;
    }

    pcb_test_y_whole_dd(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits, rtb_len_0);
    for (why = 0; why < 8; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)v[why];
      }
    }

    pcb_test_y_whole_dd(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                        pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[3]);
    for (why = 0; why < 6; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)w[why];
      }
    }

    pcb_test_y_whole_dd(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                        pcb_test_y_DW.rtb_AnalogtoDigitalConverter__c[1]);
    for (why = 0; why < 5; why++) {
      if (pcb_test_y_DW.digits < 96.0) {
        pcb_test_y_DW.digits++;
        pcb_test_y_DW.bytes[(int32_T)pcb_test_y_DW.digits - 1] = (uint8_T)h[why];
      }
    }

    pcb_test_y_whole_dd(pcb_test_y_DW.bytes, &pcb_test_y_DW.digits,
                        pcb_test_y_DW.rtb_AnalogtoDigitalConverter_f[0]);
  }

  if (pcb_test_y_DW.digits > 0.0) {
    pcb_test_y_DW.digits = fmin(pcb_test_y_DW.digits, 94.0);
    pcb_test_y_DW.bytes[(int32_T)(pcb_test_y_DW.digits + 1.0) - 1] = 13U;
    pcb_test_y_DW.bytes[(int32_T)(pcb_test_y_DW.digits + 2.0) - 1] = 10U;
    pcb_test_y_DW.digits += 2.0;
    pcb_test_y_DW.gap = 10.0;
  }

  pcb_test_y_DW.d = rt_roundd_snf(pcb_test_y_DW.digits);
  if (pcb_test_y_DW.d < 65536.0) {
    if (pcb_test_y_DW.d >= 0.0) {
      rtb_len_0 = (uint16_T)pcb_test_y_DW.d;
    } else {
      rtb_len_0 = 0U;
    }
  } else {
    rtb_len_0 = MAX_uint16_T;
  }

  /* MATLABSystem: '<Root>/LPUART1 Write' incorporates:
   *  MATLAB Function: '<Root>/Report'
   */
  pinReadLoc = 96U;
  if (rtb_len_0 < 96) {
    pinReadLoc = rtb_len_0;
  }

  MW_LPUART_TransmitUsingInterrupt(pcb_test_y_DW.obj_m.UARTHandle,
    &pcb_test_y_DW.bytes[0], pinReadLoc, 0U, &dataBytesToRead);

  /* End of MATLABSystem: '<Root>/LPUART1 Write' */

  /* MATLABSystem: '<S29>/Digital Port Write' */
  pcb_test_y_DW.portNameLoc = GPIOC;
  pcb_test_y_DW.shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_led_idx_1 != 0) {
    pinReadLoc = 256U;
  } else {
    pinReadLoc = 0U;
  }

  pinReadLoc = mw_shift(pinReadLoc, pcb_test_y_DW.shiftVal);
  dataBytesToRead = mw_shift(256U, pcb_test_y_DW.shiftVal);
  LL_GPIO_SetOutputPin(pcb_test_y_DW.portNameLoc, pinReadLoc);
  LL_GPIO_ResetOutputPin(pcb_test_y_DW.portNameLoc, ~pinReadLoc &
    dataBytesToRead);

  /* End of MATLABSystem: '<S29>/Digital Port Write' */

  /* MATLABSystem: '<S31>/Digital Port Write' */
  pcb_test_y_DW.portNameLoc = GPIOB;
  pcb_test_y_DW.shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_led_idx_2 != 0) {
    pinReadLoc = 512U;
  } else {
    pinReadLoc = 0U;
  }

  pinReadLoc = mw_shift(pinReadLoc, pcb_test_y_DW.shiftVal);
  dataBytesToRead = mw_shift(512U, pcb_test_y_DW.shiftVal);
  LL_GPIO_SetOutputPin(pcb_test_y_DW.portNameLoc, pinReadLoc);
  LL_GPIO_ResetOutputPin(pcb_test_y_DW.portNameLoc, ~pinReadLoc &
    dataBytesToRead);

  /* End of MATLABSystem: '<S31>/Digital Port Write' */

  /* MATLABSystem: '<S33>/Digital Port Write' */
  pcb_test_y_DW.portNameLoc = GPIOC;
  pcb_test_y_DW.shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_led_idx_0 != 0) {
    pinReadLoc = 512U;
  } else {
    pinReadLoc = 0U;
  }

  pinReadLoc = mw_shift(pinReadLoc, pcb_test_y_DW.shiftVal);
  dataBytesToRead = mw_shift(512U, pcb_test_y_DW.shiftVal);
  LL_GPIO_SetOutputPin(pcb_test_y_DW.portNameLoc, pinReadLoc);
  LL_GPIO_ResetOutputPin(pcb_test_y_DW.portNameLoc, ~pinReadLoc &
    dataBytesToRead);

  /* End of MATLABSystem: '<S33>/Digital Port Write' */

  /* MATLABSystem: '<S23>/Digital Port Write' */
  pcb_test_y_DW.portNameLoc = GPIOA;
  pcb_test_y_DW.shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_buzzer != 0) {
    pinReadLoc = 4096U;
  } else {
    pinReadLoc = 0U;
  }

  pinReadLoc = mw_shift(pinReadLoc, pcb_test_y_DW.shiftVal);
  dataBytesToRead = mw_shift(4096U, pcb_test_y_DW.shiftVal);
  LL_GPIO_SetOutputPin(pcb_test_y_DW.portNameLoc, pinReadLoc);
  LL_GPIO_ResetOutputPin(pcb_test_y_DW.portNameLoc, ~pinReadLoc &
    dataBytesToRead);

  /* End of MATLABSystem: '<S23>/Digital Port Write' */

  /* MATLABSystem: '<S25>/Digital Port Write' */
  pcb_test_y_DW.portNameLoc = GPIOC;
  pcb_test_y_DW.shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_en != 0) {
    pinReadLoc = 2048U;
  } else {
    pinReadLoc = 0U;
  }

  pinReadLoc = mw_shift(pinReadLoc, pcb_test_y_DW.shiftVal);
  dataBytesToRead = mw_shift(2048U, pcb_test_y_DW.shiftVal);
  LL_GPIO_SetOutputPin(pcb_test_y_DW.portNameLoc, pinReadLoc);
  LL_GPIO_ResetOutputPin(pcb_test_y_DW.portNameLoc, ~pinReadLoc &
    dataBytesToRead);

  /* End of MATLABSystem: '<S25>/Digital Port Write' */

  /* MATLABSystem: '<S27>/Digital Port Write' */
  pcb_test_y_DW.portNameLoc = GPIOB;
  pcb_test_y_DW.shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_fan != 0) {
    pinReadLoc = 64U;
  } else {
    pinReadLoc = 0U;
  }

  pinReadLoc = mw_shift(pinReadLoc, pcb_test_y_DW.shiftVal);
  dataBytesToRead = mw_shift(64U, pcb_test_y_DW.shiftVal);
  LL_GPIO_SetOutputPin(pcb_test_y_DW.portNameLoc, pinReadLoc);
  LL_GPIO_ResetOutputPin(pcb_test_y_DW.portNameLoc, ~pinReadLoc &
    dataBytesToRead);

  /* End of MATLABSystem: '<S27>/Digital Port Write' */

  /* MATLABSystem: '<S35>/PWM Output' incorporates:
   *  MATLAB Function: '<Root>/Test_Control'
   */
  setDutyCycleInPercentageChannel1(pcb_test_y_DW.obj_f.TimerHandle, (real32_T)
    pcb_test_y_DW.scale);
  setDutyCycleInPercentageChannel3(pcb_test_y_DW.obj_f.TimerHandle, (real32_T)
    pcb_test_y_DW.x);

  /* MATLAB Function: '<Root>/Watchdog' */
  LL_IWDG_ReloadCounter(IWDG);
}

/* Model step function for TID1 */
void pcb_test_y_step1(void)            /* Sample time: [0.1s, 0.0s] */
{
  int32_T i;
  real32_T rtb_mag[4];
  uint32_T status;
  uint8_T rtb_RM3100read0x24_o1_0[9];
  uint8_T rxDataLoc[9];
  uint8_T SwappedDataBytes[2];
  uint8_T txDataSwapLoc;

  /* MATLABSystem: '<Root>/RM3100 read 0x24' */
  if (pcb_test_y_DW.obj_o.TunablePropsChanged) {
    pcb_test_y_DW.obj_o.TunablePropsChanged = false;
  }

  txDataSwapLoc = 36U;
  status = I2C_Controller_TransmitData_Polling(pcb_test_y_DW.obj_o.MW_I2C_HANDLE,
    33, &txDataSwapLoc, 1U, true, true, 5U);
  if (status == 0U) {
    status = I2C_Controller_ReceiveData_Polling
      (pcb_test_y_DW.obj_o.MW_I2C_HANDLE, 33, &rxDataLoc[0], 9U, false, false,
       5U);
    memcpy((void *)&rtb_RM3100read0x24_o1_0[0], (void *)&rxDataLoc[0], (size_t)9
           * sizeof(uint8_T));
  } else {
    for (i = 0; i < 9; i++) {
      rtb_RM3100read0x24_o1_0[i] = 0U;
    }
  }

  /* MATLAB Function: '<Root>/RM3100' incorporates:
   *  MATLABSystem: '<Root>/RM3100 read 0x24'
   * */
  i = ((rtb_RM3100read0x24_o1_0[0] << 16) + (rtb_RM3100read0x24_o1_0[1] << 8)) +
    rtb_RM3100read0x24_o1_0[2];
  if (i >= 8388608) {
    i -= 16777216;
  }

  rtb_mag[0] = (real32_T)((real_T)i / 75.0);
  i = ((rtb_RM3100read0x24_o1_0[3] << 16) + (rtb_RM3100read0x24_o1_0[4] << 8)) +
    rtb_RM3100read0x24_o1_0[5];
  if (i >= 8388608) {
    i -= 16777216;
  }

  rtb_mag[1] = (real32_T)((real_T)i / 75.0);
  i = ((rtb_RM3100read0x24_o1_0[6] << 16) + (rtb_RM3100read0x24_o1_0[7] << 8)) +
    rtb_RM3100read0x24_o1_0[8];
  if (i >= 8388608) {
    i -= 16777216;
  }

  rtb_mag[2] = (real32_T)((real_T)i / 75.0);
  rtb_mag[3] = (real32_T)status;
  if (status == 0U) {
    boolean_T y;
    y = false;
    i = 0;
    while (i < 9) {
      if (rtb_RM3100read0x24_o1_0[i] != 0) {
        y = true;
        break;
      } else {
        i++;
      }
    }

    if (!y) {
      rtb_mag[3] = 255.0F;
    }
  }

  /* End of MATLAB Function: '<Root>/RM3100' */

  /* RateTransition: '<Root>/RT' */
  pcb_test_y_DW.RT_Buffer0[0] = rtb_mag[0];
  pcb_test_y_DW.RT_Buffer0[1] = rtb_mag[1];
  pcb_test_y_DW.RT_Buffer0[2] = rtb_mag[2];
  pcb_test_y_DW.RT_Buffer0[3] = rtb_mag[3];

  /* MATLABSystem: '<Root>/RM3100 start (0x00 = 0x70)' incorporates:
   *  Constant: '<Root>/start XYZ'
   */
  if (pcb_test_y_DW.obj_hb.TunablePropsChanged) {
    pcb_test_y_DW.obj_hb.TunablePropsChanged = false;
  }

  SwappedDataBytes[0] = 0U;
  SwappedDataBytes[1] = 112U;
  I2C_Controller_TransmitData_Polling(pcb_test_y_DW.obj_hb.MW_I2C_HANDLE, 33,
    &SwappedDataBytes[0], 2U, false, false, 5U);

  /* End of MATLABSystem: '<Root>/RM3100 start (0x00 = 0x70)' */
}

/* Model initialize function */
void pcb_test_y_initialize(void)
{
  /* SystemInitialize for MATLAB Function: '<Root>/Read_Sensors' */
  pcb_test_y_DW.zero = 2048.0;

  /* SystemInitialize for MATLAB Function: '<Root>/Report' */
  pcb_test_y_DW.hello = true;

  /* Start for MATLABSystem: '<S19>/Analog to Digital Converter' */
  pcb_test_y_DW.obj_p.isInitialized = 0;
  pcb_test_y_DW.obj_p.matlabCodegenIsDeleted = false;
  pcb_test_y_SystemCore_setup(&pcb_test_y_DW.obj_p);

  /* Start for MATLABSystem: '<S21>/Analog to Digital Converter' */
  pcb_test_y_DW.obj_c.isInitialized = 0;
  pcb_test_y_DW.obj_c.matlabCodegenIsDeleted = false;
  pcb_test_y_SystemCore_setup_l(&pcb_test_y_DW.obj_c);

  /* Start for MATLABSystem: '<Root>/LPUART1 Read' */
  pcb_test_y_DW.obj.isInitialized = 0;
  pcb_test_y_DW.obj.matlabCodegenIsDeleted = false;
  pcb_test_y_SystemCore_setup_l4(&pcb_test_y_DW.obj);

  /* Start for MATLABSystem: '<S39>/Digital Port Read' */
  pcb_test_y_DW.obj_b.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_b.isInitialized = 1;
  pcb_test_y_DW.obj_b.isSetupComplete = true;

  /* Start for MATLABSystem: '<S37>/Digital Port Read' */
  pcb_test_y_DW.obj_h1.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_h1.isInitialized = 1;
  pcb_test_y_DW.obj_h1.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/LPUART1 Write' */
  pcb_test_y_DW.obj_m.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_m.isSetupComplete = false;
  pcb_test_y_DW.obj_m.isInitialized = 1;
  pcb_test_y_UARTWrite_setupImpl(&pcb_test_y_DW.obj_m);
  pcb_test_y_DW.obj_m.isSetupComplete = true;

  /* Start for MATLABSystem: '<S29>/Digital Port Write' */
  pcb_test_y_DW.obj_d.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_d.isInitialized = 1;
  pcb_test_y_DW.obj_d.isSetupComplete = true;

  /* Start for MATLABSystem: '<S31>/Digital Port Write' */
  pcb_test_y_DW.obj_g.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_g.isInitialized = 1;
  pcb_test_y_DW.obj_g.isSetupComplete = true;

  /* Start for MATLABSystem: '<S33>/Digital Port Write' */
  pcb_test_y_DW.obj_j.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_j.isInitialized = 1;
  pcb_test_y_DW.obj_j.isSetupComplete = true;

  /* Start for MATLABSystem: '<S23>/Digital Port Write' */
  pcb_test_y_DW.obj_h.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_h.isInitialized = 1;
  pcb_test_y_DW.obj_h.isSetupComplete = true;

  /* Start for MATLABSystem: '<S25>/Digital Port Write' */
  pcb_test_y_DW.obj_j1.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_j1.isInitialized = 1;
  pcb_test_y_DW.obj_j1.isSetupComplete = true;

  /* Start for MATLABSystem: '<S27>/Digital Port Write' */
  pcb_test_y_DW.obj_ch.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_ch.isInitialized = 1;
  pcb_test_y_DW.obj_ch.isSetupComplete = true;

  /* Start for MATLABSystem: '<S35>/PWM Output' */
  pcb_test_y_DW.obj_f.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_f.isSetupComplete = false;
  pcb_test_y_DW.obj_f.isInitialized = 1;
  pcb_test_y_PWMOutput_setupImpl(&pcb_test_y_DW.obj_f);
  pcb_test_y_DW.obj_f.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/RM3100 read 0x24' */
  pcb_test_y_DW.obj_o.isInitialized = 0;
  pcb_test_y_DW.obj_o.matlabCodegenIsDeleted = false;
  pcb_test_y_SystemCore_setup_l4q(&pcb_test_y_DW.obj_o);

  /* Start for MATLABSystem: '<Root>/RM3100 start (0x00 = 0x70)' */
  pcb_test_y_DW.obj_hb.matlabCodegenIsDeleted = false;
  pcb_test_y_DW.obj_hb.isSetupComplete = false;
  pcb_test_y_DW.obj_hb.isInitialized = 1;
  pcb_test__I2CDrvBlock_setupImpl(&pcb_test_y_DW.obj_hb);
  pcb_test_y_DW.obj_hb.isSetupComplete = true;
  pcb_test_y_DW.obj_hb.TunablePropsChanged = false;
}

/* Model terminate function */
void pcb_test_y_terminate(void)
{
  /* Terminate for MATLABSystem: '<S19>/Analog to Digital Converter' */
  if (!pcb_test_y_DW.obj_p.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_p.matlabCodegenIsDeleted = true;
    if ((pcb_test_y_DW.obj_p.isInitialized == 1) &&
        pcb_test_y_DW.obj_p.isSetupComplete) {
      ADC_Handle_Deinit(pcb_test_y_DW.obj_p.ADCHandle, ADC_NORMAL_MODE, 0);
    }
  }

  /* End of Terminate for MATLABSystem: '<S19>/Analog to Digital Converter' */

  /* Terminate for MATLABSystem: '<S21>/Analog to Digital Converter' */
  if (!pcb_test_y_DW.obj_c.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_c.matlabCodegenIsDeleted = true;
    if ((pcb_test_y_DW.obj_c.isInitialized == 1) &&
        pcb_test_y_DW.obj_c.isSetupComplete) {
      ADC_Handle_Deinit(pcb_test_y_DW.obj_c.ADCHandle, ADC_NORMAL_MODE, 0);
    }
  }

  /* End of Terminate for MATLABSystem: '<S21>/Analog to Digital Converter' */

  /* Terminate for MATLABSystem: '<Root>/LPUART1 Read' */
  if (!pcb_test_y_DW.obj.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj.matlabCodegenIsDeleted = true;
    if ((pcb_test_y_DW.obj.isInitialized == 1) &&
        pcb_test_y_DW.obj.isSetupComplete) {
      MW_LPUART_DeInit(pcb_test_y_DW.obj.UARTHandle);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/LPUART1 Read' */

  /* Terminate for MATLABSystem: '<S39>/Digital Port Read' */
  if (!pcb_test_y_DW.obj_b.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_b.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S39>/Digital Port Read' */

  /* Terminate for MATLABSystem: '<S37>/Digital Port Read' */
  if (!pcb_test_y_DW.obj_h1.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_h1.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S37>/Digital Port Read' */

  /* Terminate for MATLABSystem: '<Root>/LPUART1 Write' */
  if (!pcb_test_y_DW.obj_m.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_m.matlabCodegenIsDeleted = true;
    if ((pcb_test_y_DW.obj_m.isInitialized == 1) &&
        pcb_test_y_DW.obj_m.isSetupComplete) {
      MW_LPUART_DeInit(pcb_test_y_DW.obj_m.UARTHandle);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/LPUART1 Write' */

  /* Terminate for MATLABSystem: '<S29>/Digital Port Write' */
  if (!pcb_test_y_DW.obj_d.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S29>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S31>/Digital Port Write' */
  if (!pcb_test_y_DW.obj_g.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_g.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S31>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S33>/Digital Port Write' */
  if (!pcb_test_y_DW.obj_j.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_j.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S33>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S23>/Digital Port Write' */
  if (!pcb_test_y_DW.obj_h.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_h.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S23>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S25>/Digital Port Write' */
  if (!pcb_test_y_DW.obj_j1.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_j1.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S25>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S27>/Digital Port Write' */
  if (!pcb_test_y_DW.obj_ch.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_ch.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S27>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S35>/PWM Output' */
  if (!pcb_test_y_DW.obj_f.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_f.matlabCodegenIsDeleted = true;
    if ((pcb_test_y_DW.obj_f.isInitialized == 1) &&
        pcb_test_y_DW.obj_f.isSetupComplete) {
      disableCounter(pcb_test_y_DW.obj_f.TimerHandle);
      disableTimerInterrupts(pcb_test_y_DW.obj_f.TimerHandle, 0);
      disableTimerChannel1(pcb_test_y_DW.obj_f.TimerHandle, ENABLE_CH);
      disableTimerChannel3(pcb_test_y_DW.obj_f.TimerHandle, ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<S35>/PWM Output' */

  /* Terminate for MATLABSystem: '<Root>/RM3100 read 0x24' */
  if (!pcb_test_y_DW.obj_o.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_o.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/RM3100 read 0x24' */

  /* Terminate for MATLABSystem: '<Root>/RM3100 start (0x00 = 0x70)' */
  if (!pcb_test_y_DW.obj_hb.matlabCodegenIsDeleted) {
    pcb_test_y_DW.obj_hb.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/RM3100 start (0x00 = 0x70)' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
