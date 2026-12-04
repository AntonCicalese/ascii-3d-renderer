#ifndef PIPELINE_H
#define PIPELINE_H

#include "framebuffer.h"
#include "camera.h"
#include "model.h"

void renderModel(framebuffer *fb, double *camMat, model *model);

#endif
