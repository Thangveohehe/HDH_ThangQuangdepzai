#include "exec_cmd.h"
#include "../io/redirection.h"
#include "../io/pipe.h"
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <job/job.h>

void exec_external(char **args) {

    /* 1. xử lý pipe trước */
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "|") == 0) {
            handle_pipe(args);
            return;
        }
    }

    /* 2. kiểm tra chạy nền */
    int background = 0;
    int i = 0;

    while (args[i] != NULL) i++;

    if (i > 0 && strcmp(args[i - 1], "&") == 0) {
        background = 1;
        args[i - 1] = NULL;   // bỏ "&"
    }

    /* 3. fork */
    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return;
    }

    if (pid == 0) {
        /* child */
        handle_redirection(args);
        execvp(args[0], args);
        perror("execvp");
        exit(1);
    } 
    else {
        /* parent */
        if (!background) {
            waitpid(pid, NULL, 0);   // foreground
        } else {
            add_job(pid, args[0]);
            printf("[background pid %d]\n", pid);
        }
    }
}


