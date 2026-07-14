#include "exec.h"
#include "command_line.h"
#include "our.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

char* trim_tactique_gauche(char* line)
{
    int i = 0;
    while(line[i] && isspace(line[i])) {
        i++;
    }
    return strdup(line + i);
}
int execute_regle_2(char* name, struct makefile* makefile, char* needed_by)
{
    struct regle*regle=find_regle(name,makefile);
    if (regle == NULL) {
        if (needed_by == NULL) {
            printf("minimake: *** No rule to make target '%s'.  Stop.\n", name);
        } else {
            printf("minimake: *** No rule to make target '%s', needed by '%s'.  Stop.\n",
                   name, needed_by);
        }
        return 1;
    }
    char** temp1 = regle->dependences;
    if (temp1 != NULL) {
        for(int i =0; temp1[i]; i++)
        {
            int a = execute_regle_2(temp1[i], makefile, regle->target);
            if (a != 0) {
                return a;
            }
        }
    }
    struct commands* temp2 = regle->commands;
    while(temp2)
    {
        char *raw = trim_tactique_gauche(temp2->command);
        char *letrim = expand_vars(raw, makefile);
        free(raw);
        if (letrim == NULL) {
            return 1;
        }
        printf("%s\n", letrim);
        fflush(stdout);
        int b = run_command(letrim);
        free(letrim);
        if (b != 0) {
            printf("minimake: *** [%s] Error %d\n", name, b);
            return 1;
        }
        temp2 = temp2->next;
    }
    return 0;
}
struct regle *find_regle(char* name , struct makefile* makefile)
{
    struct regle* temp = makefile->regle;
    while(temp)
    {
        if (strcmp(temp->target, name)==0) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}
int execute_regle(char* name, struct makefile*makefile)
{
    // je cherche la regle puis jexecute les dependences puis run les commandes, must be it 
    return execute_regle_2(name, makefile, NULL);
}
int run_command(char* command)
{
    pid_t pid = fork();
    if(pid == 0)
    {
        execl("/bin/sh", "sh", "-c", command, NULL);
        exit(127); // idk
    }
    else if(pid < 0)
    {
        printf("Error\n");
        return 1;
    }
    int status;
    waitpid(pid, &status, 0);
    if(WIFEXITED(status))
    {
        return WEXITSTATUS(status);
    }
    return 1;
}

