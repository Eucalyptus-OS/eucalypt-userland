#include <stdio.h>
#include <string.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s <path> [suffix]\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 3) {
        usage(argv[0]);
        return 1;
    }
    const char *path = argv[1];
    size_t len = strlen(path);
    while (len > 1 && path[len - 1] == '/')
        len--;
    const char *base = path;
    for (size_t i = 0; i < len; i++) {
        if (path[i] == '/')
            base = path + i + 1;
    }
    size_t baselen = path + len - base;

    if (argc == 3) {
        size_t suflen = strlen(argv[2]);
        if (suflen > 0 && suflen < baselen &&
            strcmp(base + baselen - suflen, argv[2]) == 0)
            baselen -= suflen;
    }
    printf("%.*s\n", (int)baselen, base);
    return 0;
}
