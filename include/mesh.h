#ifndef MESH_H
#define MESH_H

#include "vec3.h"

typedef struct{unsigned char r, g ,b;} colorRGB;
typedef struct{vec3 *v1, *v2, *v3; colorRGB color;} tri;
typedef struct{ vec3 *vertices; int vertexCount; tri *tris; int trisCount;} mesh;

#endif
