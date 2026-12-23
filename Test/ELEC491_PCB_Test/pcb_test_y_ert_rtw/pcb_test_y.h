/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: pcb_test_y.h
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

#ifndef pcb_test_y_h_
#define pcb_test_y_h_
#ifndef pcb_test_y_COMMON_INCLUDES_
#define pcb_test_y_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rt_nonfinite.h"
#include "math.h"
#include "stm_lpuart.h"
#endif                                 /* pcb_test_y_COMMON_INCLUDES_ */

#include "pcb_test_y_types.h"
#include "rtGetInf.h"
#include "rtGetNaN.h"
#include <stddef.h>
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
#define rtmStepTask(rtm, idx)          ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmTaskCounter
#define rtmTaskCounter(rtm, idx)       ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

/* Block signals and states (default storage) for system '<Root>' */
typedef struct {
  GPIO_TypeDef * portNameLoc;
  uint32_T shiftVal;
  stm32cube_blocks_UARTRead_pcb_T obj; /* '<Root>/LPUART1 Read' */
  stm32cube_blocks_UARTWrite_pc_T obj_m;/* '<Root>/LPUART1 Write' */
  stm32cube_blocks_I2CControl_l_T obj_hb;/* '<Root>/RM3100 start (0x00 = 0x70)' */
  stm32cube_blocks_I2CControlle_T obj_o;/* '<Root>/RM3100 read 0x24' */
  stm32cube_blocks_AnalogInput__T obj_c;/* '<S21>/Analog to Digital Converter' */
  stm32cube_blocks_AnalogInput__T obj_p;/* '<S19>/Analog to Digital Converter' */
  stm32cube_blocks_PWMOutput_pc_T obj_f;/* '<S35>/PWM Output' */
  stm32cube_blocks_DigitalPortR_T obj_b;/* '<S39>/Digital Port Read' */
  stm32cube_blocks_DigitalPortR_T obj_h1;/* '<S37>/Digital Port Read' */
  stm32cube_blocks_DigitalPortW_T obj_j;/* '<S33>/Digital Port Write' */
  stm32cube_blocks_DigitalPortW_T obj_g;/* '<S31>/Digital Port Write' */
  stm32cube_blocks_DigitalPortW_T obj_d;/* '<S29>/Digital Port Write' */
  stm32cube_blocks_DigitalPortW_T obj_ch;/* '<S27>/Digital Port Write' */
  stm32cube_blocks_DigitalPortW_T obj_j1;/* '<S25>/Digital Port Write' */
  stm32cube_blocks_DigitalPortW_T obj_h;/* '<S23>/Digital Port Write' */
  real_T bad[4];                       /* '<Root>/Test_Control' */
  real_T phase;                        /* '<Root>/Test_Control' */
  real_T t;                            /* '<Root>/Test_Control' */
  real_T trip;                         /* '<Root>/Test_Control' */
  real_T dset;                         /* '<Root>/Test_Control' */
  real_T duty;                         /* '<Root>/Test_Control' */
  real_T mode;                         /* '<Root>/Test_Control' */
  real_T iset;                         /* '<Root>/Test_Control' */
  real_T iref;                         /* '<Root>/Test_Control' */
  real_T integ;                        /* '<Root>/Test_Control' */
  real_T panel;                        /* '<Root>/Test_Control' */
  real_T quiet;                        /* '<Root>/Test_Control' */
  real_T beep;                         /* '<Root>/Test_Control' */
  real_T cnt;                          /* '<Root>/Test_Command' */
  real_T tick;                         /* '<Root>/Report' */
  real_T gap;                          /* '<Root>/Report' */
  real_T total;                        /* '<Root>/Read_Sensors' */
  real_T n;                            /* '<Root>/Read_Sensors' */
  real_T zero;                         /* '<Root>/Read_Sensors' */
  real_T T;
  real_T b_T;
  real_T x;
  real_T scale;
  real_T digits;
  real_T d;
  real_T s;
  real_T r;
  real_T d_m;
  real_T q;
  real_T d_c;
  real_T d_tmp;
  real_T d1;
  real_T d2;
  real_T q_k;
  real_T d_cx;
  real_T q_b;
  real_T d_p;
  real_T d_n;
  real_T b_n;
  real32_T RT_a[4];                    /* '<Root>/RT' */
  real32_T RT_Buffer0[4];              /* '<Root>/RT' */
  int32_T i;
  uint16_T rtb_AnalogtoDigitalConverter__c[4];
  uint16_T rtb_AnalogtoDigitalConverter_f[2];
  uint8_T buf[16];                     /* '<Root>/Test_Command' */
  uint8_T bytes[96];                   /* '<Root>/Report' */
  uint8_T rtb_LPUART1Read_o1_g[32];
  uint8_T pend;                        /* '<Root>/Report' */
  boolean_T want[2];                   /* '<Root>/Report' */
  boolean_T fanOn;                     /* '<Root>/Test_Control' */
  boolean_T hello;                     /* '<Root>/Report' */
} DW_pcb_test_y_T;

