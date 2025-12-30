#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "parser.h"
#include "single_quote.h"
#include "double_quote.h"
#include "backtick_quote.h"
int arg_quoted[MAX_ARGS];
int arg_dquoted[MAX_ARGS];
int arg_backtick[MAX_ARGS];

void parse_input(char *input, char **args) {
    char *p = input;
    int i = 0;

    memset(arg_quoted, 0, sizeof(arg_quoted));
    memset(arg_dquoted, 0, sizeof(arg_dquoted));
    memset(arg_backtick, 0, sizeof(arg_backtick));

    while (*p) {
        while (*p == ' ') p++;
        if (*p == '\0') break;

        if (*p == '\'') {
            args[i] = parse_with_single_quote(&p);
            arg_quoted[i] = 1;          // 👈 single quote
            i++;
        }
        else if (*p == '"') {
            args[i] = parse_with_double_quote(&p);
            arg_dquoted[i] = 1;         // 👈 double quote
            i++;
        }
        else if (*p == '`') {                // 👈 backtick
        args[i] = parse_with_backtick(&p);
        arg_backtick[i] = 1;
        i++;
        } 
        else {
            char *start = p;
            while (*p && *p != ' ' && *p != '\'' && *p != '"')
                p++;
            args[i++] = strndup(start, p - start);
        }
    }
    args[i] = NULL;
}

