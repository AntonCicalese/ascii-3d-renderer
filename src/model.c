#include "mesh.h"
#include "vec3.h"

typedef struct{
	mesh *refMesh;
	vec3 translationVector; /* Translation of the local origin in world coordinates*/
	vec3 rotationVector; /* Rotation of the vertices around local origin */
} model;
