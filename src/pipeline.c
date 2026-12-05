#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "vec2.h"
#include "vec3.h"
#include "vec4.h"
#include "mat2.h"
#include "mat4.h"
#include "framebuffer.h"
#include "camera.h"
#include "model.h"
#include "colorRGB.h"

#define PI 3.14159265358979323846

#define PROJ_PLANE_Z 1

typedef enum {
	MODE_VERTEX, // only vertices
	MODE_WIREFRAME, // only face edges
	MODE_SOLID, // filled tris
	MODE_SHADED // shaded solid
} renderMode;

void drawLine(vec2 p1, vec2 p2, framebuffer *fb);
void drawPoint(int x, int y, char ch, framebuffer *fb);
void drawPointColored(int x, int y, char ch, colorRGB color, framebuffer *fb);
void drawTris(vec2 p1, vec2 p2, vec2 p3, colorRGB color, framebuffer *fb);
void findBoundingBox(vec2 p1, vec2 p2, vec2 p3, vec2 *bbTopLeft, vec2 *bbBottomRight);

void renderModel(framebuffer *fb, double *camMat, model *model, renderMode mode) {
	int i; vec3 rotVect, tranVect;
	double transformMat[4][4], tempMat1[4][4], tempMat2[4][4];
	vec2 *processedVertices = malloc(model->refMesh->vertexCount * sizeof(vec2)); 
	vec2 proj;
	rotVect = model->rotationVector;
	tranVect = model->translationVector;
	
	setIdentityMatrix(&transformMat[0][0]);
	//printMatrix(&transformMat[0][0], 4);
	/* Rotation around local model origin */
	setX3DRotationMatrix(&tempMat1[0][0], rotVect.x);
	multiplyMatrix(&transformMat[0][0],  &tempMat1[0][0], &tempMat2[0][0]);
	/*printf("Rotating on X-axis\n"); printMatrix(&tempMat2[0][0], 4);*/
	setY3DRotationMatrix(&tempMat1[0][0], rotVect.y);
	multiplyMatrix(&tempMat2[0][0],  &tempMat1[0][0], &transformMat[0][0]);
	/*printf("Rotating on Y-axis\n"); printMatrix(&transformMat[0][0], 4);*/
	setZ3DRotationMatrix(&tempMat1[0][0], rotVect.z);	
	multiplyMatrix(&transformMat[0][0], &tempMat1[0][0], &tempMat2[0][0]);
	/*printf("Rotating on Z-axis\n"); printMatrix(&tempMat2[0][0], 4);*/
	
	/* Translation (Model -> World coordinates) */
	tempMat2[0][3] = tranVect.x;
	tempMat2[1][3] = tranVect.y;
	tempMat2[2][3] = tranVect.z;
	
	/* (World -> Camera coordinates) */
	multiplyMatrix(camMat, &tempMat2[0][0], &transformMat[0][0]);
	for (i = 0; i < model->refMesh->vertexCount; i++) {
		/* Model -> View */
		vec3 *vrtx3 = &(model->refMesh->vertices[i]);
		vec4 vrtx4; vrtx4.x = vrtx3->x; vrtx4.y = vrtx3->y;
		vrtx4.z = vrtx3->z; vrtx4.w = 1;
		vrtx4 = matrixByVector(&transformMat[0][0], &vrtx4);
		/* View -> Projection */
		proj.x = vrtx4.x * PROJ_PLANE_Z / vrtx4.z; proj.x++;
		proj.y = vrtx4.y * PROJ_PLANE_Z / vrtx4.z; proj.y++;
		if (proj.x > 0 && proj.x < 2 && proj.y > 0 && proj.y < 2) {
			proj.x = proj.x * fb->width / 2;
			proj.y = proj.y * fb->height / 2;
			processedVertices[i] = proj;
		}
	}
	switch (mode) {
		case MODE_VERTEX:
			for (i = 0; i < model->refMesh->vertexCount; i++)
				drawPoint(processedVertices[i].x, processedVertices[i].y,  'X', fb);
			break;
		case MODE_WIREFRAME:
			drawLine(processedVertices[0], processedVertices[1], fb);
			drawLine(processedVertices[0], processedVertices[2], fb);
			drawLine(processedVertices[2], processedVertices[3], fb);
			drawLine(processedVertices[3], processedVertices[1], fb);
			drawLine(processedVertices[4], processedVertices[5], fb);
			drawLine(processedVertices[4], processedVertices[6], fb);
			drawLine(processedVertices[6], processedVertices[7], fb);
			drawLine(processedVertices[5], processedVertices[7], fb);
			drawLine(processedVertices[0], processedVertices[4], fb);
			drawLine(processedVertices[1], processedVertices[5], fb);
			drawLine(processedVertices[2], processedVertices[6], fb);
			drawLine(processedVertices[3], processedVertices[7], fb);
			break;
		case MODE_SOLID:
			for (i = 0; i < model->refMesh->triCount; i++)
				drawTris(processedVertices[model->refMesh->tris[i].idx1],
					processedVertices[model->refMesh->tris[i].idx2],
					processedVertices[model->refMesh->tris[i].idx3], 
					model->refMesh->tris[i].color, fb);
			break;
			break;
		case MODE_SHADED:
			break;
	}
	
	
	
	free(processedVertices);
	return;
}

