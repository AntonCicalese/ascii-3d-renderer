#include "vec3.h"
#include "mat4.h"

#define MAT_SIZE 4

typedef struct{
	vec3 pos, rot;
} camera;

void getCameraMatrix(camera *camera, double *camMat) {
	double tempMat1[4][4], tempMat2[4][4];
	setIdentityMatrix(&tempMat2[0][0]);
	/* Rotation around local model origin */
	setX3DRotationMatrix(&tempMat1[0][0], camera->rot.x);
	// da invertire angoli e forse ordine
	multiplyMatrix(tempMat2, tempMat1, camMat);
	setY3DRotationMatrix(&tempMat1[0][0], camera->rot.y);
	multiplyMatrix(camMat, tempMat1, tempMat2);
	setZ3DRotationMatrix(&tempMat1[0][0], camera->rot.z);	
	multiplyMatrix(tempMat2, tempMat1, camMat);
	
	camMat[0*MAT_SIZE+3] = -(camera->pos.x);
	camMat[1*MAT_SIZE+3] = -(camera->pos.y);
	camMat[2*MAT_SIZE+3] = -(camera->pos.z);
	return;
}
