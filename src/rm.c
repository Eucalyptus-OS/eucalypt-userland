#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-f] <file>...\n", argv0);
}

int main(int argc, char *argv[]) {
    int force = 0;
    int i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1] != '\0') {
        if (strcmp(argv[i], "--") == 0) {
            i++;
            break;
        }
        for (const char *p = argv[i] + 1; *p; p++) {
            if (*p != 'f') {
                usage(argv[0]);
                return 1;
            }
            force = 1;
        }
        i++;
    }

    if (i >= argc) {
        usage(argv[0]);
        return 1;
    }

    int status = 0;
    for (; i < argc; i++) {
        const char *path = argv[i];
        struct stat st;
        if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
            fprintf(stderr, "rm: %s: is a directory\n", path);
            status = 1;
            continue;
        }
        if (unlink(path) != 0) {
            if (force && errno == ENOENT)
                continue;
            fprintf(stderr, "rm: %s: %s\n", path, strerror(errno));
            status = 1;
        }
    }
    return status;
}
