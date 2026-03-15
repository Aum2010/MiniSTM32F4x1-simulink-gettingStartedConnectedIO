/*
 * File: gettingStartedConnectedIO.h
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

#ifndef gettingStartedConnectedIO_h_
#define gettingStartedConnectedIO_h_
#ifndef gettingStartedConnectedIO_COMMON_INCLUDES_
#define gettingStartedConnectedIO_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#include "main.h"
#include "mw_stm32_utils.h"
#endif                          /* gettingStartedConnectedIO_COMMON_INCLUDES_ */

#include "gettingStartedConnectedIO_types.h"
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

/* Block states (default storage) for system '<Root>' */
typedef struct {
  stm32cube_blocks_AnalogInput__T obj; /* '<S6>/Analog to Digital Converter' */
  stm32cube_blocks_DigitalPortW_T obj_p;/* '<S10>/Digital Port Write' */
  stm32cube_blocks_DigitalPortW_T obj_d;/* '<S8>/Digital Port Write' */
  stm32cube_blocks_PWMOutput_ge_T obj_o;/* '<S12>/PWM Output' */
  int32_T clockTickCounter;            /* '<Root>/1 second ON   1 second OFF' */
} DW_gettingStartedConnectedIO_T;

/* Real-time Model Data Structure */
struct tag_RTM_gettingStartedConnect_T {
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
  } Timing;
};

/* Block states (default storage) */
extern DW_gettingStartedConnectedIO_T gettingStartedConnectedIO_DW;

/* External function called from main */
extern void gettingStartedConnectedIO_SetEventsForThisBaseStep(boolean_T
  *eventFlags);

/* Model entry point functions */
extern void gettingStartedConnectedIO_initialize(void);
extern void gettingStartedConnectedIO_step0(void);/* Sample time: [0.1s, 0.0s] */
extern void gettingStartedConnectedIO_step1(void);/* Sample time: [1.0s, 0.0s] */
extern void gettingStartedConnectedIO_terminate(void);

/* Real-time Model object */
extern RT_MODEL_gettingStartedConnec_T *const gettingStartedConnectedIO_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/Scope' : Unused code path elimination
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
 * '<Root>' : 'gettingStartedConnectedIO'
 * '<S1>'   : 'gettingStartedConnectedIO/Analog to Digital Converter'
 * '<S2>'   : 'gettingStartedConnectedIO/Digital Port Write'
 * '<S3>'   : 'gettingStartedConnectedIO/Digital Port Write1'
 * '<S4>'   : 'gettingStartedConnectedIO/PWM Output1'
 * '<S5>'   : 'gettingStartedConnectedIO/Analog to Digital Converter/ECSoC'
 * '<S6>'   : 'gettingStartedConnectedIO/Analog to Digital Converter/ECSoC/ECSimCodegen'
 * '<S7>'   : 'gettingStartedConnectedIO/Digital Port Write/ECSoC'
 * '<S8>'   : 'gettingStartedConnectedIO/Digital Port Write/ECSoC/ECSimCodegen'
 * '<S9>'   : 'gettingStartedConnectedIO/Digital Port Write1/ECSoC'
 * '<S10>'  : 'gettingStartedConnectedIO/Digital Port Write1/ECSoC/ECSimCodegen'
 * '<S11>'  : 'gettingStartedConnectedIO/PWM Output1/ECSoC'
 * '<S12>'  : 'gettingStartedConnectedIO/PWM Output1/ECSoC/ECSimCodegen'
 */
#endif                                 /* gettingStartedConnectedIO_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
