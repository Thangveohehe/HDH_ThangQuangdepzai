#include <stdio.h>
#include <string.h>

extern char **environ;

int builtin_set(char **args) {
    if (strcmp(args[0], "set") != 0) return 0;

    for (int i = 0; environ[i]; i++)
        printf("%s\n", environ[i]);

    return 1;
}
