#ifndef MAT4_H
#define MAT4_H

#include <math.h>
#include "vec4.h"

void setIdentityMatrix(double *mat);
void multiplyMatrix(double *matA, double *matB, double *matC);
vec4 matrixByVector(double *mat, vec4 *vec);
void setX3DRotationMatrix(double *mat, double rad);
void setY3DRotationMatrix(double *mat, double rad);
void setZ3DRotationMatrix(double *mat, double rad);
void transposeMatrix4(double *mat, double *trMat);
void zeroMatrix(double *mat, int size);
void printMatrix(double *mat, int size);

#endif
