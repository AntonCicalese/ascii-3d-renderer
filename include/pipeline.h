#ifndef PIPELINE_H
#define PIPELINE_H

#include "vec3.h"
#include "framebuffer.h"
#include "camera.h"
#include "model.h"

void renderModel(framebuffer *fb, camera *camera, model *model);

#endif