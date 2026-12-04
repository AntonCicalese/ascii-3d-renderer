#include <stdio.h>
#include "vec2.h"
#include "vec3.h"
#include "vec4.h"
#include "mat4.h"
#include "framebuffer.h"
#include "camera.h"
#include "model.h"

#define PI 3.14159265358979323846

#define NEAR_PLANE_Z 1

void zeroMatrix(double *mat, int size);
void printMatrix(double *mat, int size);

void renderModel(framebuffer *fb, double *camMat, model *model) {
	int i, idx; vec3 rotVect, tranVect;
	double transformMat[4][4], tempMat1[4][4], tempMat2[4][4];
	vec2 proj;
	printf("RENDERING MODEL ...\n");
	rotVect = model->rotationVector;
	tranVect = model->translationVector;
	
	setIdentityMatrix(&transformMat[0][0]);
	zeroMatrix(&tempMat2[0][0], 4);
	printMatrix(&transformMat[0][0], 4);
	/* Rotation around local model origin */
	setX3DRotationMatrix(&tempMat1[0][0], rotVect.x);
	printf("X-axis rotation matrix:\n"); printMatrix(&tempMat1[0][0], 4);
	multiplyMatrix(&transformMat[0][0],  &tempMat1[0][0], &tempMat2[0][0]);
	printf("Rotating on X-axis\n"); printMatrix(&tempMat2[0][0], 4);
	setY3DRotationMatrix(&tempMat1[0][0], rotVect.y);
	printf("Y-axis rotation matrix:\n"); printMatrix(&tempMat1[0][0], 4);
	multiplyMatrix(&tempMat2[0][0],  &tempMat1[0][0], &transformMat[0][0]);
	printf("Rotating on X-axis\n"); printMatrix(&transformMat[0][0], 4);
	setZ3DRotationMatrix(&tempMat1[0][0], rotVect.z);	
	printf("Z-axis rotation matrix:\n"); printMatrix(&tempMat1[0][0], 4);
	multiplyMatrix(&transformMat[0][0], &tempMat1[0][0], &tempMat2[0][0]);
	printf("Rotating on X-axis\n"); printMatrix(&tempMat2[0][0], 4);
	
	/* Translation (Model -> World coordinates) */
	tempMat2[0][3] = tranVect.x;
	tempMat2[1][3] = tranVect.y;
	tempMat2[2][3] = tranVect.z;
	
	/* (World -> Camera coordinates) */
	multiplyMatrix(camMat, &tempMat2[0][0], &transformMat[0][0]);
	printf("Vertex count: %d | Matrix:\n", model->refMesh->vertexCount);
	printMatrix(&transformMat[0][0], 4);
	for (i = 0; i < model->refMesh->vertexCount; i++) {
		/* Model -> View */
		vec3 *vrtx3 = &(model->refMesh->vertices[i]);
		//printf("Input vrtx %d: %f %f %f\n", i, vrtx3->x, vrtx3->y, vrtx3->z);
		vec4 vrtx4; vrtx4.x = vrtx3->x; vrtx4.y = vrtx3->y;
		vrtx4.z = vrtx3->z; vrtx4.w = 1;
		printf("Input vrtx %d: %f %f %f\n", i, vrtx4.x, vrtx4.y, vrtx4.z);
		
		vrtx4 = matrixByVector(&transformMat[0][0], &vrtx4);
		printf("Processed vrtx %d: %f %f %f\n", i, vrtx4.x, vrtx4.y, vrtx4.z);
		/* View -> Projection */
		proj.x = vrtx4.x * NEAR_PLANE_Z / vrtx4.z; proj.x++;
		proj.y = vrtx4.y * NEAR_PLANE_Z / vrtx4.z; proj.y++;
		//printf("Vrtx %d projection: %f %f\n", i, proj.x, proj.y);
		if (proj.x > 0 && proj.x < 2 && proj.y > 0 && proj.y < 2) {
			/* projX : 2 = newProjX : fb->width */
			proj.x = proj.x * fb->width / 2;
			proj.y = proj.y * fb->height / 2;
			idx = ((int)proj.x) * (fb->width) + ((int)proj.y);
			fb->buffer[idx].c = '#';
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
