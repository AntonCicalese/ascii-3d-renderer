#include "vec2.h"

#define MAT_SIZE 2

double detFromVec2(vec2 v1, vec2 v2) {
	return v1.x*v2.y - v2.x*v1.y;
}