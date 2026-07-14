#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include "our.h"
#include "parsing.h"
void free_makefile(struct makefile* makefile)
{
    if (makefile == NULL) {
        return;
    }
    struct var* variable = makefile->variable;
    while(variable)
    {
        struct var* temp = variable;
        variable = variable->next;
        free(temp->name);
        free(temp->value);
        free(temp);
    }
    struct regle* regle = makefile->regle;
    while(regle)
    {
        struct regle* temp = regle;
        regle = regle->next;
        free(temp->target);
        if (temp->dependences) {
            for (int i = 0; temp->dependences[i]; i++) {
                free(temp->dependences[i]);
            }
            free(temp->dependences);
        }
        struct commands* command = temp->commands;
        while(command)
        {
            struct commands* temp_command = command;
            command = command->next;
            free(temp_command->command);
            free(temp_command);
        }
        free(temp);
    }
    free(makefile);
}
char *find_var(char* name, struct makefile* makefile)
{
    struct var* whatever = makefile->variable;
    while(whatever)
    {
        if (strcmp(whatever->name, name) == 0) {
            return whatever->value;
        }
        whatever = whatever->next;
    }
    return "";
}
char *expand_vars(char *string, struct makefile *makefile)
{
    char store[1000];
    int i = 0;
    int j = 0;
    int x = 0;
    while(string[i])
    {
        if(!string[i]) {
            return strdup("");
        }
        if (string[i] == '$' && string[i+1] == '{')
        {
            i +=2;
            j = i;  
            while(string[j] && string[j] != '}')
            {
                j++;
            }
            if (string[j] != '}') {
                return NULL;
            }
            char* name = strndup(string + i, j-i);
            char* value = find_var(name, makefile);
            free(name);
            int k = 0;
            while(value[k])
            {
                store[x] = value[k];
                k++;
                x++;
            }
            i = j+1;
        }
        else
        {
            store[x] = string[i];
            x++;
            i++;
        }
    }
    store[x] = '\0';
    return strdup(store);
}
char* trim_single(char*line)
{
    int i = 0;
    while(line[i] && isspace(line[i])) {
        i++;
    }
    int j = strlen(line) - 1;
    while(j >= 0 && isspace(line[j])) {
        j--;
    }
    if(j<i)
	    return strdup("");
    return strndup(line + i, j - i + 1);
}
char* trim_left(char* line)
{
    int i = 0;
    while (line[i] && isspace(line[i])) {
        i++;
    }
    int end = strlen(line);
    while (end > i && (line[end - 1] == '\n' || line[end - 1] == '\r')) {
        end--;
    }
    return strndup(line + i, end - i);
}
char** separe_plusieurs(char* line, struct makefile* makefile) {
    char** result = calloc(100, sizeof(char *));
    char *expanded_line = expand_vars(line, makefile);
    if (expanded_line == NULL) {
        free(result);
        return NULL;
    }
    int i = 0;
    int j = 0;
    int k = 0;
    while(expanded_line[i])
    {
        while(expanded_line[i] && isspace(expanded_line[i])) {
            i++;
        }
        j=i;
        while(expanded_line[i] && !isspace(expanded_line[i])) {
            i++;
        }
        if(j < i) {
        result[k] = strndup(expanded_line + j, i - j);
        k++;
        }
    }
    result[k] = NULL;
    free(expanded_line);
    return result;
}
struct regle* parse_regle(char* line, struct makefile * makefile){//, struct regle* regle) {
    struct regle *reg = malloc(sizeof(struct regle));
    if (reg == NULL) {
        free(reg);
        return NULL;
    }
    char* ind = strchr(line, ':');
    if (ind == NULL ||line[0] == '\t') {
        free(reg);
        return NULL;
    }
    *ind = '\0';
    char* temp_trim = trim_single(line);
    reg->target = expand_vars(temp_trim, makefile);
    free(temp_trim);
    if (reg->target == NULL || reg->target[0] == '\0') {
        free(reg->target);
        free(reg);
        return NULL;
    }
    reg->dependences = separe_plusieurs(ind + 1, makefile);
    if (reg->dependences == NULL) {
        free(reg->target);
        free(reg);
        return NULL;
    }
    reg->commands = NULL;
    reg->next = NULL;
    //if (regle == NULL) {
    return reg;
    //}
// ill let parsemakefil handle it bc i think thats why i have 0% (maybe) struct regle* temp = regle;
    //while(temp->next != NULL) {
        //temp = temp->next;
    //}
    //temp->next = reg;
    //return regle;
}
struct var* parse_variable(char* line, struct var *variable, struct makefile* makefile) {
    struct var* variablex = malloc(sizeof(struct var));
    if (variablex == NULL) {
        return NULL;
    }
    char* ind = strchr(line, '=');
    if (ind == NULL) {
        free(variablex);
        return NULL;
    }
    *ind = '\0';
    variablex->name = trim_single(line);
    char* temp_trim = trim_single(ind + 1);
    variablex->value = expand_vars(temp_trim, makefile);
    free(temp_trim);
    if (variablex->value == NULL) {
        free(variablex->name);
        free(variablex);
        return NULL;
    }
    variablex->next = NULL;
    if (variable == NULL) {
        return variablex;
    }
    struct var* temp = variable;
    while(temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = variablex;
    return variable;


}
char *line_type(char* line) {
    int i =0;
    if(line[0] == '\t') {
        return "COMMAND";
    }
    while(line[i] != '\0') {
        if (line[i] == ':') {
            return "REGLE";
        }
        if (line[i] == '=') {
            return "VAR";
        }
        i++;
    }
    return NULL;
}

struct makefile* parse_makefile(char* filename) {
    FILE *file = fopen(filename, "r");
    struct makefile* makefile = malloc(sizeof(struct makefile));
    if (makefile != NULL) {
        makefile->regle = NULL;
        makefile->variable = NULL;
    }
    if (file == NULL || makefile == NULL) {
        if (file != NULL) {
            fclose(file);
        }
        free(makefile);
        return NULL;
    }
    struct regle* regle = NULL;
    struct var* variable = NULL;
    char *line = NULL;
    size_t n = 0;
//  int trigger = 0;
    while(getline(&line, &n, file) != -1) {
        char* type = line_type(line);
        if(type == NULL) {
            continue;
        }
        if (strcmp(type, "REGLE") == 0) {
            regle =parse_regle(line, makefile);
            if (regle == NULL) {
                free_makefile(makefile);
                free(line);
                fclose(file);
                return NULL;
            }
            if(makefile->regle == NULL) {
                makefile->regle = regle;
            }
            else{
                struct regle* temp = makefile->regle;
                while(temp->next != NULL) {
                    temp = temp->next;
                }
                temp->next = regle;
            }
        }
        else if (strcmp(type, "VAR") == 0) {
            variable = parse_variable(line,variable, makefile);
            if (variable == NULL) {
                free_makefile(makefile);
                free(line);
                fclose(file);
                return NULL;
            }
            makefile->variable = variable;
        }
        else if(strcmp(type, "COMMAND") == 0)
        {
            if (makefile->regle == NULL) {
                free_makefile(makefile);
                free(line);
                fclose(file);
                return NULL;
            }
            struct regle* temp = makefile->regle;
            while(temp->next != NULL) {
                temp = temp->next;
            }
            struct commands* command = malloc(sizeof(struct commands));
            if (command == NULL) {
                free_makefile(makefile);
                free(line);
                fclose(file);
                return NULL;
            }
            command->command = trim_left(line + 1);
            command->next = NULL;
            if (temp->commands == NULL) {
                temp->commands = command;
            }
            else {
                struct commands* temp_command = temp->commands;
                while(temp_command->next != NULL) {
                    temp_command = temp_command->next;
                }
                temp_command->next = command;
            }
        }
    }
    makefile->variable = variable;
    free(line);
    fclose(file);
    return makefile;
}
