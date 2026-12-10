#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <string.h>
#include <math.h>
#include "pipeline.h"
#include "framebuffer.h"
#include "camera.h"
#include "mesh.h"
#include "model.h"
#include "vec3.h"
#include "vec4.h"
#include "mat4.h"

#define PI 3.14159265358979323846

#define X_MODEL_ROT 0//.03
#define Y_MODEL_ROT 0//.0654
#define Z_MODEL_ROT 0//.0654

#define ORBIT_CAM_DIST 4
#define AMBIENT_LIGHT 0.1 /* Range from 0 to 1 */

#define FRAME_RATE 30
#define WIDTH 120
#define HEIGHT 60
/*Remember to divide the height by 2 due to character height*/

#define TORUS_U 16  /* segments around the big circle */
#define TORUS_V 8   /* segments around the tube */

void renderFrame(framebuffer *fb, camera *camera, vec4 *lightDir, double ambLight, model *models, int modelsSize, renderMode mode);
void updateCameraOrbitalPosition(camera *camera, vec3 camRot, double distance);
void generateTestCube(mesh *m);
void generateTestTorus(mesh *m);
void generateTestStar(mesh *m);

int main(int argc, char **argv) {
	struct termios oldTerm;
	struct termios newTerm;
	char lastInCh = ' ', inCh;
	framebuffer fBuffer; int bufferWidth, bufferHeight;
	camera camera; vec3 camPos, camRot, orbitRot, tVec, rVec; vec4 lightDir, camTran;
	model *models;
	int modelsSize = 0, time = 0, running = 1, freecamFlag = 0;
	double xModelRot = X_MODEL_ROT, yModelRot = Y_MODEL_ROT, zModelRot = Z_MODEL_ROT;
	renderMode mode = MODE_VERTEX;
	if (argc != 4 && argc != 7) {
		printf("Error, not enough arguments!\n");
	} else {
		
		/* Argument read*/
		switch (argv[2][0]-'0') {
			case 0:
				mode = MODE_VERTEX;
				break;
			case 1:
				mode = MODE_WIREFRAME;
				break;
			case 2:
				mode = MODE_SOLID;
				break;
			case 3:
				mode = MODE_FLAT_CHAR;
				break;
			case 4:
				mode = MODE_FLAT_COLOR;
				break;
		}
		if (strcmp(argv[3], "--freecam") == 0) {
			freecamFlag = 1;
		} else if (strcmp(argv[3], "--orbit") == 0) {
			freecamFlag = 0;
		}
		if (argc == 7) {
			xModelRot = atof(argv[4]);
			yModelRot = atof(argv[5]);
			zModelRot = atof(argv[6]);
		}
		
		models = malloc(1 * sizeof(*models));
		if (strcmp(argv[1], "cube") == 0) {
			/* TEST CUBE */
			mesh cubeMesh; generateTestCube(&cubeMesh);
			if(cubeMesh.triCount == 0){printf("Error generating cube mesh!\n"); return 1;}
			model cubeModel; cubeModel.refMesh = &cubeMesh;
			tVec.x=0; tVec.y=0; tVec.z=0;
			rVec.x=0; rVec.y=0; rVec.z=0;
			cubeModel.translationVector = tVec;
			cubeModel.rotationVector = rVec;
			models[0] = cubeModel;
			modelsSize++;
		} else if (strcmp(argv[1], "torus") == 0) {
			/* TEST TORUS */
			mesh torusMesh; generateTestTorus(&torusMesh);
			if(torusMesh.triCount == 0){printf("Error generating cube mesh!\n"); return 1;}
			model torusModel; torusModel.refMesh = &torusMesh;
			tVec.x=0; tVec.y=0; tVec.z=0;
			rVec.x=0; rVec.y=0; rVec.z=0;
			torusModel.translationVector = tVec;
			torusModel.rotationVector = rVec;
			models[0] = torusModel;
			modelsSize++;
		} else if (strcmp(argv[1], "star") == 0) {
			/* TEST STAR */
			mesh starMesh; generateTestStar(&starMesh);
			if(starMesh.triCount == 0){printf("Error generating cube mesh!\n"); return 1;}
			model starModel; starModel.refMesh = &starMesh;
			tVec.x=0; tVec.y=0; tVec.z=0;
			rVec.x=0; rVec.y=0; rVec.z=0;
			starModel.translationVector = tVec;
			starModel.rotationVector = rVec;
			models[0] = starModel;
			modelsSize++;
		}
		if (modelsSize == 0) {
			printf("Invalid model!\n");
			free(models);
			return 1;
		}
		
		/* Terminal control termios configuration */
		if (tcgetattr(STDIN_FILENO, &oldTerm) == -1) {
			printf("tcgetattr error");
			free(models);
			return 1;
		}
		newTerm = oldTerm;
		/* newTerm configuration */
		newTerm.c_lflag &= ~(ICANON | ECHO);
		newTerm.c_cc[VMIN] = 0; /* Minimum amount of bytes before read() returns */
		newTerm.c_cc[VTIME] = 0; /* Time before read() returns */
		if (tcsetattr(STDIN_FILENO, TCSANOW, &newTerm) == -1) {
			printf("tcsetattr error");
			free(models);
			return 1;
		}
		
		bufferWidth = WIDTH;
		bufferHeight = HEIGHT;
		
		/* CAMERA */
		camPos.x = 0; camPos.y = 0; camPos.z = 0;
		camera.pos = camPos;
		camRot.x = 0; camRot.y = 0; camRot.z = 0;
		setIdentityMatrix(&(camera.rot[0][0]));
		rotateCameraLocal(&camera, camRot);
		
		/* GLOBAL LIGHT (length must be 1) */
		lightDir.x = 0; lightDir.y = 0; lightDir.z = 1; lightDir.w = 0;
		
		printf("\033[2J\033[?25l"); /* clear and hide cursor */
		orbitRot.x = 0; orbitRot.y = 0; orbitRot.z = 0;
		updateCameraOrbitalPosition(&camera, orbitRot, ORBIT_CAM_DIST);
		while(running) {
			/* Terminal control */
			lastInCh = ' ';
			while(read(STDIN_FILENO, &inCh, 1) == 1) {
				lastInCh = inCh;
			}
			if (lastInCh == 27) {
				running = 0;
			}
			if (freecamFlag)
				switch (lastInCh) {
					case 'w':
						camTran.x = 0; camTran.y = 0;
						camTran.z = 0.1; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'a':
						camTran.x = -0.1; camTran.y = 0;
						camTran.z = 0; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 's':
						camTran.x = 0; camTran.y = 0;
						camTran.z = -0.1; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'd':
						camTran.x = 0; camTran.y = 0;
						camTran.z = 0.1; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'q':
						camTran.x = 0; camTran.y = 0.1;
						camTran.z = 0; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'e':
						camTran.x = 0; camTran.y = -0.1;
						camTran.z = 0; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'i':
						camRot.x = 0.0174; camRot.y = 0; camRot.z = 0;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'j':
						camRot.x = 0; camRot.y = -0.0174; camRot.z = 0;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'k':
						camRot.x = -0.0174; camRot.y = 0; camRot.z = 0;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'l':
						camRot.x = 0; camRot.y = 0.0174; camRot.z = 0;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'u':
						camRot.x = 0; camRot.y = 0; camRot.z = -0.0174;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'o':
						camRot.x = 0; camRot.y = 0; camRot.z = 0.0174;
						rotateCameraLocal(&camera, camRot);
						break;
					default:
						printf("%c", inCh);
				}
			else {
				switch (lastInCh) {
					case 'w':
						camRot.x = -PI/360*5; camRot.y = 0; camRot.z = 0;
						orbitRot.x += camRot.x;
						while (orbitRot.x <= -2*PI)
							orbitRot.x += 2*PI;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'a':
						camRot.x = 0; camRot.y = PI/360*5 * cos(orbitRot.x); camRot.z = -PI/360*5 * sin(orbitRot.x);
						orbitRot.y -= PI/360*5;
						while (orbitRot.y >= 2*PI)
							orbitRot.y -= 2*PI;
						rotateCameraLocal(&camera, camRot);
						break;
					case 's':
						camRot.x = PI/360*5; camRot.y = 0; camRot.z = 0;
						orbitRot.x += PI/360*5;
						
						while (orbitRot.x >= 2*PI)
							orbitRot.x -= 2*PI;
						rotateCameraLocal(&camera, camRot);
						break;
					case 'd':
						camRot.x = 0; camRot.y = -PI/360*5 * cos(orbitRot.x); camRot.z = PI/360*5 * sin(orbitRot.x);
						orbitRot.y -= -PI/360*5;
						while (orbitRot.y <= -2*PI)
							orbitRot.y += 2*PI;
						rotateCameraLocal(&camera, camRot);
						break;
				}
				updateCameraOrbitalPosition(&camera, orbitRot, ORBIT_CAM_DIST);
			}
			/* Frame generation */
			newBuffer(&fBuffer, bufferWidth, bufferHeight);
			models[0].rotationVector.x += xModelRot;
			models[0].rotationVector.y += yModelRot;
			models[0].rotationVector.z += zModelRot;
			renderFrame(&fBuffer, &camera, &lightDir, AMBIENT_LIGHT, models, modelsSize, mode);
			printBuffer(&fBuffer);
			deleteBuffer(&fBuffer);
			printf("\033[H");
			usleep(1000000/FRAME_RATE);
			time++;
		}
		
		if (tcsetattr(STDIN_FILENO, TCSANOW, &oldTerm) == -1) {
			printf("tcsetattr error");
			free(models);
			return 1;
		}
		free(models);
		printf("\033[2J\033[?25h"); /* clear and show cursor */
	}
	return 0;
}

