#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char* run_command(const char* cmd) {
    char buffer[128];
    size_t out_size = 1;
    char *output = malloc(out_size);
    output[0] = '\0';

    FILE *fp = popen(cmd, "r");
    if (!fp) return NULL;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        size_t len = strlen(buffer);
        out_size += len;
        output = realloc(output, out_size);
        strcat(output, buffer);
    }

    size_t len = strlen(output);
    if (len > 0 && output[len-1] == '\n') output[len-1] = '\0';

    pclose(fp);
    return output;
}

char* parse_with_backtick(char **p) {
    if (**p != '`') return NULL;  // đảm bảo là backtick

    (*p)++;  // bỏ ký tự mở backtick
    char *start = *p;
    char *end = strchr(start, '`');
    if (!end) {  // nếu không có backtick đóng, trả nguyên
        return strndup(start, strlen(start));
    }

    size_t cmd_len = end - start;
    char *cmd = strndup(start, cmd_len);

    // thực hiện command substitution
    char *output = run_command(cmd);

    free(cmd);
    *p = end + 1;  // di chuyển con trỏ qua backtick đóng

    return output; // output đã malloc bên trong run_command
}
