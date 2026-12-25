#ifndef K_VIEW_FOV_API_H
#define K_VIEW_FOV_API_H

#include "type.h"

struct RwCamera;
/* Vertical field of view in degrees. The provider writes the camera view window. */
void K_View_SetFov(struct RwCamera *camera, f32 fov);

#endif
