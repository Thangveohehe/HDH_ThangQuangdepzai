#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int builtin_cd(char **args) {
    if (strcmp(args[0], "cd") != 0) return 0;

    char *path = args[1];
    if (path == NULL) path = getenv("HOME");

    if (chdir(path) != 0)
        perror("cd failed");

    return 1;
}
