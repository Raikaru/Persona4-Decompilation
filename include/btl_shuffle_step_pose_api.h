#ifndef BTL_SHUFFLE_STEP_POSE_API_H
#define BTL_SHUFFLE_STEP_POSE_API_H
#include "type.h"
/* The retail call loads screen in a0, depth in f12, output in a1. */
void btlShuffleCalcStepPose(f32 *screen, f32 depth, f32 *output);
#endif
