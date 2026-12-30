#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

static const struct {
    const char *name;
    int sig;
} sig_names[] = {
    {"HUP", SIGHUP}, {"INT", SIGINT}, {"QUIT", SIGQUIT},
    {"ILL", SIGILL}, {"TRAP", SIGTRAP}, {"ABRT", SIGABRT},
    {"KILL", SIGKILL}, {"USR1", SIGUSR1}, {"SEGV", SIGSEGV},
    {"USR2", SIGUSR2}, {"PIPE", SIGPIPE}, {"ALRM", SIGALRM},
    {"TERM", SIGTERM}, {"STOP", SIGSTOP}, {"TSTP", SIGTSTP},
    {"CONT", SIGCONT}, {"CHLD", SIGCHLD},
};

static int parse_signal(const char *s) {
    if (!s || !*s)
        return -1;
    char *end = NULL;
    long n = strtol(s, &end, 10);
    if (*end == '\0')
        return (int)n;
    for (size_t i = 0; i < sizeof(sig_names) / sizeof(sig_names[0]); i++) {
        if (strcasecmp(s, sig_names[i].name) == 0 ||
            (strncasecmp(s, "SIG", 3) == 0 && strcasecmp(s + 3, sig_names[i].name) == 0))
            return sig_names[i].sig;
    }
    return -1;
}

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-s <signal> | -<signal>] <pid>...\n", argv0);
    fprintf(stderr, "       %s -l\n", argv0);
}

int main(int argc, char *argv[]) {
    int sig = SIGTERM;
    int i = 1;

    if (i < argc && strcmp(argv[i], "-l") == 0) {
        for (size_t k = 0; k < sizeof(sig_names) / sizeof(sig_names[0]); k++)
            printf("%s ", sig_names[k].name);
        printf("\n");
        return 0;
    }

    if (i < argc && strcmp(argv[i], "-s") == 0) {
        if (i + 1 >= argc) {
            usage(argv[0]);
            return 1;
        }
        sig = parse_signal(argv[i + 1]);
        i += 2;
    } else if (i < argc && argv[i][0] == '-' && argv[i][1] != '\0') {
        sig = parse_signal(argv[i] + 1);
        i++;
    }
    if (sig < 0) {
        fprintf(stderr, "kill: invalid signal\n");
        return 1;
    }
    if (i >= argc) {
        usage(argv[0]);
        return 1;
    }

    int status = 0;
    for (; i < argc; i++) {
        char *end = NULL;
        errno = 0;
        long pid = strtol(argv[i], &end, 10);
        if (errno != 0 || end == argv[i] || *end != '\0') {
            fprintf(stderr, "kill: invalid pid '%s'\n", argv[i]);
            status = 1;
            continue;
        }
        if (kill((pid_t)pid, sig) != 0) {
            fprintf(stderr, "kill: %ld: %s\n", pid, strerror(errno));
            status = 1;
        }
    }
    return status;
}
