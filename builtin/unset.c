#include <stdlib.h>
#include <string.h>

int builtin_unset(char **args) {
    if (strcmp(args[0], "unset") != 0) return 0;

    if (args[1])
        unsetenv(args[1]);

    return 1;
}
