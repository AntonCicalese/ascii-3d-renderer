#include "vec3.h"
#include "vec4.h"
#include "mat4.h"

#define MAT_SIZE 4

typedef struct{
	vec3 pos, rot;
} camera;

void getViewMatrix(camera *camera, double *viewMat);
void getCamMatrix(camera *camera, double *camMat);
void moveCameraLocal(camera *camera, vec4 camMov);

void getViewMatrix(camera *camera, double *viewMat) {
	double tempMat1[4][4], tempMat2[4][4];
	setIdentityMatrix(viewMat);
	/* Inverse camera rotation around world origin */
	setZ3DRotationMatrix(&tempMat1[0][0], -camera->rot.z);
	multiplyMatrix(viewMat, &tempMat1[0][0], &tempMat2[0][0]);
	setY3DRotationMatrix(&tempMat1[0][0], -camera->rot.y);
	multiplyMatrix(&tempMat2[0][0], &tempMat1[0][0], viewMat);
	setX3DRotationMatrix(&tempMat1[0][0], -camera->rot.x);	
	multiplyMatrix(viewMat, &tempMat1[0][0], &tempMat2[0][0]);
	
	/* Translation by -cam.pos */
	setIdentityMatrix(&tempMat1[0][0]);
	tempMat1[0][3] = -(camera->pos.x);
	tempMat1[1][3] = -(camera->pos.y);
	tempMat1[2][3] = -(camera->pos.z);
	multiplyMatrix(&tempMat2[0][0], &tempMat1[0][0], viewMat);
	return;
}

void getCamMatrix(camera *camera, double *camMat) {
	double tempMat1[4][4], tempMat2[4][4];
	setIdentityMatrix(&tempMat2[0][0]);
	/* Camera rotation */
	setX3DRotationMatrix(&tempMat1[0][0], camera->rot.x);
	multiplyMatrix(&tempMat2[0][0], &tempMat1[0][0], camMat);
	setY3DRotationMatrix(&tempMat1[0][0], camera->rot.y);
	multiplyMatrix(camMat, &tempMat1[0][0], &tempMat2[0][0]);
	setZ3DRotationMatrix(&tempMat1[0][0], camera->rot.z);	
	multiplyMatrix(&tempMat2[0][0], &tempMat1[0][0], camMat);
	return;
}

void moveCameraLocal(camera *camera, vec4 camMov) {
	double camMat[4][4];
	getCamMatrix(camera, &camMat[0][0]);
	camMov = matrixByVector(&camMat[0][0], &camMov);
	camera->pos.x += camMov.x;
	camera->pos.y += camMov.y;
	camera->pos.z += camMov.z;
	return;
}