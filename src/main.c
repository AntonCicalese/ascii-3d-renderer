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

#define ORBIT_CAM_DIST 4
#define AMBIENT_LIGHT 0.1 // Range from 0 to 1

#define FRAME_RATE 30
#define WIDTH 120
#define HEIGHT 60
/*Remember to divide the height by 2 due to character height*/

void renderFrame(framebuffer *fb, camera *camera, vec4 *lightDir, double ambLight, model *models, int modelsSize, renderMode mode);
void updateCameraOrbitalPosition(camera *camera, vec3 camRot, double distance);
void generateTestCube(mesh *m);
void generateTestTorus(mesh *m);

int main(int argc, char **argv) {
	struct termios oldTerm;
	struct termios newTerm;
	char lastInCh = ' ', inCh;
	framebuffer fBuffer; int bufferWidth, bufferHeight;
	camera camera; vec3 camPos, camRot, orbitRot, tVec, rVec; vec4 lightDir, camTran;
	model *models;
	int modelsSize = 0;
	int time = 0, running = 1, freecamFlag = 0;
	renderMode mode = MODE_VERTEX;
	if (argc < 3) {
		printf("Error, not enough arguments!\n");
	} else {
		/* Argument read*/
		switch (argv[1][0]-'0') {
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
		if (strcmp(argv[2], "--freecam") == 0) {
			freecamFlag = 1;
		} else if (strcmp(argv[2], "--orbit") == 0) {
			freecamFlag = 0;
		}
		/* Terminal control termios configuration */
		if (tcgetattr(STDIN_FILENO, &oldTerm) == -1) {
			printf("tcgetattr error");
			return 1;
		}
		newTerm = oldTerm;
		/* newTerm configuration */
		newTerm.c_lflag &= ~(ICANON | ECHO);
		newTerm.c_cc[VMIN] = 0; /* Minimum amount of bytes before read() returns */
		newTerm.c_cc[VTIME] = 0; /* Time before read() returns */
		if (tcsetattr(STDIN_FILENO, TCSANOW, &newTerm) == -1) {
			printf("tcsetattr error");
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
		
		models = malloc(1 * sizeof(*models));
		/* TEST CUBE */
		/*mesh cubeMesh; generateTestCube(&cubeMesh);
		if(cubeMesh.triCount == 0){printf("Error generating cube mesh!\n"); return 1;}
		model cubeModel; cubeModel.refMesh = &cubeMesh;
		tVec.x=0; tVec.y=0; tVec.z=0;
		rVec.x=0; rVec.y=0; rVec.z=0;
		cubeModel.translationVector = tVec;
		cubeModel.rotationVector = rVec;
		models[0] = cubeModel;
		modelsSize++;*/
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
						camTran.x = 0.1; camTran.y = 0;
						camTran.y = 0; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'q':
						camTran.x = 0; camTran.y = 0;
						camTran.y = 0.1; camTran.w = 0;
						moveCameraLocal(&camera, camTran);
						break;
					case 'e':
						camTran.x = 0; camTran.y = 0;
						camTran.y = -0.1; camTran.w = 0;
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
			models[0].rotationVector.x += 0.0981;
			//models[0].rotationVector.y += 0.0654;
			//models[0].rotationVector.z += 0.0654;
			renderFrame(&fBuffer, &camera, &lightDir, AMBIENT_LIGHT, models, modelsSize, mode);
			printBuffer(&fBuffer);
			deleteBuffer(&fBuffer);
			printf("\033[H");
			usleep(1000000/FRAME_RATE);
			time++;
		}
		
		if (tcsetattr(STDIN_FILENO, TCSANOW, &oldTerm) == -1) {
			printf("tcsetattr error");
			return 1;
		}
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

#ifndef PI
#define PI 3.14159265358979323846
#endif

#define TORUS_U 16  /* segments around the big circle */
#define TORUS_V 8   /* segments around the tube */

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