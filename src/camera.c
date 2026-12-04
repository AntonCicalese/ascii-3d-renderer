#include "vec3.h"
#include "mat4.h"

#define MAT_SIZE 4

typedef struct{
	vec3 pos, rot;
} camera;

void zeroMatrix(double *mat, int size);

void getCameraMatrix(camera *camera, double *camMat) {
	double tempMat1[4][4], tempMat2[4][4];
	setIdentityMatrix(camMat);
	zeroMatrix(&tempMat2[0][0], 4);
	/* Rotation around local model origin */
	setZ3DRotationMatrix(&tempMat1[0][0], -camera->rot.z);
	multiplyMatrix(camMat, &tempMat1[0][0], &tempMat2[0][0]);
	setY3DRotationMatrix(&tempMat1[0][0], -camera->rot.y);
	multiplyMatrix(&tempMat2[0][0], &tempMat1[0][0], camMat);
	setX3DRotationMatrix(&tempMat1[0][0], -camera->rot.x);	
	multiplyMatrix(camMat, &tempMat1[0][0], &tempMat2[0][0]);
	
	/* Translation by -cam.pos */
	setIdentityMatrix(&tempMat1[0][0]);
	tempMat1[0][3] = -(camera->pos.x);
	tempMat1[1][3] = -(camera->pos.y);
	tempMat1[2][3] = -(camera->pos.z);
	multiplyMatrix(&tempMat2[0][0], &tempMat1[0][0], camMat);
	
	return;
}

void zeroMatrix(double *mat, int size) {
	int i, j;
	for(i = 0; i < size; i++) {
		for(j = 0; j < size; j++) {
			mat[i * size + j] = 0;
		}
	}
	return;
}
