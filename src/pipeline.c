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

#define NEAR_PLANE_Z 0.1
#define PROJ_PLANE_Z 1
#define DEFAULT_CHAR '#'

typedef enum {
	MODE_VERTEX, // only vertices
	MODE_WIREFRAME, // only face edges
	MODE_SOLID, // filled tris
	MODE_FLAT_CHAR, // flat shaded using char ramp
	MODE_FLAT_COLOR // flat shaded using color brightness and fixed char
} renderMode;

char charFromRamp(const char *ramp, const int rampLen, double lightCoef);
vec2 vec3to2(vec3 *v);
vec3 vec4to3(vec4 *v);
vec3 projectPoint(vec3 p, framebuffer *fb);
void drawLine(vec3 p1, vec3 p2, framebuffer *fb);
void drawPoint(int x, int y, double depth, char ch, framebuffer *fb);
void drawPointColored(int x, int y, double depth, char ch, colorRGB color, framebuffer *fb);
void drawTris(vec3 p1, vec3 p2, vec3 p3, char ch, colorRGB color, framebuffer *fb);
void findBoundingBox(vec2 p1, vec2 p2, vec2 p3, vec2 *bbTopLeft, vec2 *bbBottomRight, framebuffer *fb);
vec3 findClipPoint(vec3 p1, vec3 p2, double planeZ);

