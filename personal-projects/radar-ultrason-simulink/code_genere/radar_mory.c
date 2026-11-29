/*
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * File: radar_mory.c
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

#include "radar_mory.h"
#include "main.h"
#include "mw_stm32_utils.h"
#include "radar_mory_types.h"
#include "rtwtypes.h"
#include "stm_timer_ll.h"
#include "radar_mory_private.h"

/* Block states (default storage) */
DW_radar_mory_T radar_mory_DW;

/* Real-time model */
static RT_MODEL_radar_mory_T radar_mory_M_;
RT_MODEL_radar_mory_T *const radar_mory_M = &radar_mory_M_;

/* Forward declaration for local functions */
static void radar_mory_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_ra_T *obj);
static void radar_mory_SystemCore_setup(stm32cube_blocks_TimerCapture_T *obj);
static void radar_mory_UARTWrite_setupImpl(stm32cube_blocks_UARTWrite_ra_T *obj);
static void radar_mor_PWMOutput_setupImpl_i(stm32cube_blocks_PWMOutput_ra_T *obj);
static void radar_mory_SystemCore_setup_i(stm32cube_blocks_TimerCapture_T *obj);
real_T look1_iu8td_binlcpw(uint8_T u0, const uint8_T bp0[], const real_T table[],
  uint32_T maxIndex)
{
  real_T frac;
  real_T yL_0d0;
  uint32_T iLeft;

  /* Column-major Lookup 1-D
     Search method: 'binary'
     Use previous index: 'off'
     Interpolation method: 'Linear point-slope'
     Extrapolation method: 'Clip'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  /* Prelookup - Index and Fraction
     Index Search method: 'binary'
     Extrapolation method: 'Clip'
     Use previous index: 'off'
     Use last breakpoint for index at or above upper limit: 'off'
     Remove protection against out-of-range input in generated code: 'off'
   */
  if (u0 <= bp0[0U]) {
    iLeft = 0U;
    frac = 0.0;
  } else if (u0 < bp0[maxIndex]) {
    uint32_T bpIdx;
    uint32_T iRght;

    /* Binary Search */
    bpIdx = maxIndex >> 1U;
    iLeft = 0U;
    iRght = maxIndex;
    while (iRght - iLeft > 1U) {
      if (u0 < bp0[bpIdx]) {
        iRght = bpIdx;
      } else {
        iLeft = bpIdx;
      }

      bpIdx = (iRght + iLeft) >> 1U;
    }

    uint8_T bpLeftVar;
    bpLeftVar = bp0[iLeft];
    frac = (real_T)(uint8_T)(u0 - bpLeftVar) / (real_T)(uint8_T)(bp0[iLeft + 1U]
      - bpLeftVar);
  } else {
    iLeft = maxIndex - 1U;
    frac = 1.0;
  }

  /* Column-major Interpolation 1-D
     Interpolation method: 'Linear point-slope'
     Use last breakpoint for index at or above upper limit: 'off'
     Overflow mode: 'portable wrapping'
   */
  yL_0d0 = table[iLeft];
  return (table[iLeft + 1U] - yL_0d0) * frac + yL_0d0;
}

static void radar_mory_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_ra_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;

  /* Start for MATLABSystem: '<Root>/Servo TIM3 CH2' */
  b.PeripheralPtr = TIM3;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<Root>/Servo TIM3 CH2' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel2(obj->TimerHandle, ENABLE_CH);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<Root>/Servo TIM3 CH2' */
    enableCounter(obj->TimerHandle, false);
  }
}

static void radar_mory_SystemCore_setup(stm32cube_blocks_TimerCapture_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;
  obj->isSetupComplete = false;

  /* Start for MATLABSystem: '<Root>/Echo TIM4 CH2' */
  obj->isInitialized = 1;
  b.PeripheralPtr = TIM4;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<Root>/Echo TIM4 CH2' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel2(obj->TimerHandle, ENABLE_CH);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<Root>/Echo TIM4 CH2' */
    enableCounter(obj->TimerHandle, false);
  }

  obj->isSetupComplete = true;
}

static void radar_mory_UARTWrite_setupImpl(stm32cube_blocks_UARTWrite_ra_T *obj)
{
  UART_Type_T b;

  /* Start for MATLABSystem: '<Root>/Envoi PC USART2' */
  b.enableRxOrTx = 2U;
  b.mode = UART_TX_POLLING_MODE;
  b.peripheralPtr = USART2;

  /* Start for MATLABSystem: '<Root>/Envoi PC USART2' */
  b.txdmaPeripheralPtr = NULL;
  b.txdmastream = 0;
  b.buffer.txBufferPtr = NULL;
  obj->UARTHandle = MW_UART_Initialize(&b);
}

