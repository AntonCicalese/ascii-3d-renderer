#include <math.h>

typedef struct {
	double x, y, z;
} vec3;

vec3 difVec3(vec3 *v1, vec3 *v2);
vec3 cross(vec3 v1, vec3 v2);
vec3 normalizeVec3(vec3 input);
double lenVec3(vec3 input);

vec3 difVec3(vec3 *v1, vec3 *v2) {
	vec3 out;
	out.x = v2->x - v1->x;
	out.y = v2->y - v1->y;
	out.z = v2->z - v1->z;
	return out;
}

double dotVec3(vec3 v1, vec3 v2) {
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

vec3 crossVec3(vec3 v1, vec3 v2) {
	vec3 out;
	out.x = v1.y*v2.z - v2.y*v1.z;
	out.y = -(v1.x*v2.z - v2.x*v1.z);
	out.z = v1.x*v2.y - v2.x*v1.y;
	return out;
}

vec3 normalizeVec3(vec3 input) {
	vec3 out; double len = lenVec3(input);
	out.x = input.x / len;
	out.y = input.y / len;
	out.z = input.z / len;
	return out;
}

double lenVec3(vec3 input) {
	return sqrt(input.x*input.x + input.y*input.y + input.z*input.z);
}