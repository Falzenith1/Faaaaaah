#ifndef EXEC_H
#define EXEC_H
struct makefile;
struct regle;

int execute_regle(char* name, struct makefile*makefile);
int run_command(char* command);
char* trim_tactique_gauche(char* str);
struct regle *find_regle(char* name , struct makefile* makefile);
char *expand_vars(char *string, struct makefile *makefile);
#endif
