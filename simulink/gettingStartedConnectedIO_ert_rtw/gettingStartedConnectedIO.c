/*
 * File: gettingStartedConnectedIO.c
 *
 * Code generated for Simulink model 'gettingStartedConnectedIO'.
 *
 * Model version                  : 3.0
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sun Mar 15 15:13:50 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: ARM Compatible->ARM Cortex-M
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "gettingStartedConnectedIO.h"
#include "gettingStartedConnectedIO_types.h"
#include "rtwtypes.h"
#include "stm_adc_ll.h"
#include "stm_timer_ll.h"

/* Block states (default storage) */
DW_gettingStartedConnectedIO_T gettingStartedConnectedIO_DW;

/* Real-time model */
static RT_MODEL_gettingStartedConnec_T gettingStartedConnectedIO_M_;
RT_MODEL_gettingStartedConnec_T *const gettingStartedConnectedIO_M =
  &gettingStartedConnectedIO_M_;

/* Forward declaration for local functions */
static void gettingStarted_SystemCore_setup(stm32cube_blocks_AnalogInput__T *obj);
static void gettingStar_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_ge_T *obj);
static void rate_monotonic_scheduler(void);

/*
 * Set which subrates need to run this base step (base rate always runs).
 * This function must be called prior to calling the model step function
 * in order to remember which rates need to run this base step.  The
 * buffering of events allows for overlapping preemption.
 */
void gettingStartedConnectedIO_SetEventsForThisBaseStep(boolean_T *eventFlags)
{
  /* Task runs when its counter is zero, computed via rtmStepTask macro */
  eventFlags[1] = ((boolean_T)rtmStepTask(gettingStartedConnectedIO_M, 1));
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
  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (gettingStartedConnectedIO_M->Timing.TaskCounters.TID[1])++;
  if ((gettingStartedConnectedIO_M->Timing.TaskCounters.TID[1]) > 9) {/* Sample time: [1.0s, 0.0s] */
    gettingStartedConnectedIO_M->Timing.TaskCounters.TID[1] = 0;
  }
}

static void gettingStarted_SystemCore_setup(stm32cube_blocks_AnalogInput__T *obj)
{
  ADC_Type_T adcStructLoc;
  obj->isSetupComplete = false;

  /* Start for MATLABSystem: '<S6>/Analog to Digital Converter' */
  obj->isInitialized = 1;
  adcStructLoc.InternalBufferPtr = (void*)(&obj->ADCInternalBuffer[0]);
  adcStructLoc.InjectedNoOfConversion = 0U;
  adcStructLoc.peripheralPtr = ADC1;
  adcStructLoc.dmaPeripheralPtr = DMA2;
  adcStructLoc.dmastream = LL_DMA_STREAM_0;
  adcStructLoc.DataTransferMode = ADC_DR_TRANSFER;
  adcStructLoc.DmaTransferMode = ADC_DMA_TRANSFER_LIMITED;
  adcStructLoc.InternalBufferSize = 3U;
  adcStructLoc.RegularNoOfConversion = 3U;
  obj->ADCHandle = ADC_Handle_Init(&adcStructLoc, ADC_DMA_INTERRUPT_MODE, 1,
    ADC_TRIGGER_AND_READ, LL_ADC_REG_SEQ_SCAN_ENABLE_3RANKS);
  enableADC(obj->ADCHandle);
  startADCConversionForExternalTrigger(obj->ADCHandle, 1);
  obj->isSetupComplete = true;
  obj->TunablePropsChanged = false;
}

