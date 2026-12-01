#ifndef MESH_H
#define MESH_H

#include "vec3.h"

typedef struct{unsigned char r, g ,b;} colorRGB;
typedef struct{vec3 a, b, c; colorRGB color;} tri;
typedef struct{tri *tris; int trisCount;} mesh;

#endif