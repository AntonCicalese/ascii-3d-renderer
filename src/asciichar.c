#include <stdio.h>

#define ESC_SEQ "\033[38;2;"

typedef struct{
	char c;
	unsigned char r, g, b;
} asciichar;

void printAsciiChar(asciichar ac, int colorFlag) {
	if (colorFlag)
		printf(ESC_SEQ "%d;%d;%dm", ac.r, ac.g, ac.b);
	printf("%c", ac.c);
	return;
}