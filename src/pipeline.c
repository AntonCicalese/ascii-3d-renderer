#include <stdio.h>
#include "vec3.h"
#include "vec4.h"
#include "mat4.h"
#include "framebuffer.h"
#include "camera.h"
#include "model.h"

#define PI 3.14159265358979323846

void renderModel(framebuffer *fb, double *camMat, model *model) {
	int i; vec3 rotVect, tranVect;
	double transformMat[4][4], tempMat1[4][4], tempMat2[4][4];
	printf("RENDERING MODEL ...\n");
	rotVect = model->rotationVector;
	tranVect = model->translationVector;
	
	setIdentityMatrix(&transformMat[0][0]);
	/* Rotation around local model origin */
	setX3DRotationMatrix(&tempMat1[0][0], rotVect.x);
	multiplyMatrix(transformMat, tempMat1, tempMat2);
	setY3DRotationMatrix(&tempMat1[0][0], rotVect.y);
	multiplyMatrix(tempMat2, tempMat1, transformMat);
	setZ3DRotationMatrix(&tempMat1[0][0], rotVect.z);	
	multiplyMatrix(transformMat, tempMat1, tempMat2);
	
	/* Translation (Model -> World coordinates) */
	tempMat2[0][3] = tranVect.x;
	tempMat2[1][3] = tranVect.y;
	tempMat2[2][3] = tranVect.z;
	
	/* (World -> Camera coordinates) */
	multiplyMatrix(camMat, tempMat2, transformMat);
	
	for (i = 0; i < model->refMesh->vertexCount; i++) {
		vec3 *vrtx3 = &(model->refMesh->vertices[i]);
		vec4 vrtx4; vrtx4.x = vrtx3->x; vrtx4.y = vrtx3->y;
		vrtx4.z = vrtx3->z; vrtx4.w = 1;
		vrtx4 = matrixByVector(&transformMat[0][0], &vrtx4);
	}
	
	return;
}

void applyRotation
