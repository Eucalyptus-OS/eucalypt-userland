#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [first [increment]] last\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc < 2 || argc > 4) {
        usage(argv[0]);
        return 1;
    }

    long first = 1, step = 1, last;
    char *end = NULL;
    if (argc == 2) {
        last = strtol(argv[1], &end, 10);
    } else if (argc == 3) {
        first = strtol(argv[1], &end, 10);
        if (*end != '\0') { usage(argv[0]); return 1; }
        last = strtol(argv[2], &end, 10);
    } else {
        first = strtol(argv[1], &end, 10);
        if (*end != '\0') { usage(argv[0]); return 1; }
        step = strtol(argv[2], &end, 10);
        if (*end != '\0') { usage(argv[0]); return 1; }
        last = strtol(argv[3], &end, 10);
    }
    if (end == argv[argc - 1] || *end != '\0' || step == 0) {
        usage(argv[0]);
        return 1;
    }

    if (step > 0) {
        for (long v = first; v <= last; v += step)
            printf("%ld\n", v);
    } else {
        for (long v = first; v >= last; v += step)
            printf("%ld\n", v);
    }
    return 0;
}
