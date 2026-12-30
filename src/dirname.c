#include <stdio.h>
#include <string.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s <path>...\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        const char *path = argv[i];
        size_t len = strlen(path);
        while (len > 1 && path[len - 1] == '/')
            len--;
        size_t end = len;
        while (end > 0 && path[end - 1] == '/')
            end--;
        while (end > 0 && path[end - 1] != '/')
            end--;
        while (end > 1 && path[end - 1] == '/')
            end--;
        if (end == 0)
            printf(".\n");
        else
            printf("%.*s\n", (int)end, path);
    }
    return 0;
}