void renderFrame(framebuffer *fb, camera *camera, vec4 *lightDir, double ambLight, model *models, int modelsSize, renderMode mode) {
	double viewMat[4][4];
	getViewMatrix(camera, &viewMat[0][0]);
	int i;
	for (i = 0; i < modelsSize; i++) {
		renderModel(fb, &viewMat[0][0], &models[i], lightDir, ambLight, mode);
	}
	return;
}

void updateCameraOrbitalPosition(camera *camera, vec3 orbitRot, double distance) {
	camera->pos.x = sin(orbitRot.y) * cos(orbitRot.x) * distance;
	camera->pos.y = sin(orbitRot.x) * distance;
	camera->pos.z = -cos(orbitRot.y) * cos(orbitRot.x) * distance;
	return;
}
/*
	TEST SHAPES
*/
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

    /* front faces: counterclockwise as seen from outside */
    static const struct { int a, b, c; colorRGB color; } faces[12] = {
        /* front (z = -1): red */
        {0, 5, 4, {255,   0,   0}}, {0, 1, 5, {255,   0,   0}},
        /* back (z = +1): green */
        {2, 6, 7, {  0, 255,   0}}, {2, 7, 3, {  0, 255,   0}},
        /* left (x = -1): blue */
        {0, 6, 2, {  0,   0, 255}}, {0, 4, 6, {  0,   0, 255}},
        /* right (x = +1): yellow */
        {1, 3, 7, {255, 255,   0}}, {1, 7, 5, {255, 255,   0}},
        /* down (y = -1): magenta */
        {0, 3, 1, {255,   0, 255}}, {0, 2, 3, {255,   0, 255}},
        /* up (y = +1): cyan */
        {4, 5, 7, {  0, 255, 255}}, {4, 7, 6, {  0, 255, 255}}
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
        m->triCount = 0;
        return;
    }

    for (i = 0; i < 8; i++) {
        v[i].x = verts[i][0];
        v[i].y = verts[i][1];
        v[i].z = verts[i][2];
    }

    for (i = 0; i < 12; i++) {
        t[i].idx[0] = faces[i].a;
        t[i].idx[1] = faces[i].b;
        t[i].idx[2] = faces[i].c;
        t[i].color = faces[i].color;
    }

    m->vertices = v;
    m->vertexCount = 8;
    m->tris = t;
    m->triCount = 12;
}