static void radar_mor_PWMOutput_setupImpl_i(stm32cube_blocks_PWMOutput_ra_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;

  /* Start for MATLABSystem: '<Root>/Trigger TIM1 CH1' */
  b.PeripheralPtr = TIM1;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<Root>/Trigger TIM1 CH1' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel1(obj->TimerHandle, ENABLE_CH);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<Root>/Trigger TIM1 CH1' */
    enableCounter(obj->TimerHandle, false);
  }
}

static void radar_mory_SystemCore_setup_i(stm32cube_blocks_TimerCapture_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;
  obj->isSetupComplete = false;

  /* Start for MATLABSystem: '<Root>/Periode TIM4 CH1' */
  obj->isInitialized = 1;
  b.PeripheralPtr = TIM4;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<Root>/Periode TIM4 CH1' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel1(obj->TimerHandle, ENABLE_CH);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<Root>/Periode TIM4 CH1' */
    enableCounter(obj->TimerHandle, false);
  }

  obj->isSetupComplete = true;
}

/* Model step function */
void radar_mory_step(void)
{
  GPIO_TypeDef * portNameLoc;
  uint32_T shiftVal;
  real_T rtb_ua254cm;
  uint32_T length;
  uint32_T pinMask;
  uint16_T channelCounts;
  uint8_T uartWriteData[3];
  uint8_T rtb_Output;
  boolean_T rtb_ET;

  /* UnitDelay: '<S1>/Output' */
  rtb_Output = radar_mory_DW.Output_DSTATE;

  /* Switch: '<S5>/FixPt Switch' incorporates:
   *  Constant: '<S4>/FixPt Constant'
   *  Constant: '<S5>/Constant'
   *  Sum: '<S4>/FixPt Sum1'
   *  UnitDelay: '<S1>/Output'
   */
  if ((uint8_T)(radar_mory_DW.Output_DSTATE + 1) > 149) {
    radar_mory_DW.Output_DSTATE = 0U;
  } else {
    radar_mory_DW.Output_DSTATE++;
  }

  /* End of Switch: '<S5>/FixPt Switch' */

  /* Lookup_n-D: '<Root>/Angle balayage' incorporates:
   *  UnitDelay: '<S1>/Output'
   */
  rtb_ua254cm = look1_iu8td_binlcpw(rtb_Output,
    radar_mory_ConstP.Anglebalayage_bp01Data,
    radar_mory_ConstP.Anglebalayage_tableData, 2U);

  /* DataTypeConversion: '<Root>/angle en octet' incorporates:
   *  MATLABSystem: '<Root>/Envoi PC USART2'
   */
  if (rtb_ua254cm < 256.0) {
    if (rtb_ua254cm >= 0.0) {
      uartWriteData[1] = (uint8_T)rtb_ua254cm;
    } else {
      uartWriteData[1] = 0U;
    }
  } else {
    uartWriteData[1] = MAX_uint8_T;
  }

  /* End of DataTypeConversion: '<Root>/angle en octet' */

  /* MATLABSystem: '<Root>/Servo TIM3 CH2' incorporates:
   *  Bias: '<Root>/+3 pourcent'
   *  Gain: '<Root>/deg vers pourcent'
   */
  setDutyCycleInPercentageChannel2(radar_mory_DW.obj_jv.TimerHandle, 0.05 *
    rtb_ua254cm + 3.0);

  /* MATLABSystem: '<Root>/Echo TIM4 CH2' */
  getCCR2RegisterValuePollingMode(radar_mory_DW.obj_j.TimerHandle,
    &channelCounts, &length);

  /* Gain: '<Root>/us vers cm' incorporates:
   *  DataTypeConversion: '<Root>/en double'
   *  MATLABSystem: '<Root>/Echo TIM4 CH2'
   */
  rtb_ua254cm = 0.017241379310344827 * (real_T)channelCounts;

  /* Logic: '<Root>/ET' incorporates:
   *  Constant: '<S2>/Constant'
   *  Constant: '<S3>/Constant'
   *  RelationalOperator: '<S2>/Compare'
   *  RelationalOperator: '<S3>/Compare'
   */
  rtb_ET = ((rtb_ua254cm > 0.0) && (rtb_ua254cm < 40.0));

  /* MATLABSystem: '<Root>/Buzzer PB10' */
  portNameLoc = GPIOB;
  shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_ET) {
    length = 1024U;
  } else {
    length = 0U;
  }

  length = mw_shift(length, shiftVal);
  pinMask = mw_shift(1024U, shiftVal);
  LL_GPIO_SetOutputPin(portNameLoc, length);
  LL_GPIO_ResetOutputPin(portNameLoc, ~length & pinMask);

  /* End of MATLABSystem: '<Root>/Buzzer PB10' */

  /* MATLABSystem: '<Root>/LED PA5' */
  portNameLoc = GPIOA;
  shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_ET) {
    length = 32U;
  } else {
    length = 0U;
  }

  length = mw_shift(length, shiftVal);
  pinMask = mw_shift(32U, shiftVal);
  LL_GPIO_SetOutputPin(portNameLoc, length);
  LL_GPIO_ResetOutputPin(portNameLoc, ~length & pinMask);

  /* End of MATLABSystem: '<Root>/LED PA5' */

  /* Saturate: '<Root>/0 a 254 cm' */
  if (rtb_ua254cm > 254.0) {
    /* DataTypeConversion: '<Root>/distance en octet' incorporates:
     *  MATLABSystem: '<Root>/Envoi PC USART2'
     */
    uartWriteData[2] = 254U;
  } else {
    /* DataTypeConversion: '<Root>/distance en octet' incorporates:
     *  MATLABSystem: '<Root>/Envoi PC USART2'
     */
    uartWriteData[2] = (uint8_T)rtb_ua254cm;
  }

  /* End of Saturate: '<Root>/0 a 254 cm' */

  /* Constant: '<Root>/Debut trame 255' incorporates:
   *  MATLABSystem: '<Root>/Envoi PC USART2'
   */
  uartWriteData[0] = MAX_uint8_T;

  /* MATLABSystem: '<Root>/Envoi PC USART2' */
  MW_UART_TransmitUsingPolling(radar_mory_DW.obj_o.UARTHandle, &uartWriteData[0],
    3U, 10U, &length);

  /* MATLABSystem: '<Root>/Trigger TIM1 CH1' incorporates:
   *  Constant: '<Root>/10 us'
   *  Constant: '<Root>/Sortie ON'
   */
  length = checkFrequencyAndDutyCycleLimits(radar_mory_DW.obj_ib.TimerHandle,
    10U);
  setDutyCycleChannel1(radar_mory_DW.obj_ib.TimerHandle, length);
  setMOEBitAccToInput(radar_mory_DW.obj_ib.TimerHandle, true);

  /* MATLABSystem: '<Root>/Periode TIM4 CH1' */
  getCCR1RegisterValuePollingMode(radar_mory_DW.obj_i.TimerHandle,
    &channelCounts, &length);
}

