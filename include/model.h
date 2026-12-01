#ifndef MODEL_H
#define MODEL_H

#include "mesh.h"
#include "vec3.h"

typedef struct{mesh *refMesh; vec3 translationVector; vec3 rotationVector;} model;

#endif