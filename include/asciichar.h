#ifndef ASCIICHAR_H
#define ASCIICHAR_H

typedef struct {char c; unsigned char r, g, b;} asciichar;

void printAsciiChar(asciichar ac, int colorFlag);

#endif