void generateTestTorus(mesh *m) {
    const double R = 1.2;  /* distance from center to tube center */
    const double r = 0.5;  /* tube radius */
    static const colorRGB palette[2] = {{255, 140, 0}, {0, 200, 255}};

    int i, j, n;
    int vCount = TORUS_U * TORUS_V;
    int tCount = TORUS_U * TORUS_V * 2;
    double u, w, ring;
    vec3 *v = malloc(vCount * sizeof(vec3));
    tri *t = malloc(tCount * sizeof(tri));

    if (v == NULL || t == NULL) {
        free(v);
        free(t);
        m->vertices = NULL;
        m->vertexCount = 0;
        m->tris = NULL;
        m->triCount = 0;
        return;
    }

    /* vertex (i, j) is stored at index i * TORUS_V + j */
    for (i = 0; i < TORUS_U; i++) {
        u = 2 * PI * i / TORUS_U;
        for (j = 0; j < TORUS_V; j++) {
            w = 2 * PI * j / TORUS_V;
            ring = R + r * cos(w);
            v[i * TORUS_V + j].x = ring * cos(u);
            v[i * TORUS_V + j].y = r * sin(w);
            v[i * TORUS_V + j].z = ring * sin(u);
        }
    }

    /* each grid cell becomes two triangles, indices wrap around */
    n = 0;
    for (i = 0; i < TORUS_U; i++) {
        int i2 = (i + 1) % TORUS_U;
        for (j = 0; j < TORUS_V; j++) {
            int j2 = (j + 1) % TORUS_V;
            int a = i  * TORUS_V + j;
            int b = i2 * TORUS_V + j;
            int c = i2 * TORUS_V + j2;
            int d = i  * TORUS_V + j2;
            colorRGB col = palette[(i + j) % 2];

            t[n].idx[0] = a; t[n].idx[1] = b; t[n].idx[2] = d;
            t[n].color = col;
            n++;
            t[n].idx[0] = b; t[n].idx[1] = c; t[n].idx[2] = d;
            t[n].color = col;
            n++;
        }
    }

    m->vertices = v;
    m->vertexCount = vCount;
    m->tris = t;
    m->triCount = tCount;
}

