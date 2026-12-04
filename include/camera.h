#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"

typedef struct{vec3 pos, rot;} camera;

void getCameraMatrix(camera *camera, double *camMat);

#endif