/* Real-time Model Data Structure */
struct tag_RTM_pcb_test_y_T {
  const char_T * volatile errorStatus;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    struct {
      uint8_T TID[2];
    } TaskCounters;

    struct {
      boolean_T TID0_1;
    } RateInteraction;
  } Timing;
};

/* Block signals and states (default storage) */
extern DW_pcb_test_y_T pcb_test_y_DW;

/* External function called from main */
extern void pcb_test_y_SetEventsForThisBaseStep(boolean_T *eventFlags);

/* Model entry point functions */
extern void pcb_test_y_initialize(void);
extern void pcb_test_y_step0(void);    /* Sample time: [0.001s, 0.0s] */
extern void pcb_test_y_step1(void);    /* Sample time: [0.1s, 0.0s] */
extern void pcb_test_y_terminate(void);

/* Real-time Model object */
extern RT_MODEL_pcb_test_y_T *const pcb_test_y_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'pcb_test_y'
 * '<S1>'   : 'pcb_test_y/ADC2: I PA4, coil NTC PC1, (PC5), IPROPI PB2'
 * '<S2>'   : 'pcb_test_y/ADC3: driver NTC PB13, (PB1)'
 * '<S3>'   : 'pcb_test_y/Buzzer PA12'
 * '<S4>'   : 'pcb_test_y/DRV_EN_Y PC11'
 * '<S5>'   : 'pcb_test_y/Fan PB6'
 * '<S6>'   : 'pcb_test_y/LED green PC8'
 * '<S7>'   : 'pcb_test_y/LED red PB9'
 * '<S8>'   : 'pcb_test_y/LED yellow PC9'
 * '<S9>'   : 'pcb_test_y/PWM Y: TIM1 CH1 PA8 (IN1), CH3 PA10 (IN2)'
 * '<S10>'  : 'pcb_test_y/RM3100'
 * '<S11>'  : 'pcb_test_y/Read_Sensors'
 * '<S12>'  : 'pcb_test_y/Report'
 * '<S13>'  : 'pcb_test_y/Stop switch PB5 (1 = closed)'
 * '<S14>'  : 'pcb_test_y/Test_Command'
 * '<S15>'  : 'pcb_test_y/Test_Control'
 * '<S16>'  : 'pcb_test_y/Watchdog'
 * '<S17>'  : 'pcb_test_y/nFAULT_Y PB15 (0 = fault)'
 * '<S18>'  : 'pcb_test_y/ADC2: I PA4, coil NTC PC1, (PC5), IPROPI PB2/ECSoC'
 * '<S19>'  : 'pcb_test_y/ADC2: I PA4, coil NTC PC1, (PC5), IPROPI PB2/ECSoC/ECSimCodegen'
 * '<S20>'  : 'pcb_test_y/ADC3: driver NTC PB13, (PB1)/ECSoC'
 * '<S21>'  : 'pcb_test_y/ADC3: driver NTC PB13, (PB1)/ECSoC/ECSimCodegen'
 * '<S22>'  : 'pcb_test_y/Buzzer PA12/ECSoC'
 * '<S23>'  : 'pcb_test_y/Buzzer PA12/ECSoC/ECSimCodegen'
 * '<S24>'  : 'pcb_test_y/DRV_EN_Y PC11/ECSoC'
 * '<S25>'  : 'pcb_test_y/DRV_EN_Y PC11/ECSoC/ECSimCodegen'
 * '<S26>'  : 'pcb_test_y/Fan PB6/ECSoC'
 * '<S27>'  : 'pcb_test_y/Fan PB6/ECSoC/ECSimCodegen'
 * '<S28>'  : 'pcb_test_y/LED green PC8/ECSoC'
 * '<S29>'  : 'pcb_test_y/LED green PC8/ECSoC/ECSimCodegen'
 * '<S30>'  : 'pcb_test_y/LED red PB9/ECSoC'
 * '<S31>'  : 'pcb_test_y/LED red PB9/ECSoC/ECSimCodegen'
 * '<S32>'  : 'pcb_test_y/LED yellow PC9/ECSoC'
 * '<S33>'  : 'pcb_test_y/LED yellow PC9/ECSoC/ECSimCodegen'
 * '<S34>'  : 'pcb_test_y/PWM Y: TIM1 CH1 PA8 (IN1), CH3 PA10 (IN2)/ECSoC'
 * '<S35>'  : 'pcb_test_y/PWM Y: TIM1 CH1 PA8 (IN1), CH3 PA10 (IN2)/ECSoC/ECSimCodegen'
 * '<S36>'  : 'pcb_test_y/Stop switch PB5 (1 = closed)/ECSoC'
 * '<S37>'  : 'pcb_test_y/Stop switch PB5 (1 = closed)/ECSoC/ECSimCodegen'
 * '<S38>'  : 'pcb_test_y/nFAULT_Y PB15 (0 = fault)/ECSoC'
 * '<S39>'  : 'pcb_test_y/nFAULT_Y PB15 (0 = fault)/ECSoC/ECSimCodegen'
 */
#endif                                 /* pcb_test_y_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