void generateTestStar(mesh *m) {
    const double t = 1.6180339887498949;   /* golden ratio */
    const double baseRadius = 1.0;         /* the inner body */
    const double spikeRadius = 2.2;        /* tip distance from the center */

    static const double base[12][3] = {
        {-1,  t,  0}, { 1,  t,  0}, {-1, -t,  0}, { 1, -t,  0},
        { 0, -1,  t}, { 0,  1,  t}, { 0, -1, -t}, { 0,  1, -t},
        { t,  0, -1}, { t,  0,  1}, {-t,  0, -1}, {-t,  0,  1}
    };

    static const int faces[20][3] = {
        {0, 11, 5}, {0, 5, 1},  {0, 1, 7},  {0, 7, 10}, {0, 10, 11},
        {1, 5, 9},  {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4},  {3, 4, 2},  {3, 2, 6},  {3, 6, 8},  {3, 8, 9},
        {4, 9, 5},  {2, 4, 11}, {6, 2, 10}, {8, 6, 7},  {9, 8, 1}
    };

    static const colorRGB palette[6] = {
        {255,  60,  60}, {255, 160,   0}, {240, 230,  40},
        { 60, 220,  90}, { 60, 160, 255}, {200,  90, 255}
    };

    int i, k, n, a, b, tmp;
    double len, cx, cy, cz, e1x, e1y, e1z, e2x, e2y, e2z, nx, ny, nz;
    vec3 *v = malloc(32 * sizeof(vec3));
    tri *tr = malloc(60 * sizeof(tri));

    if (v == NULL || tr == NULL) {
        free(v);
        free(tr);
        m->vertices = NULL;
        m->vertexCount = 0;
        m->tris = NULL;
        m->triCount = 0;
        return;
    }

    /* vertices 0..11: the inner icosahedron */
    for (i = 0; i < 12; i++) {
        len = sqrt(base[i][0] * base[i][0] + base[i][1] * base[i][1] + base[i][2] * base[i][2]);
        v[i].x = base[i][0] / len * baseRadius;
        v[i].y = base[i][1] / len * baseRadius;
        v[i].z = base[i][2] / len * baseRadius;
    }

    /* vertices 12..31: one spike tip per face, pushed out along the face centroid */
    for (i = 0; i < 20; i++) {
        cx = v[faces[i][0]].x + v[faces[i][1]].x + v[faces[i][2]].x;
        cy = v[faces[i][0]].y + v[faces[i][1]].y + v[faces[i][2]].y;
        cz = v[faces[i][0]].z + v[faces[i][1]].z + v[faces[i][2]].z;
        len = sqrt(cx * cx + cy * cy + cz * cz);
        v[12 + i].x = cx / len * spikeRadius;
        v[12 + i].y = cy / len * spikeRadius;
        v[12 + i].z = cz / len * spikeRadius;
    }

    /* each face becomes 3 triangles that meet at its tip */
    n = 0;
    for (i = 0; i < 20; i++) {
        for (k = 0; k < 3; k++) {
            a = faces[i][k];
            b = faces[i][(k + 1) % 3];
            tr[n].idx[0] = a;
            tr[n].idx[1] = b;
            tr[n].idx[2] = 12 + i;
            tr[n].color = palette[i % 6];
            n++;
        }
    }

    /* enforce the cube's winding: cross(e1, e2) must point INWARD.
       The star is centered on the origin, so the triangle centroid points
       outward. If the normal agrees with it, swap two indices. */
    for (i = 0; i < 60; i++) {
        e1x = v[tr[i].idx[1]].x - v[tr[i].idx[0]].x;
        e1y = v[tr[i].idx[1]].y - v[tr[i].idx[0]].y;
        e1z = v[tr[i].idx[1]].z - v[tr[i].idx[0]].z;
        e2x = v[tr[i].idx[2]].x - v[tr[i].idx[0]].x;
        e2y = v[tr[i].idx[2]].y - v[tr[i].idx[0]].y;
        e2z = v[tr[i].idx[2]].z - v[tr[i].idx[0]].z;
        nx = e1y * e2z - e1z * e2y;
        ny = e1z * e2x - e1x * e2z;
        nz = e1x * e2y - e1y * e2x;
        cx = v[tr[i].idx[0]].x + v[tr[i].idx[1]].x + v[tr[i].idx[2]].x;
        cy = v[tr[i].idx[0]].y + v[tr[i].idx[1]].y + v[tr[i].idx[2]].y;
        cz = v[tr[i].idx[0]].z + v[tr[i].idx[1]].z + v[tr[i].idx[2]].z;
        if (nx * cx + ny * cy + nz * cz > 0) {
            tmp = tr[i].idx[1];
            tr[i].idx[1] = tr[i].idx[2];
            tr[i].idx[2] = tmp;
        }
    }

    m->vertices = v;
    m->vertexCount = 32;
    m->tris = tr;
    m->triCount = 60;
}
