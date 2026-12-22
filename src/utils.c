
#include <string.h>


int starts_with(char *string, char *prefix) {
    int prefixlen = strlen(prefix);
    if (strncmp(string, prefix, prefixlen) == 0) return 1;
    else
        return 0;
}

int str_equals(char *string1, char *string2) {
    if (strcmp(string1, string2) == 0) return 1;
    else
        return 0;
}
