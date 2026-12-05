#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "pipeline.h"
#include "framebuffer.h"
#include "camera.h"
#include "mesh.h"
#include "model.h"
#include "vec3.h"

#define FRAME_RATE 20
#define WIDTH 120
#define HEIGHT 60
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
	
	//newBuffer(&fBuffer, bufferWidth, bufferHeight);
	camPos.x = 0; camPos.y = 0; camPos.z = 0;
	camRot.x = 0; camRot.y = 0; camRot.z = 0;
	camera.pos = camPos; camera.rot = camRot;
	models = malloc(1 * sizeof(*models));
	/* TEST CUBE */
	mesh cubeMesh; generateTestCube(&cubeMesh);
	if(cubeMesh.trisCount == 0){printf("Error generating cube mesh!\n"); return 1;}
	model cubeModel; cubeModel.refMesh = &cubeMesh;
	vec3 tVec, rVec;
	tVec.x=0; tVec.y=0; tVec.z=4;
	rVec.x=0; rVec.y=0; rVec.z=0;
	cubeModel.translationVector = tVec;
	cubeModel.rotationVector = rVec;
	models[0] = cubeModel;
	modelsSize++;
	
	printf("\033[2J\033[?25l"); /* clear and hide cursor */
	int time = 0;
	while(true) {
		newBuffer(&fBuffer, bufferWidth, bufferHeight);
		//models[0].rotationVector.x += 0.1308;
		models[0].rotationVector.y += 0.1308;
		models[0].rotationVector.z += 0.1308;
		renderFrame(&fBuffer, &camera, models, modelsSize);
		printBuffer(&fBuffer);
		printf("\033[H");
		usleep(1000000/FRAME_RATE);
		time++;
	}
	printf("\033[?25h"); /* show cursor */
	return 0;
}

void renderFrame(framebuffer *fb, camera *camera, model *models, int modelsSize) {
	double camMat[4][4];
	getCameraMatrix(camera, &camMat[0][0]);
	int i;
	for (i = 0; i < modelsSize; i++) {
		renderModel(fb, &camMat[0][0], &models[i]);
	}
	return;
}

#include <stdlib.h>
#include "mesh.h"

void generateTestCube(mesh *m) {
    static const double verts[8][3] = {
        {-1, -1, -1},  /* 0 */
        { 1, -1, -1},  /* 1 */
        {-1, -1,  1},  /* 2 */
        { 1, -1,  1},  /* 3 */
        {-1,  1, -1},  /* 4 */
        { 1,  1, -1},  /* 5 */
        {-1,  1,  1},  /* 6 */
        { 1,  1,  1}   /* 7 */
    };

    /* vertex indices (same winding as before) + color */
    static const struct { int a, b, c; colorRGB color; } faces[12] = {
        /* front (z = -1): red */
        {0, 4, 5, {255,   0,   0}}, {0, 5, 1, {255,   0,   0}},
        /* back (z = +1): green */
        {2, 7, 6, {  0, 255,   0}}, {2, 3, 7, {  0, 255,   0}},
        /* left (x = -1): blue */
        {0, 2, 6, {  0,   0, 255}}, {0, 6, 4, {  0,   0, 255}},
        /* right (x = +1): yellow */
        {1, 7, 3, {255, 255,   0}}, {1, 5, 7, {255, 255,   0}},
        /* down (y = -1): magenta */
        {0, 1, 3, {255,   0, 255}}, {0, 3, 2, {255,   0, 255}},
        /* up (y = +1): cyan */
        {4, 7, 5, {  0, 255, 255}}, {4, 6, 7, {  0, 255, 255}}
    };

    int i;
    vec3 *v = malloc(8 * sizeof(vec3));
    tri *t = malloc(12 * sizeof(tri));

    if (v == NULL || t == NULL) {
        free(v);
        free(t);
        m->vertices = NULL;
        m->vertexCount = 0;
        m->tris = NULL;
        m->trisCount = 0;
        return;
    }

    for (i = 0; i < 8; i++) {
        v[i].x = verts[i][0];
        v[i].y = verts[i][1];
        v[i].z = verts[i][2];
    }

    for (i = 0; i < 12; i++) {
        t[i].v1 = &v[faces[i].a];
        t[i].v2 = &v[faces[i].b];
        t[i].v3 = &v[faces[i].c];
        t[i].color = faces[i].color;
    }

    m->vertices = v;
    m->vertexCount = 8;
    m->tris = t;
    m->trisCount = 12;
}
