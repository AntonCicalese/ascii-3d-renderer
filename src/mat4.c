#include <stdio.h>
#include <math.h>
#include "vec4.h"

#define MAT_SIZE 4

void setIdentityMatrix(double *mat);
void multiplyMatrix(double *matA, double *matB, double *matC);
vec4 matrixByVector(double *mat, vec4 *vec);
void setX3DRotationMatrix(double *mat, double rad);
void setY3DRotationMatrix(double *mat, double rad);
void setZ3DRotationMatrix(double *mat, double rad);
void transposeMatrix4(double *mat, double *trMat);
void zeroMatrix(double *mat, int size);
void printMatrix(double *mat, int size);

void setIdentityMatrix(double *mat) {
	int i, j;
	for (i = 0; i < MAT_SIZE; i++) {
		for (j = 0; j < MAT_SIZE; j++) {
			if (i == j)
				mat[i*MAT_SIZE+j] = 1;
			else
				mat[i*MAT_SIZE+j] = 0;
		}
	}
	return;
}

void multiplyMatrix(double *matA, double *matB, double *matC) {
	int i, k, j;
	zeroMatrix(matC, 4);
	for(i = 0; i < MAT_SIZE; i++) {
		for(k = 0; k < MAT_SIZE; k++) {
			for(j = 0; j < MAT_SIZE; j++) {
				matC[i*MAT_SIZE+j] += matA[i*MAT_SIZE+k] * matB[k*MAT_SIZE+j];
			}
		}
	}
	return;
}

vec4 matrixByVector(double *mat, vec4 *vec) {
	vec4 outVec;
	//printf("MxV input vector: %f %f %f\n", vec->x, vec->y, vec->z);
	outVec.x = mat[0*MAT_SIZE+0]*(vec->x)+mat[0*MAT_SIZE+1]*(vec->y)		
		+mat[0*MAT_SIZE+2]*(vec->z)+mat[0*MAT_SIZE+3]*(vec->w);
	/*printf("X: %f*%f + %f*%f + %f*%f + %f*%f\n", mat[0*MAT_SIZE+0], (vec->x),
		mat[0*MAT_SIZE+1], (vec->y), mat[0*MAT_SIZE+2], (vec->z), mat[0*MAT_SIZE+3], (vec->w));*/
	outVec.y = mat[1*MAT_SIZE+0]*(vec->x)+mat[1*MAT_SIZE+1]*(vec->y)		
		+mat[1*MAT_SIZE+2]*(vec->z)+mat[1*MAT_SIZE+3]*(vec->w);
	outVec.z = mat[2*MAT_SIZE+0]*(vec->x)+mat[2*MAT_SIZE+1]*(vec->y)		
		+mat[2*MAT_SIZE+2]*(vec->z)+mat[2*MAT_SIZE+3]*(vec->w);
	outVec.w = mat[3*MAT_SIZE+0]*(vec->x)+mat[3*MAT_SIZE+1]*(vec->y)		
		+mat[3*MAT_SIZE+2]*(vec->z)+mat[3*MAT_SIZE+3]*(vec->w);
	return outVec;
}

void setX3DRotationMatrix(double *mat, double rad) {
	mat[0*MAT_SIZE+0] = 1; mat[0*MAT_SIZE+1] = 0; mat[0*MAT_SIZE+2] = 0; mat[0*MAT_SIZE+3] = 0;
	mat[1*MAT_SIZE+0] = 0; mat[1*MAT_SIZE+1] = cos(rad); mat[1*MAT_SIZE+2] = -sin(rad); mat[1*MAT_SIZE+3] = 0;
	mat[2*MAT_SIZE+0] = 0; mat[2*MAT_SIZE+1] = sin(rad); mat[2*MAT_SIZE+2] = cos(rad); mat[2*MAT_SIZE+3] = 0;
	mat[3*MAT_SIZE+0] = 0; mat[3*MAT_SIZE+1] = 0; mat[3*MAT_SIZE+2] = 0; mat[3*MAT_SIZE+3] = 1;
	return;
}

void setY3DRotationMatrix(double *mat, double rad) {
	mat[0*MAT_SIZE+0] = cos(rad); mat[0*MAT_SIZE+1] = 0; mat[0*MAT_SIZE+2] = sin(rad); mat[0*MAT_SIZE+3] = 0;
	mat[1*MAT_SIZE+0] = 0; mat[1*MAT_SIZE+1] = 1; mat[1*MAT_SIZE+2] = 0; mat[1*MAT_SIZE+3] = 0;
	mat[2*MAT_SIZE+0] = -sin(rad); mat[2*MAT_SIZE+1] = 0; mat[2*MAT_SIZE+2] = cos(rad); mat[2*MAT_SIZE+3] = 0;
	mat[3*MAT_SIZE+0] = 0; mat[3*MAT_SIZE+1] = 0; mat[3*MAT_SIZE+2] = 0; mat[3*MAT_SIZE+3] = 1;
	return;
}

void setZ3DRotationMatrix(double *mat, double rad) {
	mat[0*MAT_SIZE+0] = cos(rad); mat[0*MAT_SIZE+1] = -sin(rad); mat[0*MAT_SIZE+2] = 0; mat[0*MAT_SIZE+3] = 0;
	mat[1*MAT_SIZE+0] = sin(rad); mat[1*MAT_SIZE+1] = cos(rad); mat[1*MAT_SIZE+2] = 0; mat[1*MAT_SIZE+3] = 0;
	mat[2*MAT_SIZE+0] = 0; mat[2*MAT_SIZE+1] = 0; mat[2*MAT_SIZE+2] = 1; mat[2*MAT_SIZE+3] = 0;
	mat[3*MAT_SIZE+0] = 0; mat[3*MAT_SIZE+1] = 0; mat[3*MAT_SIZE+2] = 0; mat[3*MAT_SIZE+3] = 1;
	return;
}

void transposeMatrix4(double *mat, double *trMat) {
	int i, j;
	for (i = 0; i < MAT_SIZE; i++) {
		for (j = 0; j < MAT_SIZE; j++) {
			trMat[j*MAT_SIZE+i] = mat[i*MAT_SIZE+j];
		}
	}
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

void printMatrix(double *mat, int size) {
	int i, j;
	
	for(i = 0; i < size; i++) {
		for(j = 0; j < size; j++) {
			printf("%2.0lf ", mat[i * size + j]);
		}
		printf("\n");
	}	
	return;
}