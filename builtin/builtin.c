#include "builtin.h"

int builtin_cd(char **);
int builtin_pwd(char **);
int builtin_echo(char **);
int builtin_export(char **);
int builtin_unset(char **);
int builtin_set(char **);
int builtin_jobs(char **);

int handle_builtin(char **args) {
    if (builtin_cd(args)) return 1;
    if (builtin_pwd(args)) return 1;
    if (builtin_echo(args)) return 1;
    if (builtin_export(args)) return 1;
    if (builtin_unset(args)) return 1;
    if (builtin_set(args)) return 1;
    if(builtin_jobs(args)) return 1;
    return 0;
}
