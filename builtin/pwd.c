#include <unistd.h>
#include <stdio.h>
#include <string.h>

int builtin_pwd(char **args) {
    if (strcmp(args[0], "pwd") != 0) return 0;

    char cwd[1024];
    getcwd(cwd, sizeof(cwd));
    printf("%s\n", cwd);
    return 1;
}
