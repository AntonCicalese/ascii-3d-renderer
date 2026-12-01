#include <stdio.h>

typedef struct {
	char *buffer;
	int width, height;
} framebuffer;

void clearBuffer(framebuffer bf) {
	int i, j;
	for (i = 0; i < bf.height; i++) {
		for (j = 0; j < bf.width; j++) {
			
		}
	}
	return;
}