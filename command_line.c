#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "our.h"
#include "exec.h"
#include "command_line.h"
#include "parsing.h"

void free_options(struct options* opt)
{
	if (opt == NULL)
	{
		return;
	}
	free(opt->targets);
	free(opt);
}

void help()
{
	printf("Usage: minimake [OPTIONS] [TARGETS]\n");
	printf("    OPTIONS can be:\n");
	printf("        \"-h\"            to display the helper\n");
	printf("        \"-p\"            to print the rules and variables\n");
	printf("        \"-f\" <filename> to change the make config file, \"Makefile\" by default\n");
	printf("    TARGETS are target name of makefile rule to execute\n");
}

void pretty_print(struct makefile* makefile)
{
    printf("# variables\n");
    struct var* var = makefile->variable;

    while (var != NULL)
    {
        printf("'%s' = '%s'\n", var->name, var->value);
        var = var->next;
    }

    printf("\n# rules\n");
    struct regle* reg = makefile->regle;

    while (reg != NULL)
    {
        printf("(%s):", reg->target);
        if (reg->dependences != NULL)
        {
            for (int i = 0; reg->dependences[i] != NULL; i++)
            {
                printf(" [%s]", reg->dependences[i]);
            }
        }
        printf("\n");

        struct commands* cmd = reg->commands;
        while (cmd != NULL)
        {
            printf("\t'%s'\n", cmd->command);
            cmd = cmd->next;
        }
        reg = reg->next;
    }
}


struct options *flags(int argc, char* argv[])
{
	int i = 1;
	FILE* a;
	struct options *opt = malloc(sizeof(struct options));
	if (opt == NULL)
	{
		return NULL;
	}
	opt->flagh = 0;
	opt->flagp = 0;
	opt->file = "Makefile";
	opt->targets = calloc(100, sizeof(char *));
	if (opt->targets == NULL)
	{
		free(opt);
		return NULL;
	}
	int j =0;
	while(i < argc)
	{
		if(strcmp(argv[i],"-f") == 0)
		{
			i=i+1;
			if( i >= argc)
			{
				printf("argument ?\n");
				opt->file = NULL;
				return NULL;
			}
			opt->file = argv[i];
		}
		else if(strcmp(argv[i],"-h") == 0)
		{
			opt->flagh = 1;
		}
		else if(strcmp(argv[i],"-p")==0)
		{
			opt->flagp = 1;
		}
		else
		{
			opt->targets[j] = argv[i];
			j+=1;
		}
		i+=1;
	}
	opt->targets[j] = NULL;
	return opt;
}

int main(int argc, char* argv[])
{
	struct options *opt = flags(argc,argv);
	if (opt == NULL)
	{
		return 2;
	}
	if(opt->flagh ==1)
	{
		help();
		free_options(opt);
		return 0;
	}
	if(opt->file == NULL)
	{
		printf("minimake: *** No rule to make target '%s'.  Stop.\n", opt->file);
		free_options(opt);
		return 2;
	}
	if(opt->file != NULL)
	{
		FILE *a = fopen(opt->file, "r");
		if (a == NULL) {
			printf("minimake: *** No rule to make target '%s'.  Stop.\n", opt->file);
			free_options(opt);
			return 3;
		}
	}
	struct makefile* makefile = parse_makefile(opt->file);
	if(makefile == NULL)
	{
		free_options(opt);
		return 2;
	}
	if(opt->flagp == 1)
	{
		pretty_print(makefile);
		free_options(opt);
		free_makefile(makefile);
		return 0;
	}
	if(opt->targets[0] == NULL)
	{
		if (makefile->regle == NULL)
		{
			printf("minimake: *** No targets.  Stop.\n");
			free_options(opt);
			free_makefile(makefile);
			return 2;
		}
		opt->targets[0] = makefile->regle->target;
		opt->targets[1] = NULL;
	}
	for(int i =0; opt->targets[i] != NULL; i++)
	{
		int res = execute_regle(opt->targets[i], makefile);
		if (res != 0)
		{
			free_options(opt);
			free_makefile(makefile);
			return 2;
		}
	}
	free_options(opt);
	free_makefile(makefile);
	return 0;

}
