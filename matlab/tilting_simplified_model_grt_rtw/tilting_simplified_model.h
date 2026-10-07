/*
 * tilting_simplified_model.h
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "tilting_simplified_model".
 *
 * Model version              : 1.42
 * Simulink Coder version : 25.1 (R2025a) 21-Nov-2024
 * C source code generated on : Wed Oct  7 08:59:51 2026
 *
 * Target selection: grt.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef tilting_simplified_model_h_
#define tilting_simplified_model_h_
#ifndef tilting_simplified_model_COMMON_INCLUDES_
#define tilting_simplified_model_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "rt_logging.h"
#include "rt_nonfinite.h"
#include "math.h"
#endif                           /* tilting_simplified_model_COMMON_INCLUDES_ */

#include "tilting_simplified_model_types.h"
#include <float.h>
#include <string.h>
#include <stddef.h>

/* Macros for accessing real-time model data structure */
#ifndef rtmGetContStateDisabled
#define rtmGetContStateDisabled(rtm)   ((rtm)->contStateDisabled)
#endif

#ifndef rtmSetContStateDisabled
#define rtmSetContStateDisabled(rtm, val) ((rtm)->contStateDisabled = (val))
#endif

#ifndef rtmGetContStates
#define rtmGetContStates(rtm)          ((rtm)->contStates)
#endif

#ifndef rtmSetContStates
#define rtmSetContStates(rtm, val)     ((rtm)->contStates = (val))
#endif

#ifndef rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm) ((rtm)->CTOutputIncnstWithState)
#endif

#ifndef rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm, val) ((rtm)->CTOutputIncnstWithState = (val))
#endif

#ifndef rtmGetDerivCacheNeedsReset
#define rtmGetDerivCacheNeedsReset(rtm) ((rtm)->derivCacheNeedsReset)
#endif

#ifndef rtmSetDerivCacheNeedsReset
#define rtmSetDerivCacheNeedsReset(rtm, val) ((rtm)->derivCacheNeedsReset = (val))
#endif

#ifndef rtmGetFinalTime
#define rtmGetFinalTime(rtm)           ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetIntgData
#define rtmGetIntgData(rtm)            ((rtm)->intgData)
#endif

#ifndef rtmSetIntgData
#define rtmSetIntgData(rtm, val)       ((rtm)->intgData = (val))
#endif

#ifndef rtmGetOdeF
#define rtmGetOdeF(rtm)                ((rtm)->odeF)
#endif

#ifndef rtmSetOdeF
#define rtmSetOdeF(rtm, val)           ((rtm)->odeF = (val))
#endif

#ifndef rtmGetOdeY
#define rtmGetOdeY(rtm)                ((rtm)->odeY)
#endif

#ifndef rtmSetOdeY
#define rtmSetOdeY(rtm, val)           ((rtm)->odeY = (val))
#endif

#ifndef rtmGetPeriodicContStateIndices
#define rtmGetPeriodicContStateIndices(rtm) ((rtm)->periodicContStateIndices)
#endif

#ifndef rtmSetPeriodicContStateIndices
#define rtmSetPeriodicContStateIndices(rtm, val) ((rtm)->periodicContStateIndices = (val))
#endif

#ifndef rtmGetPeriodicContStateRanges
#define rtmGetPeriodicContStateRanges(rtm) ((rtm)->periodicContStateRanges)
#endif

#ifndef rtmSetPeriodicContStateRanges
#define rtmSetPeriodicContStateRanges(rtm, val) ((rtm)->periodicContStateRanges = (val))
#endif

#ifndef rtmGetRTWLogInfo
#define rtmGetRTWLogInfo(rtm)          ((rtm)->rtwLogInfo)
#endif

#ifndef rtmGetZCCacheNeedsReset
#define rtmGetZCCacheNeedsReset(rtm)   ((rtm)->zCCacheNeedsReset)
#endif

#ifndef rtmSetZCCacheNeedsReset
#define rtmSetZCCacheNeedsReset(rtm, val) ((rtm)->zCCacheNeedsReset = (val))
#endif

#ifndef rtmGetdX
#define rtmGetdX(rtm)                  ((rtm)->derivs)
#endif

#ifndef rtmSetdX
#define rtmSetdX(rtm, val)             ((rtm)->derivs = (val))
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTFinal
#define rtmGetTFinal(rtm)              ((rtm)->Timing.tFinal)
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

#ifndef rtmGetTStart
#define rtmGetTStart(rtm)              ((rtm)->Timing.tStart)
#endif

