#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int write_all(int fd, const char *buf, size_t len) {
    size_t off = 0;
    while (off < len) {
        ssize_t w = write(fd, buf + off, len - off);
        if (w < 0) {
            if (errno == EINTR)
                continue;
            return -1;
        }
        if (w == 0)
            return -1;
        off += (size_t)w;
    }
    return 0;
}

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-a] [file...]\n", argv0);
}

int main(int argc, char *argv[]) {
    int append = 0;
    int i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1] != '\0') {
        if (strcmp(argv[i], "-a") == 0)
            append = 1;
        else if (strcmp(argv[i], "--") == 0) {
            i++;
            break;
        } else {
            usage(argv[0]);
            return 1;
        }
        i++;
    }

    int nfiles = argc - i;
    int *fds = NULL;
    if (nfiles > 0) {
        fds = malloc((size_t)nfiles * sizeof(int));
        if (!fds) {
            fprintf(stderr, "tee: out of memory\n");
            return 1;
        }
        for (int k = 0; k < nfiles; k++) {
            int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
            fds[k] = open(argv[i + k], flags, 0666);
            if (fds[k] < 0) {
                fprintf(stderr, "tee: %s: %s\n", argv[i + k], strerror(errno));
                for (int j = 0; j < k; j++)
                    close(fds[j]);
                free(fds);
                return 1;
            }
        }
    }

    char buf[4096];
    ssize_t r;
    int status = 0;
    while ((r = read(0, buf, sizeof(buf))) > 0) {
        if (write_all(1, buf, (size_t)r) != 0) {
            fprintf(stderr, "tee: stdout: %s\n", strerror(errno));
            status = 1;
        }
        for (int k = 0; k < nfiles; k++) {
            if (write_all(fds[k], buf, (size_t)r) != 0) {
                fprintf(stderr, "tee: %s: %s\n", argv[i + k], strerror(errno));
                status = 1;
            }
        }
    }
    if (r < 0) {
        fprintf(stderr, "tee: stdin: %s\n", strerror(errno));
        status = 1;
    }

    for (int k = 0; k < nfiles; k++)
        close(fds[k]);
    free(fds);
    return status;
}
