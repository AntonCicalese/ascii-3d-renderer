#ifndef MESH_H
#define MESH_H

#include "vec3.h"
#include "colorRGB.h"

typedef struct{int idx1, idx2, idx3; colorRGB color;} tri;
typedef struct{ vec3 *vertices; int vertexCount; tri *tris; int triCount;} mesh;

#endif
