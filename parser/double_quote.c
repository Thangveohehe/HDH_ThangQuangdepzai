#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "backtick_quote.h"

char *parse_with_double_quote(char **p)
{
    char buffer[1024];
    int bi = 0;

    (*p)++; // bỏ dấu "

    while (**p && **p != '"') {

        if (**p == '$') {
            (*p)++; // bỏ $

            char var[128];
            int vi = 0;

            while (**p && (isalnum(**p) || **p == '_')) {
                var[vi++] = **p;
                (*p)++;
            }
            var[vi] = '\0';

            char *val = getenv(var);
            if (val) {
                strcpy(&buffer[bi], val);
                bi += strlen(val);
            }
        }

        else if (**p == '`') {
            // --- Xử lý backtick ---
            char *cmd_out = parse_with_backtick(p); // parse và thực thi lệnh con
            strcpy(&buffer[bi], cmd_out);
            bi += strlen(cmd_out);
            free(cmd_out);
        }

        else {
            buffer[bi++] = **p;
            (*p)++;
        }
    }

    buffer[bi] = '\0';

    if (**p == '"')
        (*p)++; // bỏ dấu "

    return strdup(buffer);
}
