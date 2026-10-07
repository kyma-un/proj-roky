/*
 * tilting_simplified_model_data.c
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

/* Block parameters (default storage) */
P_tilting_simplified_model_T tilting_simplified_model_P = {
  /* Variable: A
   * Referenced by: '<S2>/Gain1'
   */
  { 0.0, 0.0, 0.0, -9.81, 1.0, 0.0, 0.0, 0.0, 0.0, -0.98100000000000009, 0.0,
    1.0, 0.0, 0.0, 1.0, 0.0 },

  /* Variable: B
   * Referenced by: '<S2>/B'
   */
  { 0.0, 1.0, 0.0, 0.0 },

  /* Variable: C
   * Referenced by: '<S2>/Gain2'
   */
  { 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0,
    1.0 },

  /* Variable: I
   * Referenced by: '<S3>/MATLAB Function'
   */
  0.1,

  /* Variable: K
   * Referenced by:
   *   '<Root>/Gain'
   *   '<Root>/Gain3'
   */
  { 12.822392366442916, 5.0968733617992887, -3.6897405490030888,
    -2.3658268288350528 },

  /* Variable: g
   * Referenced by: '<S3>/MATLAB Function'
   */
  9.81,

  /* Variable: m
   * Referenced by: '<S3>/MATLAB Function'
   */
  0.1,

  /* Expression: 0
   * Referenced by: '<S3>/Integrator3'
   */
  0.0,

  /* Expression: 0.8
   * Referenced by: '<S3>/Saturation'
   */
  0.8,

  /* Expression: -0.8
   * Referenced by: '<S3>/Saturation'
   */
  -0.8,

  /* Expression: 0
   * Referenced by: '<S3>/Integrator1'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S2>/Integrator'
   */
  0.0,

  /* Expression: 1
   * Referenced by: '<Root>/Gain1'
   */
  1.0,

  /* Expression: 0
   * Referenced by: '<S3>/Integrator2'
   */
  0.0,

  /* Expression: 0
   * Referenced by: '<S3>/Integrator'
   */
  0.0,

  /* Expression: [0 0 0 1]'
   * Referenced by: '<S2>/Gain3'
   */
  { 0.0, 0.0, 0.0, 1.0 }
};