static void gettingStar_PWMOutput_setupImpl(stm32cube_blocks_PWMOutput_ge_T *obj)
{
  TIM_Type_T b;
  boolean_T isSlaveModeTriggerEnabled;

  /* Start for MATLABSystem: '<S12>/PWM Output' */
  b.PeripheralPtr = TIM1;
  b.isCenterAlignedMode = false;

  /* Start for MATLABSystem: '<S12>/PWM Output' */
  b.repetitionCounter = 0U;
  obj->TimerHandle = Timer_Handle_Init(&b);
  enableTimerInterrupts(obj->TimerHandle, 0);
  enableTimerChannel3(obj->TimerHandle, ENABLE_CH);
  isSlaveModeTriggerEnabled = isSlaveTriggerModeEnabled(obj->TimerHandle);
  if (!isSlaveModeTriggerEnabled) {
    /* Start for MATLABSystem: '<S12>/PWM Output' */
    enableCounter(obj->TimerHandle, false);
  }
}

/* Model step function for TID0 */
void gettingStartedConnectedIO_step0(void) /* Sample time: [0.1s, 0.0s] */
{
  GPIO_TypeDef * portNameLoc;
  uint32_T shiftVal;
  int32_T rtb_usecondON1secondOFF;
  uint32_T pinMask;
  uint32_T pinWriteLoc;
  uint16_T tmp[3];

  {                                    /* Sample time: [0.1s, 0.0s] */
    rate_monotonic_scheduler();
  }

  /* MATLABSystem: '<S6>/Analog to Digital Converter' */
  if (gettingStartedConnectedIO_DW.obj.TunablePropsChanged) {
    gettingStartedConnectedIO_DW.obj.TunablePropsChanged = false;
  }

  regularReadADCDMA(gettingStartedConnectedIO_DW.obj.ADCHandle,
                    ADC_TRIGGER_AND_READ, &tmp[0]);

  /* End of MATLABSystem: '<S6>/Analog to Digital Converter' */

  /* DiscretePulseGenerator: '<Root>/1 second ON   1 second OFF' */
  rtb_usecondON1secondOFF = ((gettingStartedConnectedIO_DW.clockTickCounter < 10)
    && (gettingStartedConnectedIO_DW.clockTickCounter >= 0));
  if (gettingStartedConnectedIO_DW.clockTickCounter >= 19) {
    gettingStartedConnectedIO_DW.clockTickCounter = 0;
  } else {
    gettingStartedConnectedIO_DW.clockTickCounter++;
  }

  /* End of DiscretePulseGenerator: '<Root>/1 second ON   1 second OFF' */

  /* MATLABSystem: '<S8>/Digital Port Write' */
  portNameLoc = GPIOC;
  shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_usecondON1secondOFF != 0) {
    pinWriteLoc = 8192U;
  } else {
    pinWriteLoc = 0U;
  }

  pinWriteLoc = mw_shift(pinWriteLoc, shiftVal);
  pinMask = mw_shift(8192U, shiftVal);
  LL_GPIO_SetOutputPin(portNameLoc, pinWriteLoc);
  LL_GPIO_ResetOutputPin(portNameLoc, ~pinWriteLoc & pinMask);

  /* End of MATLABSystem: '<S8>/Digital Port Write' */

  /* MATLABSystem: '<S10>/Digital Port Write' incorporates:
   *  Logic: '<Root>/Logical Operator'
   */
  portNameLoc = GPIOC;
  shiftVal = MW_GPIO_BIT_SHIFT;
  if (rtb_usecondON1secondOFF == 0) {
    pinWriteLoc = 2U;
  } else {
    pinWriteLoc = 0U;
  }

  pinWriteLoc = mw_shift(pinWriteLoc, shiftVal);
  pinMask = mw_shift(2U, shiftVal);
  LL_GPIO_SetOutputPin(portNameLoc, pinWriteLoc);
  LL_GPIO_ResetOutputPin(portNameLoc, ~pinWriteLoc & pinMask);

  /* End of MATLABSystem: '<S10>/Digital Port Write' */
}

/* Model step function for TID1 */
void gettingStartedConnectedIO_step1(void) /* Sample time: [1.0s, 0.0s] */
{
  /* MATLABSystem: '<S12>/PWM Output' incorporates:
   *  Constant: '<Root>/Constant'
   */
  setDutyCycleInPercentageChannel3
    (gettingStartedConnectedIO_DW.obj_o.TimerHandle, 75.0);
}

