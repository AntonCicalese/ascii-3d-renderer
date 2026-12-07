#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "vec4.h"

typedef struct{vec3 pos, rot;} camera;

void getViewMatrix(camera *camera, double *camMat);
void getCamMatrix(camera *camera, double *camMat);
void moveCameraLocal(camera *camera, vec4 camMov);

#endif