void renderModel(framebuffer *fb, double *viewMat, model *model, vec4 *lightDir, double ambLight, renderMode mode) {
	colorRGB color; int i, j, inFrontVerts, *inFront;
	vec3 rotVect, tranVect, normalVect, *prevVrtx, *nextVrtx, *vrtx3; vec4 vrtx4, lightRel;
	double transformMat[4][4], tempMat1[4][4], tempMat2[4][4], lightCoef;
	vec3 proj, prevProj, nextProj, *projVerts, *procVerts;
	const char ramp[11] = " .:-=+*#%@"; char ch;
	const int rampLen = sizeof(ramp) - 1;
	inFront = malloc(model->refMesh->vertexCount * sizeof(*inFront));
	if (inFront == NULL) {printf("MEMORY ALLOCATION ERROR!\n"); return;}
	projVerts = malloc(model->refMesh->vertexCount * sizeof(*projVerts)); 
	if (projVerts == NULL) {free(inFront); printf("MEMORY ALLOCATION ERROR!\n"); return;}
	procVerts = malloc(model->refMesh->vertexCount * sizeof(*procVerts));
	if (procVerts == NULL) {free(inFront); free(projVerts); printf("MEMORY ALLOCATION ERROR!\n"); return;}
	
	
	rotVect = model->rotationVector;
	tranVect = model->translationVector;
	
	setIdentityMatrix(&transformMat[0][0]);
	setX3DRotationMatrix(&tempMat1[0][0], rotVect.x);
	multiplyMatrix(&transformMat[0][0],  &tempMat1[0][0], &tempMat2[0][0]);
	setY3DRotationMatrix(&tempMat1[0][0], rotVect.y);
	multiplyMatrix(&tempMat2[0][0],  &tempMat1[0][0], &transformMat[0][0]);
	setZ3DRotationMatrix(&tempMat1[0][0], rotVect.z);	
	multiplyMatrix(&transformMat[0][0], &tempMat1[0][0], &tempMat2[0][0]);
	
	/* Translation (Model -> World coordinates) */
	tempMat2[0][3] = tranVect.x;
	tempMat2[1][3] = tranVect.y;
	tempMat2[2][3] = tranVect.z;
	
	/* (World -> Camera coordinates) */
	multiplyMatrix(viewMat, &tempMat2[0][0], &transformMat[0][0]);
	for (i = 0; i < model->refMesh->vertexCount; i++) {
		/* Model -> View */
		vrtx3 = &(model->refMesh->vertices[i]);
		vrtx4.x = vrtx3->x; vrtx4.y = vrtx3->y;
		vrtx4.z = vrtx3->z; vrtx4.w = 1;
		vrtx4 = matrixByVector(&transformMat[0][0], &vrtx4);
		procVerts[i] = vec4to3(&vrtx4);
		if (vrtx4.z > NEAR_PLANE_Z) {
			inFront[i] = 1;
			/* View -> Projection */
			projVerts[i] = projectPoint(vec4to3(&vrtx4), fb);
		} else {
			inFront[i] = 0;
			projVerts[i].x = 0; projVerts[i].y = 0; projVerts[i].z = 0;
		}
	}
	lightRel = matrixByVector(viewMat, lightDir);
	switch (mode) {
		case MODE_VERTEX:
			for (i = 0; i < model->refMesh->vertexCount; i++)
				drawPoint(projVerts[i].x, projVerts[i].y, 0, 'X', fb);
			break;
		case MODE_WIREFRAME:
			drawLine(projVerts[0], projVerts[1], fb);
			drawLine(projVerts[0], projVerts[2], fb);
			drawLine(projVerts[2], projVerts[3], fb);
			drawLine(projVerts[3], projVerts[1], fb);
			drawLine(projVerts[4], projVerts[5], fb);
			drawLine(projVerts[4], projVerts[6], fb);
			drawLine(projVerts[6], projVerts[7], fb);
			drawLine(projVerts[5], projVerts[7], fb);
			drawLine(projVerts[0], projVerts[4], fb);
			drawLine(projVerts[1], projVerts[5], fb);
			drawLine(projVerts[2], projVerts[6], fb);
			drawLine(projVerts[3], projVerts[7], fb);
			break;
		case MODE_SOLID:
			for (i = 0; i < model->refMesh->triCount; i++) {
				prevVrtx = NULL; vrtx3 = NULL; nextVrtx = NULL;
				inFrontVerts = inFront[model->refMesh->tris[i].idx[0]] +
					inFront[model->refMesh->tris[i].idx[1]] +
					inFront[model->refMesh->tris[i].idx[2]];
				switch (inFrontVerts) {
					case 1:
						for (j = 0; j < 3; j++) {
							if (inFront[model->refMesh->tris[i].idx[j]] == 1) {
								prevVrtx = &procVerts[model->refMesh->tris[i].idx[(j+2)%3]];
								vrtx3 = &procVerts[model->refMesh->tris[i].idx[j]];
								proj = projVerts[model->refMesh->tris[i].idx[j]];
								nextVrtx = &procVerts[model->refMesh->tris[i].idx[(j+1)%3]];
							}
						}
						drawTris(projectPoint(findClipPoint(*vrtx3, *prevVrtx, NEAR_PLANE_Z), fb),
							proj, projectPoint(findClipPoint(*vrtx3, *nextVrtx, NEAR_PLANE_Z), fb),
							DEFAULT_CHAR, model->refMesh->tris[i].color, fb);
						break;
					case 2:
						for (j = 0; j < 3; j++) {
							if (inFront[model->refMesh->tris[i].idx[j]] == 0) {
								prevVrtx = &procVerts[model->refMesh->tris[i].idx[(j+2)%3]];
								prevProj = projVerts[model->refMesh->tris[i].idx[(j+2)%3]];
								vrtx3 = &procVerts[model->refMesh->tris[i].idx[j]];
								nextVrtx = &procVerts[model->refMesh->tris[i].idx[(j+1)%3]];
								nextProj = projVerts[model->refMesh->tris[i].idx[(j+1)%3]];
							}
						}
						proj = projectPoint(findClipPoint(*nextVrtx, *vrtx3, NEAR_PLANE_Z), fb);
						drawTris(proj, nextProj, prevProj, DEFAULT_CHAR, model->refMesh->tris[i].color, fb);
						
						drawTris(prevProj, projectPoint(findClipPoint(*prevVrtx, *vrtx3, NEAR_PLANE_Z), fb),
							proj, DEFAULT_CHAR, model->refMesh->tris[i].color, fb);
						break;
					case 3:
						drawTris(projVerts[model->refMesh->tris[i].idx[0]],
							projVerts[model->refMesh->tris[i].idx[1]],
							projVerts[model->refMesh->tris[i].idx[2]], 
							DEFAULT_CHAR, model->refMesh->tris[i].color, fb);
						break;
				}
			}
			break;
		case MODE_FLAT_CHAR:
			for (i = 0; i < model->refMesh->triCount; i++) {
				normalVect = normalizeVec3(crossVec3(difVec3(&procVerts[model->refMesh->tris[i].idx[1]], &procVerts[model->refMesh->tris[i].idx[0]]),
					difVec3(&procVerts[model->refMesh->tris[i].idx[2]], &procVerts[model->refMesh->tris[i].idx[0]])));					
				lightCoef = dotVec3(normalVect, vec4to3(&lightRel));
				if (lightCoef < 0) lightCoef = 0;
				lightCoef += ambLight;
				ch = charFromRamp(&ramp[0], rampLen, lightCoef);
				drawTris(projVerts[model->refMesh->tris[i].idx[0]],
					projVerts[model->refMesh->tris[i].idx[1]],
					projVerts[model->refMesh->tris[i].idx[2]], 
					ch, model->refMesh->tris[i].color, fb);
			}
			break;
		case MODE_FLAT_COLOR:
			for (i = 0; i < model->refMesh->triCount; i++) {
				normalVect = normalizeVec3(crossVec3(difVec3(&procVerts[model->refMesh->tris[i].idx[1]], &procVerts[model->refMesh->tris[i].idx[0]]),
					difVec3(&procVerts[model->refMesh->tris[i].idx[2]], &procVerts[model->refMesh->tris[i].idx[0]])));					
				lightCoef = dotVec3(normalVect, vec4to3(&lightRel));
				if (lightCoef < 0) lightCoef = 0;
				lightCoef += ambLight;
				if (lightCoef > 1) lightCoef = 1;
				color.r = model->refMesh->tris[i].color.r*lightCoef;
				color.g = model->refMesh->tris[i].color.g*lightCoef;
				color.b = model->refMesh->tris[i].color.b*lightCoef;
				drawTris(projVerts[model->refMesh->tris[i].idx[0]],
					projVerts[model->refMesh->tris[i].idx[1]],
					projVerts[model->refMesh->tris[i].idx[2]], 
					DEFAULT_CHAR, color, fb);
			}
			break;
	}
	free(inFront);
	free(projVerts);
	free(procVerts);
	return;
}

