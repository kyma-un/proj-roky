/*
 * tilting_simplified_model.c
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

#include "tilting_simplified_model.h"
#include <emmintrin.h>
#include <math.h>
#include "rtwtypes.h"
#include "tilting_simplified_model_private.h"

/* Block signals (default storage) */
B_tilting_simplified_model_T tilting_simplified_model_B;

/* Continuous states */
X_tilting_simplified_model_T tilting_simplified_model_X;

/* Disabled State Vector */
XDis_tilting_simplified_model_T tilting_simplified_model_XDis;

/* Real-time model */
static RT_MODEL_tilting_simplified_m_T tilting_simplified_model_M_;
RT_MODEL_tilting_simplified_m_T *const tilting_simplified_model_M =
  &tilting_simplified_model_M_;

/*
 * This function updates continuous states using the ODE3 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  /* Solver Matrices */
  static const real_T rt_ODE3_A[3] = {
    1.0/2.0, 3.0/4.0, 1.0
  };

  static const real_T rt_ODE3_B[3][3] = {
    { 1.0/2.0, 0.0, 0.0 },

    { 0.0, 3.0/4.0, 0.0 },

    { 2.0/9.0, 1.0/3.0, 4.0/9.0 }
  };

  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE3_IntgData *id = (ODE3_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T hB[3];
  int_T i;
  int_T nXc = 8;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  tilting_simplified_model_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  tilting_simplified_model_step();
  tilting_simplified_model_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  tilting_simplified_model_step();
  tilting_simplified_model_derivatives();

  /* tnew = t + hA(3);
     ynew = y + f*hB(:,3); */
  for (i = 0; i <= 2; i++) {
    hB[i] = h * rt_ODE3_B[2][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1] + f2[i]*hB[2]);
  }

  rtsiSetT(si, tnew);
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