/* Model initialize function */
void gettingStartedConnectedIO_initialize(void)
{
  /* Start for MATLABSystem: '<S6>/Analog to Digital Converter' */
  gettingStartedConnectedIO_DW.obj.isInitialized = 0;
  gettingStartedConnectedIO_DW.obj.matlabCodegenIsDeleted = false;
  gettingStarted_SystemCore_setup(&gettingStartedConnectedIO_DW.obj);

  /* Start for MATLABSystem: '<S8>/Digital Port Write' */
  gettingStartedConnectedIO_DW.obj_d.matlabCodegenIsDeleted = false;
  gettingStartedConnectedIO_DW.obj_d.isInitialized = 1;
  gettingStartedConnectedIO_DW.obj_d.isSetupComplete = true;

  /* Start for MATLABSystem: '<S10>/Digital Port Write' */
  gettingStartedConnectedIO_DW.obj_p.matlabCodegenIsDeleted = false;
  gettingStartedConnectedIO_DW.obj_p.isInitialized = 1;
  gettingStartedConnectedIO_DW.obj_p.isSetupComplete = true;

  /* Start for MATLABSystem: '<S12>/PWM Output' */
  gettingStartedConnectedIO_DW.obj_o.matlabCodegenIsDeleted = false;
  gettingStartedConnectedIO_DW.obj_o.isSetupComplete = false;
  gettingStartedConnectedIO_DW.obj_o.isInitialized = 1;
  gettingStar_PWMOutput_setupImpl(&gettingStartedConnectedIO_DW.obj_o);
  gettingStartedConnectedIO_DW.obj_o.isSetupComplete = true;
}

/* Model terminate function */
void gettingStartedConnectedIO_terminate(void)
{
  /* Terminate for MATLABSystem: '<S6>/Analog to Digital Converter' */
  if (!gettingStartedConnectedIO_DW.obj.matlabCodegenIsDeleted) {
    gettingStartedConnectedIO_DW.obj.matlabCodegenIsDeleted = true;
    if ((gettingStartedConnectedIO_DW.obj.isInitialized == 1) &&
        gettingStartedConnectedIO_DW.obj.isSetupComplete) {
      ADC_Handle_Deinit(gettingStartedConnectedIO_DW.obj.ADCHandle,
                        ADC_DMA_INTERRUPT_MODE, 1);
    }
  }

  /* End of Terminate for MATLABSystem: '<S6>/Analog to Digital Converter' */

  /* Terminate for MATLABSystem: '<S8>/Digital Port Write' */
  if (!gettingStartedConnectedIO_DW.obj_d.matlabCodegenIsDeleted) {
    gettingStartedConnectedIO_DW.obj_d.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S8>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S10>/Digital Port Write' */
  if (!gettingStartedConnectedIO_DW.obj_p.matlabCodegenIsDeleted) {
    gettingStartedConnectedIO_DW.obj_p.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<S10>/Digital Port Write' */

  /* Terminate for MATLABSystem: '<S12>/PWM Output' */
  if (!gettingStartedConnectedIO_DW.obj_o.matlabCodegenIsDeleted) {
    gettingStartedConnectedIO_DW.obj_o.matlabCodegenIsDeleted = true;
    if ((gettingStartedConnectedIO_DW.obj_o.isInitialized == 1) &&
        gettingStartedConnectedIO_DW.obj_o.isSetupComplete) {
      disableCounter(gettingStartedConnectedIO_DW.obj_o.TimerHandle);
      disableTimerInterrupts(gettingStartedConnectedIO_DW.obj_o.TimerHandle, 0);
      disableTimerChannel3(gettingStartedConnectedIO_DW.obj_o.TimerHandle,
                           ENABLE_CH);
    }
  }

  /* End of Terminate for MATLABSystem: '<S12>/PWM Output' */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
