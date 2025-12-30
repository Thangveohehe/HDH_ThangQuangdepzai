#include <stdio.h>
#include <string.h>
#include "job/job.h"

int builtin_jobs(char **args) {
    if (strcmp(args[0], "jobs") != 0) return 0;
    print_jobs();
    return 1;
}