void drawLine(vec2 p1, vec2 p2, framebuffer *fb) {
    double dx, dy, dmax, err;
    int i, j, sx, sy;
	
    if (p1.x < p2.x)
        sx = 1;
	else
        sx = -1;
	
	if (p1.y < p2.y)
        sy = 1;
    else
        sy = -1;

    dx = fabs(round(p1.x) - round(p2.x));
    dy = fabs(round(p1.y) - round(p2.y));
    if (dx > dy)
        dmax = dx;
    else
        dmax = dy;
    err = 0;

    i = 0; j = 0;
    printf("Plotting line dx: %f dy: %f dmax: %f\n", dx, dy, dmax);
    while (abs(i) <= dmax) { /* i index moves on major direction */
        //printf("Line step: %d %d ", abs(i), j);
        if(dx > dy) { /* Horizontal */
			drawPoint(round(p1.x + i), round(p1.y + j), '@', fb);
            err += 2*dy;
            if (err > dx) {
                err -= 2*dx;
                j += sy;
            }
			i += sx;
        } else { /* Vertical */
			drawPoint(round(p1.x + j), round(p1.y + i), '@', fb);
            err += 2*dx;
            if (err > dy) {
                err -= 2*dy;
                j += sx;
            }
			i += sy;
        }
    }
	
    return;
}

void drawPoint(int x, int y, char ch, framebuffer *fb) {
	int idx = y * (fb->width) + x; 
	fb->buffer[idx].c = ch;
}

void drawPointColored(int x, int y, char ch, colorRGB color, framebuffer *fb) {
	int idx = y * (fb->width) + x; 
	fb->buffer[idx].c = ch;
	fb->buffer[idx].r = color.r;
	fb->buffer[idx].g = color.g;
	fb->buffer[idx].b = color.b;
}

void drawTris(vec2 p1, vec2 p2, vec2 p3, colorRGB color, framebuffer *fb) {
	vec2 bbTopLeft, bbBottomRight, cndPnt;
	vec2 p1p2, p2p3, p3p1;
	int i, j;
	findBoundingBox(p1, p2, p3, &bbTopLeft, &bbBottomRight);
	bbTopLeft.x = round(bbTopLeft.x); bbTopLeft.y = round(bbTopLeft.y);
	bbBottomRight.x = round(bbBottomRight.x); bbBottomRight.y = round(bbBottomRight.y);
	
	p1p2 = difVec2(&p2, &p1); p2p3 = difVec2(&p3, &p2); p3p1 = difVec2(&p1, &p3);
	for (i = bbTopLeft.y; i <= bbBottomRight.y; i++) {
		for (j = bbTopLeft.x; j <= bbBottomRight.x; j++) {
			cndPnt.y = i; cndPnt.x = j;
			if (detFromVec2(p1p2, difVec2(&cndPnt, &p1)) > 0 &&
				detFromVec2(p2p3, difVec2(&cndPnt, &p2)) > 0 &&
				detFromVec2(p3p1, difVec2(&cndPnt, &p3)) > 0) {
				drawPointColored(j, i, '#', color, fb);
			}
		}
	}
}

void findBoundingBox(vec2 p1, vec2 p2, vec2 p3, vec2 *bbTopLeft, vec2 *bbBottomRight) {
	bbBottomRight->x = p1.x;
	bbTopLeft->x = p1.x;
	if (p2.x > bbBottomRight->x)
		bbBottomRight->x = p2.x;
	if (p2.x < bbTopLeft->x)
		bbTopLeft->x = p2.x;
	if (p3.x > bbBottomRight->x)
		bbBottomRight->x = p3.x;
	if (p3.x < bbTopLeft->x)
		bbTopLeft->x = p3.x;
	bbBottomRight->y = p1.y;
	bbTopLeft->y = p1.y;
	if (p2.y > bbBottomRight->y)
		bbBottomRight->y = p2.y;
	if (p2.y < bbTopLeft->y)
		bbTopLeft->y = p2.y;
	if (p3.y > bbBottomRight->y)
		bbBottomRight->y = p3.y;
	if (p3.y < bbTopLeft->y)
		bbTopLeft->y = p3.y;
	return;
}