#include <stdlib.h>
#include <string.h>

char *parse_with_single_quote(char **p)
{
    char buf[1024];
    int i = 0;

    (*p)++; // bỏ '

    while (**p && **p != '\'') {
        buf[i++] = **p;
        (*p)++;
    }

    buf[i] = '\0';

    if (**p == '\'')
        (*p)++; // bỏ '

    return strdup(buf);
}

