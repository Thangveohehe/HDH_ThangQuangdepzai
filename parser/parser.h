#ifndef PARSER_H
#define PARSER_H

#define MAX_ARGS 64

extern int arg_quoted[MAX_ARGS];
extern int arg_dquoted[MAX_ARGS];
extern int arg_backtick[MAX_ARGS];

void parse_input(char *input, char **args);

#endif
