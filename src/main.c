#include <stdio.h>
#include <stdlib.h>
#include "pipeline.h"
#include "framebuffer.h"
#include "camera.h"
#include "mesh.h"
#include "model.h"
#include "vec3.h"

#define WIDTH 160
#define HEIGHT 45
/*Remember to divide the height by 2 due to character height*/

void renderFrame(framebuffer *fb, camera *camera, model *models, int modelsSize);
void generateTestCube(mesh *m);

int main(/*int argc, char *argv*/) {
	framebuffer fBuffer; int bufferWidth, bufferHeight;
	camera camera; vec3 camPos, camRot;
	model *models;
	int modelsSize = 0;
	/* TO ADD: argument read*/
	bufferWidth = WIDTH;
	bufferHeight = HEIGHT;
	
	newBuffer(&fBuffer, bufferWidth, bufferHeight);
	camPos.x = 0; camPos.y = 0; camPos.z = 0;
	camRot.x = 0; camRot.y = 0; camRot.z = 0;
	camera.pos = camPos; camera.rot = camRot;
	models = malloc(1 * sizeof(*models));
	/* TEST CUBE */
	mesh cubeMesh; generateTestCube(&cubeMesh);
	if(cubeMesh.trisCount == 0){printf("Error generating cube mesh!\n"); return 1;}
	model cubeModel; cubeModel.refMesh = &cubeMesh;
	vec3 tVec, rVec;
	tVec.x=2; tVec.y=0; tVec.z=4;
	rVec.x=0; rVec.y=0; rVec.z=0;
	cubeModel.translationVector = tVec;
	cubeModel.rotationVector = rVec;
	models[0] = cubeModel;
	modelsSize++;
	
	renderFrame(&fBuffer, &camera, models, modelsSize);
	//printBuffer(&fBuffer);
	return 0;
}

void renderFrame(framebuffer *fb, camera *camera, model *models, int modelsSize) {
	double camMat[4][4];
	getCameraMatrix(camera, camMat);
	int i;
	for (i = 0; i < modelsSize; i++) {
		renderModel(fb, camMat, &models[i]);
	}
	return;
}

void generateTestCube(mesh *m) {
	vec3 p1, p2, p3, p4, p5, p6, p7, p8;
    tri *t = malloc(12 * sizeof(tri));

    if (t == NULL) {
        m->tris = NULL;
        m->trisCount = 0;
        return;
    }

    p1.x = -1; p1.y = -1; p1.z = -1;
    p2.x =  1; p2.y = -1; p2.z = -1;
    p3.x = -1; p3.y = -1; p3.z =  1;
    p4.x =  1; p4.y = -1; p4.z =  1;
    p5.x = -1; p5.y =  1; p5.z = -1;
    p6.x =  1; p6.y =  1; p6.z = -1;
    p7.x = -1; p7.y =  1; p7.z =  1;
    p8.x =  1; p8.y =  1; p8.z =  1;

    /* tront (z = -1): red */
    t[0].a = p1; t[0].b = p5; t[0].c = p6; t[0].color.r = 255; t[0].color.g = 0;   t[0].color.b = 0;
    t[1].a = p1; t[1].b = p6; t[1].c = p2; t[1].color.r = 255; t[1].color.g = 0;   t[1].color.b = 0;

    /* back (z = +1): green */
    t[2].a = p3; t[2].b = p8; t[2].c = p7; t[2].color.r = 0;   t[2].color.g = 255; t[2].color.b = 0;
    t[3].a = p3; t[3].b = p4; t[3].c = p8; t[3].color.r = 0;   t[3].color.g = 255; t[3].color.b = 0;

    /* lett (x = -1): blue */
    t[4].a = p1; t[4].b = p3; t[4].c = p7; t[4].color.r = 0;   t[4].color.g = 0;   t[4].color.b = 255;
    t[5].a = p1; t[5].b = p7; t[5].c = p5; t[5].color.r = 0;   t[5].color.g = 0;   t[5].color.b = 255;

    /* right (x = +1): yellow */
    t[6].a = p2; t[6].b = p8; t[6].c = p4; t[6].color.r = 255; t[6].color.g = 255; t[6].color.b = 0;
    t[7].a = p2; t[7].b = p6; t[7].c = p8; t[7].color.r = 255; t[7].color.g = 255; t[7].color.b = 0;

    /* down (y = -1): magenta */
    t[8].a = p1; t[8].b = p2; t[8].c = p4; t[8].color.r = 255; t[8].color.g = 0;   t[8].color.b = 255;
    t[9].a = p1; t[9].b = p4; t[9].c = p3; t[9].color.r = 255; t[9].color.g = 0;   t[9].color.b = 255;

    /* up (y = +1): cyan */
    t[10].a = p5; t[10].b = p8; t[10].c = p6; t[10].color.r = 0; t[10].color.g = 255; t[10].color.b = 255;
    t[11].a = p5; t[11].b = p7; t[11].c = p8; t[11].color.r = 0; t[11].color.g = 255; t[11].color.b = 255;

    m->tris = t;
    m->trisCount = 12;
	return;
}