/* Model step function */
void tilting_simplified_model_step(void)
{
  __m128d tmp_3;
  real_T tmp_0[4];
  real_T tmp_1[2];
  real_T Gain2;
  real_T Gain2_0;
  real_T Gain2_1;
  real_T Integrator_CSTATE;
  real_T Integrator_CSTATE_0;
  real_T Integrator_CSTATE_1;
  real_T rtb_Gain1;
  int32_T i;
  int32_T tmp_2;
  boolean_T tmp;
  if (rtmIsMajorTimeStep(tilting_simplified_model_M)) {
    /* set solver stop time */
    if (!(tilting_simplified_model_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&tilting_simplified_model_M->solverInfo,
                            ((tilting_simplified_model_M->Timing.clockTickH0 + 1)
        * tilting_simplified_model_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&tilting_simplified_model_M->solverInfo,
                            ((tilting_simplified_model_M->Timing.clockTick0 + 1)
        * tilting_simplified_model_M->Timing.stepSize0 +
        tilting_simplified_model_M->Timing.clockTickH0 *
        tilting_simplified_model_M->Timing.stepSize0 * 4294967296.0));
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(tilting_simplified_model_M)) {
    tilting_simplified_model_M->Timing.t[0] = rtsiGetT
      (&tilting_simplified_model_M->solverInfo);
  }

  /* Saturate: '<S3>/Saturation' incorporates:
   *  Integrator: '<S3>/Integrator3'
   */
  if (tilting_simplified_model_X.Integrator3_CSTATE >
      tilting_simplified_model_P.Saturation_UpperSat) {
    /* Saturate: '<S3>/Saturation' */
    tilting_simplified_model_B.Saturation =
      tilting_simplified_model_P.Saturation_UpperSat;
  } else if (tilting_simplified_model_X.Integrator3_CSTATE <
             tilting_simplified_model_P.Saturation_LowerSat) {
    /* Saturate: '<S3>/Saturation' */
    tilting_simplified_model_B.Saturation =
      tilting_simplified_model_P.Saturation_LowerSat;
  } else {
    /* Saturate: '<S3>/Saturation' */
    tilting_simplified_model_B.Saturation =
      tilting_simplified_model_X.Integrator3_CSTATE;
  }

  /* End of Saturate: '<S3>/Saturation' */

  /* Integrator: '<S3>/Integrator1' */
  tilting_simplified_model_B.Integrator1 =
    tilting_simplified_model_X.Integrator1_CSTATE;
  tmp = rtmIsMajorTimeStep(tilting_simplified_model_M);
  if (tmp) {
  }

  /* Gain: '<S2>/Gain2' incorporates:
   *  Integrator: '<S2>/Integrator'
   */
  tilting_simplified_model_B.Gain2[0] = 0.0;
  tilting_simplified_model_B.Gain2[1] = 0.0;
  tilting_simplified_model_B.Gain2[2] = 0.0;
  tilting_simplified_model_B.Gain2[3] = 0.0;
  Gain2 = tilting_simplified_model_B.Gain2[0];
  rtb_Gain1 = tilting_simplified_model_B.Gain2[1];
  Gain2_0 = tilting_simplified_model_B.Gain2[2];
  Gain2_1 = tilting_simplified_model_B.Gain2[3];
  for (i = 0; i < 4; i++) {
    tmp_2 = i << 2;
    tmp_3 = _mm_set1_pd(tilting_simplified_model_X.Integrator_CSTATE[i]);
    _mm_storeu_pd(&tmp_1[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
      (&tilting_simplified_model_P.C[tmp_2]), tmp_3), _mm_set_pd(rtb_Gain1,
      Gain2)));
    Gain2 = tmp_1[0];
    rtb_Gain1 = tmp_1[1];
    _mm_storeu_pd(&tmp_1[0], _mm_add_pd(_mm_mul_pd(_mm_loadu_pd
      (&tilting_simplified_model_P.C[tmp_2 + 2]), tmp_3), _mm_set_pd(Gain2_1,
      Gain2_0)));
    Gain2_0 = tmp_1[0];
    Gain2_1 = tmp_1[1];
  }

  tilting_simplified_model_B.Gain2[3] = Gain2_1;
  tilting_simplified_model_B.Gain2[2] = Gain2_0;
  tilting_simplified_model_B.Gain2[1] = rtb_Gain1;
  tilting_simplified_model_B.Gain2[0] = Gain2;

  /* End of Gain: '<S2>/Gain2' */
  if (tmp) {
  }

  /* Gain: '<Root>/Gain' incorporates:
   *  Integrator: '<S2>/Integrator'
   */
  Gain2 = ((-tilting_simplified_model_P.K[0] *
            tilting_simplified_model_X.Integrator_CSTATE[0] +
            -tilting_simplified_model_P.K[1] *
            tilting_simplified_model_X.Integrator_CSTATE[1]) +
           -tilting_simplified_model_P.K[2] *
           tilting_simplified_model_X.Integrator_CSTATE[2]) +
    -tilting_simplified_model_P.K[3] *
    tilting_simplified_model_X.Integrator_CSTATE[3];

  /* Clock: '<S1>/Clock' */
  tilting_simplified_model_B.Clock = tilting_simplified_model_M->Timing.t[0];

  /* Fcn: '<S1>/Fcn' */
  tilting_simplified_model_B.Fcn = (fabs(tilting_simplified_model_B.Clock - 5.0)
    <= 0.01);

  /* Gain: '<Root>/Gain1' */
  rtb_Gain1 = tilting_simplified_model_P.Gain1_Gain *
    tilting_simplified_model_B.Fcn;

  /* Integrator: '<S3>/Integrator2' */
  tilting_simplified_model_B.Integrator2 =
    tilting_simplified_model_X.Integrator2_CSTATE;

  /* Integrator: '<S3>/Integrator' */
  tilting_simplified_model_B.Integrator =
    tilting_simplified_model_X.Integrator_CSTATE_a;
  if (tmp) {
  }

  /* SignalConversion generated from: '<Root>/Gain3' */
  tmp_0[0] = tilting_simplified_model_B.Saturation;
  tmp_0[1] = tilting_simplified_model_B.Integrator2;
  tmp_0[2] = tilting_simplified_model_B.Integrator1;
  tmp_0[3] = tilting_simplified_model_B.Integrator;

  /* Gain: '<Root>/Gain3' */
  Gain2_0 = 0.0;

  /* Integrator: '<S2>/Integrator' incorporates:
   *  Gain: '<S2>/Gain1'
   */
  Gain2_1 = tilting_simplified_model_X.Integrator_CSTATE[1];
  Integrator_CSTATE = tilting_simplified_model_X.Integrator_CSTATE[0];
  Integrator_CSTATE_0 = tilting_simplified_model_X.Integrator_CSTATE[2];
  Integrator_CSTATE_1 = tilting_simplified_model_X.Integrator_CSTATE[3];
  for (i = 0; i < 4; i++) {
    /* Sum: '<S2>/Sum' incorporates:
     *  Gain: '<Root>/Gain'
     *  Gain: '<S2>/B'
     *  Gain: '<S2>/Gain1'
     *  Gain: '<S2>/Gain3'
     *  Integrator: '<S2>/Integrator'
     */
    tilting_simplified_model_B.xdot[i] = ((((tilting_simplified_model_P.A[i + 4]
      * Gain2_1 + tilting_simplified_model_P.A[i] * Integrator_CSTATE) +
      tilting_simplified_model_P.A[i + 8] * Integrator_CSTATE_0) +
      tilting_simplified_model_P.A[i + 12] * Integrator_CSTATE_1) +
      tilting_simplified_model_P.B[i] * Gain2) +
      tilting_simplified_model_P.Gain3_Gain[i] * rtb_Gain1;

    /* Gain: '<Root>/Gain3' */
    Gain2_0 += -tilting_simplified_model_P.K[i] * tmp_0[i];
  }

  /* MATLAB Function: '<S3>/MATLAB Function' */
  tilting_simplified_model_B.ddx = -sin(tilting_simplified_model_B.Integrator1) *
    tilting_simplified_model_P.m * tilting_simplified_model_P.g + Gain2_0;

  /* Sum: '<S3>/Sum' incorporates:
   *  Integrator: '<S3>/Integrator3'
   *  MATLAB Function: '<S3>/MATLAB Function'
   */
  tilting_simplified_model_B.Sum = -1.0 / tilting_simplified_model_P.I * cos
    (tilting_simplified_model_B.Integrator1) * tilting_simplified_model_P.m *
    tilting_simplified_model_P.g * tilting_simplified_model_X.Integrator3_CSTATE
    + rtb_Gain1;
  if (rtmIsMajorTimeStep(tilting_simplified_model_M)) {
    /* Matfile logging */
    rt_UpdateTXYLogVars(tilting_simplified_model_M->rtwLogInfo,
                        (tilting_simplified_model_M->Timing.t));
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(tilting_simplified_model_M)) {
    /* signal main to stop simulation */
    {                                  /* Sample time: [0.0s, 0.0s] */
      if ((rtmGetTFinal(tilting_simplified_model_M)!=-1) &&
          !((rtmGetTFinal(tilting_simplified_model_M)-
             (((tilting_simplified_model_M->Timing.clockTick1+
                tilting_simplified_model_M->Timing.clockTickH1* 4294967296.0)) *
              0.001)) > (((tilting_simplified_model_M->Timing.clockTick1+
                           tilting_simplified_model_M->Timing.clockTickH1*
                           4294967296.0)) * 0.001) * (DBL_EPSILON))) {
        rtmSetErrorStatus(tilting_simplified_model_M, "Simulation finished");
      }
    }

    rt_ertODEUpdateContinuousStates(&tilting_simplified_model_M->solverInfo);

    /* Update absolute time for base rate */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++tilting_simplified_model_M->Timing.clockTick0)) {
      ++tilting_simplified_model_M->Timing.clockTickH0;
    }

    tilting_simplified_model_M->Timing.t[0] = rtsiGetSolverStopTime
      (&tilting_simplified_model_M->solverInfo);

    {
      /* Update absolute timer for sample time: [0.001s, 0.0s] */
      /* The "clockTick1" counts the number of times the code of this task has
       * been executed. The resolution of this integer timer is 0.001, which is the step size
       * of the task. Size of "clockTick1" ensures timer will not overflow during the
       * application lifespan selected.
       * Timer of this task consists of two 32 bit unsigned integers.
       * The two integers represent the low bits Timing.clockTick1 and the high bits
       * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
       */
      tilting_simplified_model_M->Timing.clockTick1++;
      if (!tilting_simplified_model_M->Timing.clockTick1) {
        tilting_simplified_model_M->Timing.clockTickH1++;
      }
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void tilting_simplified_model_derivatives(void)
{
  XDot_tilting_simplified_model_T *_rtXdot;
  _rtXdot = ((XDot_tilting_simplified_model_T *)
             tilting_simplified_model_M->derivs);

  /* Derivatives for Integrator: '<S3>/Integrator3' */
  _rtXdot->Integrator3_CSTATE = tilting_simplified_model_B.Integrator2;

  /* Derivatives for Integrator: '<S3>/Integrator1' */
  _rtXdot->Integrator1_CSTATE = tilting_simplified_model_B.Integrator;

  /* Derivatives for Integrator: '<S2>/Integrator' */
  _rtXdot->Integrator_CSTATE[0] = tilting_simplified_model_B.xdot[0];
  _rtXdot->Integrator_CSTATE[1] = tilting_simplified_model_B.xdot[1];
  _rtXdot->Integrator_CSTATE[2] = tilting_simplified_model_B.xdot[2];
  _rtXdot->Integrator_CSTATE[3] = tilting_simplified_model_B.xdot[3];

  /* Derivatives for Integrator: '<S3>/Integrator2' */
  _rtXdot->Integrator2_CSTATE = tilting_simplified_model_B.ddx;

  /* Derivatives for Integrator: '<S3>/Integrator' */
  _rtXdot->Integrator_CSTATE_a = tilting_simplified_model_B.Sum;
}

/* Model initialize function */
void tilting_simplified_model_initialize(void)
{
  /* Registration code */

  /* initialize real-time model */
  (void) memset((void *)tilting_simplified_model_M, 0,
                sizeof(RT_MODEL_tilting_simplified_m_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&tilting_simplified_model_M->solverInfo,
                          &tilting_simplified_model_M->Timing.simTimeStep);
    rtsiSetTPtr(&tilting_simplified_model_M->solverInfo, &rtmGetTPtr
                (tilting_simplified_model_M));
    rtsiSetStepSizePtr(&tilting_simplified_model_M->solverInfo,
                       &tilting_simplified_model_M->Timing.stepSize0);
    rtsiSetdXPtr(&tilting_simplified_model_M->solverInfo,
                 &tilting_simplified_model_M->derivs);
    rtsiSetContStatesPtr(&tilting_simplified_model_M->solverInfo, (real_T **)
                         &tilting_simplified_model_M->contStates);
    rtsiSetNumContStatesPtr(&tilting_simplified_model_M->solverInfo,
      &tilting_simplified_model_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&tilting_simplified_model_M->solverInfo,
      &tilting_simplified_model_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&tilting_simplified_model_M->solverInfo,
      &tilting_simplified_model_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&tilting_simplified_model_M->solverInfo,
      &tilting_simplified_model_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&tilting_simplified_model_M->solverInfo,
      (boolean_T**) &tilting_simplified_model_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&tilting_simplified_model_M->solverInfo,
                          (&rtmGetErrorStatus(tilting_simplified_model_M)));
    rtsiSetRTModelPtr(&tilting_simplified_model_M->solverInfo,
                      tilting_simplified_model_M);
  }

  rtsiSetSimTimeStep(&tilting_simplified_model_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&tilting_simplified_model_M->solverInfo,
    false);
  rtsiSetIsContModeFrozen(&tilting_simplified_model_M->solverInfo, false);
  tilting_simplified_model_M->intgData.y = tilting_simplified_model_M->odeY;
  tilting_simplified_model_M->intgData.f[0] = tilting_simplified_model_M->odeF[0];
  tilting_simplified_model_M->intgData.f[1] = tilting_simplified_model_M->odeF[1];
  tilting_simplified_model_M->intgData.f[2] = tilting_simplified_model_M->odeF[2];
  tilting_simplified_model_M->contStates = ((X_tilting_simplified_model_T *)
    &tilting_simplified_model_X);
  tilting_simplified_model_M->contStateDisabled =
    ((XDis_tilting_simplified_model_T *) &tilting_simplified_model_XDis);
  tilting_simplified_model_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&tilting_simplified_model_M->solverInfo, (void *)
                    &tilting_simplified_model_M->intgData);
  rtsiSetSolverName(&tilting_simplified_model_M->solverInfo,"ode3");
  rtmSetTPtr(tilting_simplified_model_M,
             &tilting_simplified_model_M->Timing.tArray[0]);
  rtmSetTFinal(tilting_simplified_model_M, 30.0);
  tilting_simplified_model_M->Timing.stepSize0 = 0.001;

  /* Setup for data logging */
  {
    static RTWLogInfo rt_DataLoggingInfo;
    rt_DataLoggingInfo.loggingInterval = (NULL);
    tilting_simplified_model_M->rtwLogInfo = &rt_DataLoggingInfo;
  }

  /* Setup for data logging */
  {
    rtliSetLogXSignalInfo(tilting_simplified_model_M->rtwLogInfo, (NULL));
    rtliSetLogXSignalPtrs(tilting_simplified_model_M->rtwLogInfo, (NULL));
    rtliSetLogT(tilting_simplified_model_M->rtwLogInfo, "tout");
    rtliSetLogX(tilting_simplified_model_M->rtwLogInfo, "");
    rtliSetLogXFinal(tilting_simplified_model_M->rtwLogInfo, "");
    rtliSetLogVarNameModifier(tilting_simplified_model_M->rtwLogInfo, "rt_");
    rtliSetLogFormat(tilting_simplified_model_M->rtwLogInfo, 4);
    rtliSetLogMaxRows(tilting_simplified_model_M->rtwLogInfo, 0);
    rtliSetLogDecimation(tilting_simplified_model_M->rtwLogInfo, 1);
    rtliSetLogY(tilting_simplified_model_M->rtwLogInfo, "");
    rtliSetLogYSignalInfo(tilting_simplified_model_M->rtwLogInfo, (NULL));
    rtliSetLogYSignalPtrs(tilting_simplified_model_M->rtwLogInfo, (NULL));
  }

  /* block I/O */
  (void) memset(((void *) &tilting_simplified_model_B), 0,
                sizeof(B_tilting_simplified_model_T));

  /* states (continuous) */
  {
    (void) memset((void *)&tilting_simplified_model_X, 0,
                  sizeof(X_tilting_simplified_model_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&tilting_simplified_model_XDis, 0,
                  sizeof(XDis_tilting_simplified_model_T));
  }

  /* Matfile logging */
  rt_StartDataLoggingWithStartTime(tilting_simplified_model_M->rtwLogInfo, 0.0,
    rtmGetTFinal(tilting_simplified_model_M),
    tilting_simplified_model_M->Timing.stepSize0, (&rtmGetErrorStatus
    (tilting_simplified_model_M)));

  /* InitializeConditions for Integrator: '<S3>/Integrator3' */
  tilting_simplified_model_X.Integrator3_CSTATE =
    tilting_simplified_model_P.Integrator3_IC;

  /* InitializeConditions for Integrator: '<S3>/Integrator1' */
  tilting_simplified_model_X.Integrator1_CSTATE =
    tilting_simplified_model_P.Integrator1_IC;

  /* InitializeConditions for Integrator: '<S2>/Integrator' */
  tilting_simplified_model_X.Integrator_CSTATE[0] =
    tilting_simplified_model_P.Integrator_IC;
  tilting_simplified_model_X.Integrator_CSTATE[1] =
    tilting_simplified_model_P.Integrator_IC;
  tilting_simplified_model_X.Integrator_CSTATE[2] =
    tilting_simplified_model_P.Integrator_IC;
  tilting_simplified_model_X.Integrator_CSTATE[3] =
    tilting_simplified_model_P.Integrator_IC;

  /* InitializeConditions for Integrator: '<S3>/Integrator2' */
  tilting_simplified_model_X.Integrator2_CSTATE =
    tilting_simplified_model_P.Integrator2_IC;

  /* InitializeConditions for Integrator: '<S3>/Integrator' */
  tilting_simplified_model_X.Integrator_CSTATE_a =
    tilting_simplified_model_P.Integrator_IC_n;
}

/* Model terminate function */
void tilting_simplified_model_terminate(void)
{
  /* (no terminate code required) */
}
