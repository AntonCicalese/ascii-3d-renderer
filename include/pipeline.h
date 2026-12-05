#ifndef PIPELINE_H
#define PIPELINE_H

#include "framebuffer.h"
#include "camera.h"
#include "model.h"

typedef enum {MODE_VERTEX, MODE_WIREFRAME, MODE_SOLID, MODE_SHADED} renderMode;

void renderModel(framebuffer *fb, double *camMat, model *model, renderMode mode);

#endif
