#ifndef FCL_EASING_API_H
#define FCL_EASING_API_H

#include "type.h"

/* The easing mode is transported as a signed 64-bit value and narrowed inside the owner. */
f32 fclEaseInterpolate(s64 easing, f32 first, f32 second, f32 elapsed, f32 duration);

#endif
