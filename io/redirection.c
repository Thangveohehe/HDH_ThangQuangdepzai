#include "redirection.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

void handle_redirection(char **args) {
    for (int i = 0; args[i] != NULL; i++) {

        /* stdout > file */
        if (strcmp(args[i], ">") == 0) {
            int fd = open(args[i + 1],
                          O_WRONLY | O_CREAT | O_TRUNC,
                          0644);
            if (fd < 0) {
                perror("open");
                exit(1);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);

            args[i] = NULL;
            break;
        }

        /* stdout >> file */
        if (strcmp(args[i], ">>") == 0) {
            int fd = open(args[i + 1],
                          O_WRONLY | O_CREAT | O_APPEND,
                          0644);
            if (fd < 0) {
                perror("open");
                exit(1);
            }

            dup2(fd, STDOUT_FILENO);
            close(fd);

            args[i] = NULL;
            break;
        }

        /* stdin < file */
        if (strcmp(args[i], "<") == 0) {
            int fd = open(args[i + 1], O_RDONLY);
            if (fd < 0) {
                perror("open");
                exit(1);
            }

            dup2(fd, STDIN_FILENO);
            close(fd);

            args[i] = NULL;
            break;
        }
    }
}
