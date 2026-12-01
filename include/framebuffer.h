#ifndef FRAMEBUFFER_H
#define FRAMEBUFFER_H

#include "asciichar.h"

typedef struct {asciichar *buffer; double *zBuffer; int width, height;} framebuffer;

void newBuffer(framebuffer *fb, int width, int height);
void printBuffer(framebuffer *fb);
void clearBuffer(framebuffer *fb);

#endif