char charFromRamp(const char *ramp, const int rampLen, double lightCoef) {
	if (lightCoef < 0) lightCoef = 0;
	else if (lightCoef > 1) lightCoef = 1;
	return ramp[(int)round(lightCoef * (rampLen - 1))];
}

vec2 vec3to2(vec3 *v) {
	vec2 out;
	out.x = v->x; out.y = v->y;
	return out;
}

vec3 vec4to3(vec4 *v) {
	vec3 out;
	out.x = v->x; out.y = v->y; out.z = v->z;
	return out;
}

vec3 projectPoint(vec3 vrtx, framebuffer *fb) {
	vec3 proj;
	proj.x = vrtx.x * PROJ_PLANE_Z / vrtx.z; proj.x++;
	proj.y = vrtx.y * PROJ_PLANE_Z / vrtx.z; proj.y++;
	proj.x = proj.x * fb->width / 2;
	proj.y = proj.y * fb->height / 2;
	proj.z = 1 / vrtx.z;
	return proj;
}

void drawLine(vec3 p1, vec3 p2, framebuffer *fb) {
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
    while (abs(i) <= dmax) { /* i index moves on major direction */
        //printf("Line step: %d %d ", abs(i), j);
        if(dx > dy) { /* Horizontal */
			drawPoint(round(p1.x + i), round(p1.y + j), 0, '@', fb);
            err += 2*dy;
            if (err > dx) {
                err -= 2*dx;
                j += sy;
            }
			i += sx;
        } else { /* Vertical */
			drawPoint(round(p1.x + j), round(p1.y + i), 0, '@', fb);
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

void drawPoint(int x, int y, double depth, char ch, framebuffer *fb) {
	if (x >= 0 && x < fb->width && y >= 0 && y < fb->height) {
		int idx = y * (fb->width) + x;
		if (depth >= fb->depthBuffer[idx]) {
			fb->depthBuffer[idx] = depth;
			fb->buffer[idx].c = ch;
		}
	}
	return;
}

void drawPointColored(int x, int y, double depth, char ch, colorRGB color, framebuffer *fb) {
	if (x >= 0 && x < fb->width && y >= 0 && y < fb->height) {
		int idx = y * (fb->width) + x; 
		if (depth > fb->depthBuffer[idx]) {
			fb->depthBuffer[idx] = depth;
			fb->buffer[idx].c = ch;
			fb->buffer[idx].r = color.r;
			fb->buffer[idx].g = color.g;
			fb->buffer[idx].b = color.b;
		}
	}
}

void drawTris(vec3 p1, vec3 p2, vec3 p3, char ch, colorRGB color, framebuffer *fb) {
	vec2 bbTopLeft, bbBottomRight, cndPnt;
	vec2 p1p2, p2p3, p3p1, p1v2, p2v2, p3v2;
	int i, j;
	double det1, det2, det3, invZ, area;
	p1v2 = vec3to2(&p1); p2v2 = vec3to2(&p2); p3v2 = vec3to2(&p3);
	findBoundingBox(p1v2, p2v2, p3v2, &bbTopLeft, &bbBottomRight, fb);
	bbTopLeft.x = round(bbTopLeft.x); bbTopLeft.y = round(bbTopLeft.y);
	bbBottomRight.x = round(bbBottomRight.x); bbBottomRight.y = round(bbBottomRight.y);
	
	p1p2 = difVec2(&p2v2, &p1v2); p2p3 = difVec2(&p3v2, &p2v2); p3p1 = difVec2(&p1v2, &p3v2);
	area = detFromVec2(p1p2, difVec2(&p3v2, &p1v2));
	if (area != 0) {
		for (i = bbTopLeft.y; i <= bbBottomRight.y; i++) {
			for (j = bbTopLeft.x; j <= bbBottomRight.x; j++) {
				cndPnt.y = i; cndPnt.x = j;
				det1 = detFromVec2(p2p3, difVec2(&cndPnt, &p2v2));
				det2 = detFromVec2(p3p1, difVec2(&cndPnt, &p3v2));
				det3 = detFromVec2(p1p2, difVec2(&cndPnt, &p1v2));
				if (det1 >= 0 && det2 >= 0 && det3 >= 0) {
					invZ = (det1 * p1.z + det2 * p2.z + det3 * p3.z) / area;
					drawPointColored(j, i, invZ, ch, color, fb);
				}
			}
		}
	}
	return;
}

void findBoundingBox(vec2 p1, vec2 p2, vec2 p3, vec2 *bbTopLeft, vec2 *bbBottomRight, framebuffer *fb) {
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
	if (bbTopLeft->x < 0) bbTopLeft->x = 0;
	if (bbBottomRight->x > fb->width - 1) bbBottomRight->x = fb->width - 1;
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
	if (bbTopLeft->y < 0) bbTopLeft->y = 0;
	if (bbBottomRight->y > fb->height - 1) bbBottomRight->y = fb->height - 1;
	return;
}

vec3 findClipPoint(vec3 p1, vec3 p2, double planeZ) {
	double distP1P2, distP1Z;
	vec3 out;
	distP1P2 = fabs(p1.z - p2.z);
	distP1Z = fabs(p1.z - planeZ);
	out.z = planeZ;
	out.y = p1.y + (p2.y - p1.y) * (distP1Z / distP1P2);
	out.x = p1.x + (p2.x - p1.x) * (distP1Z / distP1P2);
	return out;
}