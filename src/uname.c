#include <stdio.h>
#include <string.h>
#include <sys/utsname.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-a | -s | -n | -r | -v | -m]\n", argv0);
}

int main(int argc, char *argv[]) {
    int all = 0;
    int fields[5] = {0, 0, 0, 0, 0}; /* sysname, nodename, release, version, machine */
    if (argc == 1 || (argc == 2 && strcmp(argv[1], "-a") == 0)) {
        all = 1;
    } else {
        for (int i = 1; i < argc; i++) {
            if (strcmp(argv[i], "-s") == 0) fields[0] = 1;
            else if (strcmp(argv[i], "-n") == 0) fields[1] = 1;
            else if (strcmp(argv[i], "-r") == 0) fields[2] = 1;
            else if (strcmp(argv[i], "-v") == 0) fields[3] = 1;
            else if (strcmp(argv[i], "-m") == 0) fields[4] = 1;
            else {
                usage(argv[0]);
                return 1;
            }
        }
    }

    struct utsname u;
    if (uname(&u) != 0) {
        perror("uname");
        return 1;
    }

    const char *values[5] = {u.sysname, u.nodename, u.release, u.version, u.machine};
    int printed = 0;
    for (int i = 0; i < 5; i++) {
        if (!all && !fields[i])
            continue;
        if (printed++)
            printf(" ");
        printf("%s", values[i]);
    }
    printf("\n");
    return 0;
}
