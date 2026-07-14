#ifndef COMMAND_LINE_H
#define COMMAND_LINE_H

struct makefile;

struct options
{
	int flagp;
	int flagh;
	char* file;
	char ** targets;
}
;
void help();
void pretty_print(struct makefile* makefile);
struct options *flags(int argc, char* argv[]);
#endif
