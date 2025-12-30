#include "parser/parser.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int builtin_echo(char **args) {
    if (strcmp(args[0], "echo") != 0)
        return 0;

    for (int i = 1; args[i]; i++) {

        /* single quote → in NGUYÊN */
        if (arg_quoted[i]) {
            printf("%s ", args[i]);
            continue;
        }
        if (arg_backtick[i]) {                 // 👈 command substitution
        printf("%s ", args[i]);            // args[i] đã chứa output của lệnh
        continue;
    }
        /* double quote hoặc không quote → expand $ */
        if (args[i][0] == '$') {
            char *v = getenv(args[i] + 1);
            if (v)
                printf("%s ", v);
        } else {
            printf("%s ", args[i]);
        }
    }

    printf("\n");
    return 1;
}
