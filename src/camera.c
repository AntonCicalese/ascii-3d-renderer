#include "vec3.h"
#include "vec4.h"
#include "mat4.h"

#define MAT_SIZE 4

typedef struct{
	vec3 pos;
	double rot[4][4];
} camera;

void getViewMatrix(camera *camera, double *viewMat);
void moveCameraLocal(camera *camera, vec4 camTran);
void rotateCameraLocal(camera *camera, vec3 rotation);

void getViewMatrix(camera *camera, double *viewMat) {
	double tranMat[4][4], trMat[4][4];
	setIdentityMatrix(viewMat);
	/* Inverse camera rotation around world origin */
	transposeMatrix4(&(camera->rot[0][0]), &trMat[0][0]);
	
	/* Translation by -cam.pos */
	setIdentityMatrix(&tranMat[0][0]);
	tranMat[0][3] = -(camera->pos.x);
	tranMat[1][3] = -(camera->pos.y);
	tranMat[2][3] = -(camera->pos.z);
	multiplyMatrix(&trMat[0][0], &tranMat[0][0], viewMat);
	return;
}

void moveCameraLocal(camera *camera, vec4 camTran) {
	camTran = matrixByVector(&(camera->rot[0][0]), &camTran);
	camera->pos.x += camTran.x;
	camera->pos.y += camTran.y;
	camera->pos.z += camTran.z;
	return;
}

void rotateCameraLocal(camera *camera, vec3 rotation) {
	double tempMat1[4][4], tempMat2[4][4], rotMat[4][4];
	/* rotation */
	setX3DRotationMatrix(&rotMat[0][0], rotation.x);
	multiplyMatrix(&(camera->rot[0][0]), &rotMat[0][0], &tempMat2[0][0]);
	setY3DRotationMatrix(&rotMat[0][0], rotation.y);
	multiplyMatrix(&tempMat2[0][0], &rotMat[0][0], &tempMat1[0][0]);
	setZ3DRotationMatrix(&rotMat[0][0], rotation.z);	
	multiplyMatrix(&tempMat1[0][0], &rotMat[0][0], &(camera->rot[0][0]));
	return;
}