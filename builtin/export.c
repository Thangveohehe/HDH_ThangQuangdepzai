#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int builtin_export(char **args) {
    if (strcmp(args[0], "export") != 0) return 0;

    if (args[1]) {
        char *eq = strchr(args[1], '=');
        if (!eq) {
            fprintf(stderr, "export: invalid format\n");
            return 1;
        }
        *eq = 0;
        setenv(args[1], eq + 1, 1);
    }
    return 1;
}
