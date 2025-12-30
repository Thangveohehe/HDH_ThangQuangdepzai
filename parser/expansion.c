#include <stdlib.h>
#include <string.h>
#include <glob.h>

#include "expansion.h"
#include "parser.h"   // dùng arg_quoted, arg_dquoted


static int has_wildcard(const char *s) {
    return strchr(s, '*') || strchr(s, '?');
}

void expand_wildcards(char **args) {
    char *new_args[MAX_ARGS];
    int ni = 0;

    for (int i = 0; args[i]; i++) {

        /* ❌ không expand nếu nằm trong quote */
        if (arg_quoted[i] || arg_dquoted[i]) {
            new_args[ni++] = args[i];
            continue;
        }

        if (has_wildcard(args[i])) {
            glob_t g;

            if (glob(args[i], 0, NULL, &g) == 0) {
                for (size_t j = 0; j < g.gl_pathc; j++)
                    new_args[ni++] = strdup(g.gl_pathv[j]);
                globfree(&g);
            } else {
                new_args[ni++] = args[i];
            }
        } else {
            new_args[ni++] = args[i];
        }
    }

    new_args[ni] = NULL;

    for (int i = 0; i <= ni; i++)
        args[i] = new_args[i];
}
