#ifndef PIPELINE_H
#define PIPELINE_H

#include "framebuffer.h"
#include "camera.h"
#include "model.h"
#include "vec4.h"

typedef enum {
	MODE_VERTEX, // only vertices
	MODE_WIREFRAME, // only face edges
	MODE_SOLID, // filled tris
	MODE_FLAT_CHAR, // flat shaded using char ramp
	MODE_FLAT_COLOR // flat shaded using color brightness and fixed char
} renderMode;

vec3 vec4to3(vec4 *v);
void renderModel(framebuffer *fb, double *camMat, model *model, vec4 *lightDir, double ambLight, renderMode mode);

#endif
