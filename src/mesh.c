#include "vec3.h"
#include "colorRGB.h"

typedef struct{
	int idx[3];
	colorRGB color;
} tri;

typedef struct{
	vec3 *vertices;
	int vertexCount;
	tri *tris;
	int triCount;
} mesh;
