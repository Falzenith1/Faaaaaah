#ifndef PARSING_H
#define PARSING_H
#include "our.h"
struct makefile* parse_makefile(char* filename);
char *expand_vars(char *string, struct makefile *makefile);
void free_makefile(struct makefile* makefile);
#endif