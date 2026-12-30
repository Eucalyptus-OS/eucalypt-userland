#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/mount.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s <device> <target> [fstype]\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc < 3 || argc > 4) {
        usage(argv[0]);
        return 1;
    }

    const char *dev = argv[1];
    const char *target = argv[2];
    const char *fstype = (argc == 4) ? argv[3] : "fat16";

    if (mount(dev, target, fstype, 0, NULL) != 0) {
        fprintf(stderr, "mount: %s on %s: %s\n", dev, target, strerror(errno));
        return 1;
    }
    return 0;
}
