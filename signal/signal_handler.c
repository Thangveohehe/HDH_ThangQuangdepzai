#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include "job/job.h"

void sigchld_handler(int sig) {
    pid_t pid;
    while ((pid = waitpid(-1, NULL, WNOHANG)) > 0) {
        remove_job(pid);
    }
}
