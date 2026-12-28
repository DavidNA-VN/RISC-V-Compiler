#ifndef OPTIMIZER_H
#define OPTIMIZER_H
#include "symtab.h"
#include <stdio.h>
extern int optimize;
void optimizeBody(Scope *scope, int peak, int bytes, char *text);
void writeProgram(FILE *out, int *divzero, int *read, int *integer);
#endif
