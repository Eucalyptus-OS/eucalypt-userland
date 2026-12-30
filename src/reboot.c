#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/reboot.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-r | -h | -p]\n", argv0);
}

int main(int argc, char *argv[]) {
    int cmd = RB_AUTOBOOT;
    if (argc > 2) {
        usage(argv[0]);
        return 1;
    }
    if (argc == 2) {
        if (strcmp(argv[1], "-r") == 0 || strcmp(argv[1], "--reboot") == 0)
            cmd = RB_AUTOBOOT;
        else if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--halt") == 0)
            cmd = RB_HALT_SYSTEM;
        else if (strcmp(argv[1], "-p") == 0 || strcmp(argv[1], "--poweroff") == 0)
            cmd = RB_POWER_OFF;
        else {
            usage(argv[0]);
            return 1;
        }
    }

    reboot(cmd);
    fprintf(stderr, "reboot: %s\n", strerror(errno));
    return 1;
}
