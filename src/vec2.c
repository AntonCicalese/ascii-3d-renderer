typedef struct {
	double x, y;
} vec2;

vec2 difVec2(vec2 *v1, vec2 *v2) {
	vec2 out;
	out.x = v2->x - v1->x;
	out.y = v2->y - v1->y;
	return out;
}