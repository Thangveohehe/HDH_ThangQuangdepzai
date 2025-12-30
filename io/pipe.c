#include "pipe.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void handle_pipe(char **args) {
    int fd[2];
    int pipe_pos = -1;

    /* tìm dấu | */
    for (int i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "|") == 0) {
            pipe_pos = i;
            break;
        }
    }

    if (pipe_pos == -1)
        return; // không có pipe

    args[pipe_pos] = NULL;

    char **cmd1 = args;
    char **cmd2 = &args[pipe_pos + 1];

    pipe(fd);

    /* process 1 */
    if (fork() == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);
        execvp(cmd1[0], cmd1);
        perror("exec cmd1");
        exit(1);
    }

    /* process 2 */
    if (fork() == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[1]);
        close(fd[0]);
        execvp(cmd2[0], cmd2);
        perror("exec cmd2");
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);

    wait(NULL);
    wait(NULL);
}
