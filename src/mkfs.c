#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mount.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s <device>\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
        return 1;
    }

    if (mkfs(argv[1]) != 0) {
        fprintf(stderr, "mkfs: %s: %s\n", argv[1], strerror(errno));
        return 1;
    }
    return 0;
}
