#include <stdio.h>
#include <string.h>
#include "shell.h"
#include "parser/parser.h"
#include "builtin/builtin.h"
#include "exec/exec_cmd.h"
#include <signal.h>
#include <job/job.h>
#include <signal/signal_handler.h>
#include "io/redirection.h"
#include <unistd.h>
#include "parser/expansion.h"

int main() {
    char input[MAX_CMD_LEN];
    char *args[MAX_ARGS];
    signal(SIGCHLD, sigchld_handler);
    init_jobs();

    while (1) {
        printf("Thang_Quang_dep_zai_nhat_he_mat_troi_Shell> ");
        fflush(stdout);

        if (!fgets(input, sizeof(input), stdin))
            break;

        input[strcspn(input, "\n")] = 0;
        parse_input(input, args);
        expand_wildcards(args);


        if (!args[0]) continue;
        if (strcmp(args[0], "exit") == 0) break;

        /* backup stdin/stdout */
int saved_stdin  = dup(STDIN_FILENO);
int saved_stdout = dup(STDOUT_FILENO);

/* xử lý redirection TRƯỚC */
handle_redirection(args);

/* builtin */
if (handle_builtin(args)) {
    dup2(saved_stdin, STDIN_FILENO);
    dup2(saved_stdout, STDOUT_FILENO);
    close(saved_stdin);
    close(saved_stdout);
    continue;
}

/* external */
exec_external(args);

/* restore */
dup2(saved_stdin, STDIN_FILENO);
dup2(saved_stdout, STDOUT_FILENO);
close(saved_stdin);
close(saved_stdout);

    }

    printf("Goodbye!\n");
    return 0;
}
