#ifndef OUR_H
#define OUR_H	
enum type
{
	HELP,
	PRINT,
	EXECUTE
};

struct var
{
	char* name;
	char* value;
	struct var* next;
};
struct commands
{
	char* command;
	struct commands* next;
};
struct regle
{
	char* target;
	char** dependences;
	struct commands* commands;
	struct regle* next;

};
struct makefile
{
	struct regle *regle;
	struct var *variable;

};
#endif
