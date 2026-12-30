#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-c] <file>...\n", argv0);
}

int main(int argc, char *argv[]) {
    int no_create = 0;
    int i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1] != '\0') {
        if (strcmp(argv[i], "--") == 0) {
            i++;
            break;
        }
        for (const char *p = argv[i] + 1; *p; p++) {
            if (*p != 'c') {
                usage(argv[0]);
                return 1;
            }
            no_create = 1;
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
        if (no_create) {
            struct stat st;
            if (stat(path, &st) != 0) {
                fprintf(stderr, "touch: %s: %s\n", path, strerror(errno));
                status = 1;
            }
            continue;
        }
        // O_CREAT without O_TRUNC leaves existing file contents intact.
        int fd = open(path, O_WRONLY | O_CREAT, 0666);
        if (fd < 0) {
            fprintf(stderr, "touch: %s: %s\n", path, strerror(errno));
            status = 1;
            continue;
        }
        close(fd);
    }
    return status;
}
