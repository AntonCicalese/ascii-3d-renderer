#include <stdio.h>
#include <stdlib.h>
#include "asciichar.h"

typedef struct {
	asciichar *buffer;
	double *depthBuffer;
	int width, height;
} framebuffer;

void newBuffer(framebuffer *fb, int width, int height);
void deleteBuffer(framebuffer *fb);
void printBuffer(framebuffer *fb);
void clearBuffer(framebuffer *fb);

void newBuffer(framebuffer *fb, int width, int height) {
	fb->width = width;
	fb->height = height;
	fb->buffer = malloc(width * height * sizeof(*(fb->buffer)));
	if (fb->buffer == NULL) {printf("MEMORY ALLOCATION ERROR!\n"); return;}
	fb->depthBuffer = malloc(width * height * sizeof(*(fb->depthBuffer)));
	if (fb->depthBuffer == NULL) {free(fb->buffer); printf("MEMORY ALLOCATION ERROR!\n"); return;}
	clearBuffer(fb);
	return;
}

void deleteBuffer(framebuffer *fb) {
	free(fb->buffer);
	free(fb->depthBuffer);
	return;
}
/* TO ADD
Not reapating color esc seq when color doesn't change
*/
void printBuffer(framebuffer *fb) {
	int i, j;
	for (i = 0; i < fb->height; i++) {
		for (j = 0; j < fb->width; j++) {
			printAsciiChar(fb->buffer[i*fb->width+j], 1);
		}
		printf("\n");
	}
	return;
}

void clearBuffer(framebuffer *fb) {
	int i, j, idx;
	for (i = 0; i < fb->height; i++) {
		for (j = 0; j < fb->width; j++) {
			idx = i*(fb->width)+j;
			fb->buffer[idx].c = ' ';
			fb->buffer[idx].r = 0;
			fb->buffer[idx].g = 255;
			fb->buffer[idx].b = 0;
			fb->depthBuffer[idx] = 0;
		}
	}
	return;
}