/* Model initialize function */
void radar_mory_initialize(void)
{
  /* Start for MATLABSystem: '<Root>/Servo TIM3 CH2' */
  radar_mory_DW.obj_jv.matlabCodegenIsDeleted = false;
  radar_mory_DW.obj_jv.isSetupComplete = false;
  radar_mory_DW.obj_jv.isInitialized = 1;
  radar_mory_PWMOutput_setupImpl(&radar_mory_DW.obj_jv);
  radar_mory_DW.obj_jv.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Echo TIM4 CH2' */
  radar_mory_DW.obj_j.isInitialized = 0;
  radar_mory_DW.obj_j.matlabCodegenIsDeleted = false;
  radar_mory_SystemCore_setup(&radar_mory_DW.obj_j);

  /* Start for MATLABSystem: '<Root>/Buzzer PB10' */
  radar_mory_DW.obj_l.matlabCodegenIsDeleted = false;
  radar_mory_DW.obj_l.isInitialized = 1;
  radar_mory_DW.obj_l.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/LED PA5' */
  radar_mory_DW.obj.matlabCodegenIsDeleted = false;
  radar_mory_DW.obj.isInitialized = 1;
  radar_mory_DW.obj.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Envoi PC USART2' */
  radar_mory_DW.obj_o.matlabCodegenIsDeleted = false;
  radar_mory_DW.obj_o.isSetupComplete = false;
  radar_mory_DW.obj_o.isInitialized = 1;
  radar_mory_UARTWrite_setupImpl(&radar_mory_DW.obj_o);
  radar_mory_DW.obj_o.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Trigger TIM1 CH1' */
  radar_mory_DW.obj_ib.matlabCodegenIsDeleted = false;
  radar_mory_DW.obj_ib.isSetupComplete = false;
  radar_mory_DW.obj_ib.isInitialized = 1;
  radar_mor_PWMOutput_setupImpl_i(&radar_mory_DW.obj_ib);
  radar_mory_DW.obj_ib.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/Periode TIM4 CH1' */
  radar_mory_DW.obj_i.isInitialized = 0;
  radar_mory_DW.obj_i.matlabCodegenIsDeleted = false;
  radar_mory_SystemCore_setup_i(&radar_mory_DW.obj_i);
}

