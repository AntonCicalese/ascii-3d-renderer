#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "vec4.h"

typedef struct{vec3 pos; double rot[4][4];} camera;

void getViewMatrix(camera *camera, double *camMat);
void getCamMatrix(camera *camera, double *camMat);
void moveCameraLocal(camera *camera, vec4 camTran);
void rotateCameraLocal(camera *camera, vec3 rotation);

#endif