/* Block signals (default storage) */
typedef struct {
  real_T Saturation;                   /* '<S3>/Saturation' */
  real_T Integrator1;                  /* '<S3>/Integrator1' */
  real_T Gain2[4];                     /* '<S2>/Gain2' */
  real_T Clock;                        /* '<S1>/Clock' */
  real_T Fcn;                          /* '<S1>/Fcn' */
  real_T Integrator2;                  /* '<S3>/Integrator2' */
  real_T Integrator;                   /* '<S3>/Integrator' */
  real_T xdot[4];                      /* '<S2>/Sum' */
  real_T Sum;                          /* '<S3>/Sum' */
  real_T ddx;                          /* '<S3>/MATLAB Function' */
} B_tilting_simplified_model_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator3_CSTATE;           /* '<S3>/Integrator3' */
  real_T Integrator1_CSTATE;           /* '<S3>/Integrator1' */
  real_T Integrator_CSTATE[4];         /* '<S2>/Integrator' */
  real_T Integrator2_CSTATE;           /* '<S3>/Integrator2' */
  real_T Integrator_CSTATE_a;          /* '<S3>/Integrator' */
} X_tilting_simplified_model_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator3_CSTATE;           /* '<S3>/Integrator3' */
  real_T Integrator1_CSTATE;           /* '<S3>/Integrator1' */
  real_T Integrator_CSTATE[4];         /* '<S2>/Integrator' */
  real_T Integrator2_CSTATE;           /* '<S3>/Integrator2' */
  real_T Integrator_CSTATE_a;          /* '<S3>/Integrator' */
} XDot_tilting_simplified_model_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator3_CSTATE;        /* '<S3>/Integrator3' */
  boolean_T Integrator1_CSTATE;        /* '<S3>/Integrator1' */
  boolean_T Integrator_CSTATE[4];      /* '<S2>/Integrator' */
  boolean_T Integrator2_CSTATE;        /* '<S3>/Integrator2' */
  boolean_T Integrator_CSTATE_a;       /* '<S3>/Integrator' */
} XDis_tilting_simplified_model_T;

#ifndef ODE3_INTG
#define ODE3_INTG

/* ODE3 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[3];                        /* derivatives */
} ODE3_IntgData;

#endif

/* Parameters (default storage) */
struct P_tilting_simplified_model_T_ {
  real_T A[16];                        /* Variable: A
                                        * Referenced by: '<S2>/Gain1'
                                        */
  real_T B[4];                         /* Variable: B
                                        * Referenced by: '<S2>/B'
                                        */
  real_T C[16];                        /* Variable: C
                                        * Referenced by: '<S2>/Gain2'
                                        */
  real_T I;                            /* Variable: I
                                        * Referenced by: '<S3>/MATLAB Function'
                                        */
  real_T K[4];                         /* Variable: K
                                        * Referenced by:
                                        *   '<Root>/Gain'
                                        *   '<Root>/Gain3'
                                        */
  real_T g;                            /* Variable: g
                                        * Referenced by: '<S3>/MATLAB Function'
                                        */
  real_T m;                            /* Variable: m
                                        * Referenced by: '<S3>/MATLAB Function'
                                        */
  real_T Integrator3_IC;               /* Expression: 0
                                        * Referenced by: '<S3>/Integrator3'
                                        */
  real_T Saturation_UpperSat;          /* Expression: 0.8
                                        * Referenced by: '<S3>/Saturation'
                                        */
  real_T Saturation_LowerSat;          /* Expression: -0.8
                                        * Referenced by: '<S3>/Saturation'
                                        */
  real_T Integrator1_IC;               /* Expression: 0
                                        * Referenced by: '<S3>/Integrator1'
                                        */
  real_T Integrator_IC;                /* Expression: 0
                                        * Referenced by: '<S2>/Integrator'
                                        */
  real_T Gain1_Gain;                   /* Expression: 1
                                        * Referenced by: '<Root>/Gain1'
                                        */
  real_T Integrator2_IC;               /* Expression: 0
                                        * Referenced by: '<S3>/Integrator2'
                                        */
  real_T Integrator_IC_n;              /* Expression: 0
                                        * Referenced by: '<S3>/Integrator'
                                        */
  real_T Gain3_Gain[4];                /* Expression: [0 0 0 1]'
                                        * Referenced by: '<S2>/Gain3'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_tilting_simplified_mo_T {
  const char_T *errorStatus;
  RTWLogInfo *rtwLogInfo;
  RTWSolverInfo solverInfo;
  X_tilting_simplified_model_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_tilting_simplified_model_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[8];
  real_T odeF[3][8];
  ODE3_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    uint32_T clockTickH0;
    time_T stepSize0;
    uint32_T clockTick1;
    uint32_T clockTickH1;
    time_T tStart;
    time_T tFinal;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[2];
  } Timing;
};

/* Block parameters (default storage) */
extern P_tilting_simplified_model_T tilting_simplified_model_P;

/* Block signals (default storage) */
extern B_tilting_simplified_model_T tilting_simplified_model_B;

/* Continuous states (default storage) */
extern X_tilting_simplified_model_T tilting_simplified_model_X;

/* Disabled states (default storage) */
extern XDis_tilting_simplified_model_T tilting_simplified_model_XDis;

/* Model entry point functions */
extern void tilting_simplified_model_initialize(void);
extern void tilting_simplified_model_step(void);
extern void tilting_simplified_model_terminate(void);

/* Real-time Model object */
extern RT_MODEL_tilting_simplified_m_T *const tilting_simplified_model_M;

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
 * '<Root>' : 'tilting_simplified_model'
 * '<S1>'   : 'tilting_simplified_model/Impulse'
 * '<S2>'   : 'tilting_simplified_model/Sistema Linealizado'
 * '<S3>'   : 'tilting_simplified_model/Sistema No Linealizado'
 * '<S4>'   : 'tilting_simplified_model/Sistema No Linealizado/MATLAB Function'
 */
#endif                                 /* tilting_simplified_model_h_ */
