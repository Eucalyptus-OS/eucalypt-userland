#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s <seconds>\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        usage(argv[0]);
        return 1;
    }

    char *end = NULL;
    errno = 0;
    unsigned long secs = strtoul(argv[1], &end, 10);
    if (errno != 0 || end == argv[1] || *end != '\0') {
        fprintf(stderr, "sleep: invalid time interval '%s'\n", argv[1]);
        return 1;
    }

    // sleep() returns the unslept remainder if interrupted by a signal.
    while (secs > 0) {
        unsigned int chunk = (secs > UINT_MAX) ? UINT_MAX : (unsigned int)secs;
        unsigned int rem = sleep(chunk);
        if (rem == 0)
            break;
        secs = rem;
    }
    return 0;
}
