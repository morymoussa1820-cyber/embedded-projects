/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: radar_mory.h
 *
 * Code generated for Simulink model 'radar_mory'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 26.1 (R2026a) 20-Nov-2025
 * C/C++ source code generated on : Sun Nov 29 14:41:20 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef radar_mory_h_
#define radar_mory_h_
#ifndef radar_mory_COMMON_INCLUDES_
#define radar_mory_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#include "stm_uart.h"
#endif                                 /* radar_mory_COMMON_INCLUDES_ */

#include "radar_mory_types.h"
#include <stddef.h>
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Block states (default storage) for system '<Root>' */
typedef struct {
  stm32cube_blocks_DigitalPortW_T obj; /* '<Root>/LED PA5' */
  stm32cube_blocks_DigitalPortW_T obj_l;/* '<Root>/Buzzer PB10' */
  stm32cube_blocks_TimerCapture_T obj_i;/* '<Root>/Periode TIM4 CH1' */
  stm32cube_blocks_TimerCapture_T obj_j;/* '<Root>/Echo TIM4 CH2' */
  stm32cube_blocks_UARTWrite_ra_T obj_o;/* '<Root>/Envoi PC USART2' */
  stm32cube_blocks_PWMOutput_ra_T obj_ib;/* '<Root>/Trigger TIM1 CH1' */
  stm32cube_blocks_PWMOutput_ra_T obj_jv;/* '<Root>/Servo TIM3 CH2' */
  uint8_T Output_DSTATE;               /* '<S1>/Output' */
} DW_radar_mory_T;

/* Constant parameters (default storage) */
typedef struct {
  /* Expression: [15 165 15]
   * Referenced by: '<Root>/Angle balayage'
   */
  real_T Anglebalayage_tableData[3];

  /* Computed Parameter: Anglebalayage_bp01Data
   * Referenced by: '<Root>/Angle balayage'
   */
  uint8_T Anglebalayage_bp01Data[3];
} ConstP_radar_mory_T;

/* Real-time Model Data Structure */
struct tag_RTM_radar_mory_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
extern DW_radar_mory_T radar_mory_DW;

/* Constant parameters (default storage) */
extern const ConstP_radar_mory_T radar_mory_ConstP;

/* Model entry point functions */
extern void radar_mory_initialize(void);
extern void radar_mory_step(void);
extern void radar_mory_terminate(void);

/* Real-time Model object */
extern RT_MODEL_radar_mory_T *const radar_mory_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S1>/Data Type Propagation' : Unused code path elimination
 * Block '<S4>/FixPt Data Type Duplicate' : Unused code path elimination
 * Block '<S5>/FixPt Data Type Duplicate1' : Unused code path elimination
 */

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
 * '<Root>' : 'radar_mory'
 * '<S1>'   : 'radar_mory/Compteur'
 * '<S2>'   : 'radar_mory/moins de 40 cm'
 * '<S3>'   : 'radar_mory/plus de 0 cm'
 * '<S4>'   : 'radar_mory/Compteur/Increment Real World'
 * '<S5>'   : 'radar_mory/Compteur/Wrap To Zero'
 */
#endif                                 /* radar_mory_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