/* Model terminate function */
void radar_mory_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/Servo TIM3 CH2' */
  if (!radar_mory_DW.obj_jv.matlabCodegenIsDeleted) {
    radar_mory_DW.obj_jv.matlabCodegenIsDeleted = true;
    if ((radar_mory_DW.obj_jv.isInitialized == 1) &&
        radar_mory_DW.obj_jv.isSetupComplete) {
      disableCounter(radar_mory_DW.obj_jv.TimerHandle);
      disableTimerInterrupts(radar_mory_DW.obj_jv.TimerHandle, 0);
      disableTimerChannel2(radar_mory_DW.obj_jv.TimerHandle, ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Servo TIM3 CH2' */

  /* Terminate for MATLABSystem: '<Root>/Echo TIM4 CH2' */
  if (!radar_mory_DW.obj_j.matlabCodegenIsDeleted) {
    radar_mory_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((radar_mory_DW.obj_j.isInitialized == 1) &&
        radar_mory_DW.obj_j.isSetupComplete) {
      disableCounter(radar_mory_DW.obj_j.TimerHandle);
      disableTimerInterrupts(radar_mory_DW.obj_j.TimerHandle, 0);
      disableTimerChannel2(radar_mory_DW.obj_j.TimerHandle, ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Echo TIM4 CH2' */

  /* Terminate for MATLABSystem: '<Root>/Buzzer PB10' */
  if (!radar_mory_DW.obj_l.matlabCodegenIsDeleted) {
    radar_mory_DW.obj_l.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Buzzer PB10' */

  /* Terminate for MATLABSystem: '<Root>/LED PA5' */
  if (!radar_mory_DW.obj.matlabCodegenIsDeleted) {
    radar_mory_DW.obj.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/LED PA5' */

  /* Terminate for MATLABSystem: '<Root>/Envoi PC USART2' */
  if (!radar_mory_DW.obj_o.matlabCodegenIsDeleted) {
    radar_mory_DW.obj_o.matlabCodegenIsDeleted = true;
    if ((radar_mory_DW.obj_o.isInitialized == 1) &&
        radar_mory_DW.obj_o.isSetupComplete) {
      MW_UART_DeInit(radar_mory_DW.obj_o.UARTHandle);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Envoi PC USART2' */

  /* Terminate for MATLABSystem: '<Root>/Trigger TIM1 CH1' */
  if (!radar_mory_DW.obj_ib.matlabCodegenIsDeleted) {
    radar_mory_DW.obj_ib.matlabCodegenIsDeleted = true;
    if ((radar_mory_DW.obj_ib.isInitialized == 1) &&
        radar_mory_DW.obj_ib.isSetupComplete) {
      disableCounter(radar_mory_DW.obj_ib.TimerHandle);
      disableTimerInterrupts(radar_mory_DW.obj_ib.TimerHandle, 0);
      disableTimerChannel1(radar_mory_DW.obj_ib.TimerHandle, ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Trigger TIM1 CH1' */

  /* Terminate for MATLABSystem: '<Root>/Periode TIM4 CH1' */
  if (!radar_mory_DW.obj_i.matlabCodegenIsDeleted) {
    radar_mory_DW.obj_i.matlabCodegenIsDeleted = true;
    if ((radar_mory_DW.obj_i.isInitialized == 1) &&
        radar_mory_DW.obj_i.isSetupComplete) {
      disableCounter(radar_mory_DW.obj_i.TimerHandle);
      disableTimerInterrupts(radar_mory_DW.obj_i.TimerHandle, 0);
      disableTimerChannel1(radar_mory_DW.obj_i.TimerHandle, ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Periode TIM4 CH1' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
