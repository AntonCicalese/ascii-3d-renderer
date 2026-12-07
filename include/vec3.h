#ifndef VEC3_H
#define VEC3_H

#include <math.h>

typedef struct {double x, y, z;} vec3;

vec3 difVec3(vec3 *v1, vec3 *v2);
double dotVec3(vec3 v1, vec3 v2);
vec3 crossVec3(vec3 v1, vec3 v2);
vec3 normalizeVec3(vec3 input);
double lenVec3(vec3 input);

#endif