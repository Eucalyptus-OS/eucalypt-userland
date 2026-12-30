#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Print the last N lines of each file (or stdin) using a bounded line ring.

static int tail_stream(FILE *f, const char *name, int n) {
    char **lines = calloc((size_t)n, sizeof(char *));
    if (!lines) {
        fprintf(stderr, "tail: out of memory\n");
        return -1;
    }
    char *line = NULL;
    size_t cap = 0;
    ssize_t len;
    int count = 0;
    int next = 0;

    while ((len = getline(&line, &cap, f)) != -1) {
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';
        char *copy = malloc((size_t)len + 1);
        if (!copy) {
            fprintf(stderr, "tail: out of memory\n");
            free(line);
            for (int i = 0; i < count; i++)
                free(lines[i]);
            free(lines);
            return -1;
        }
        memcpy(copy, line, (size_t)len + 1);
        free(lines[next]);
        lines[next] = copy;
        next = (next + 1) % n;
        if (count < n)
            count++;
    }
    free(line);

    if (ferror(f)) {
        fprintf(stderr, "tail: %s: %s\n", name ? name : "standard input", strerror(errno));
        for (int i = 0; i < count; i++)
            free(lines[i]);
        free(lines);
        return -1;
    }

    int start = (count < n) ? 0 : next;
    for (int i = 0; i < count; i++) {
        int idx = (start + i) % n;
        printf("%s\n", lines[idx]);
        free(lines[idx]);
    }
    free(lines);
    return 0;
}

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-n <lines>] [file...]\n", argv0);
}

int main(int argc, char *argv[]) {
    int n = 10;
    int i = 1;
    if (i < argc && strcmp(argv[i], "-n") == 0) {
        if (i + 1 >= argc) {
            usage(argv[0]);
            return 1;
        }
        char *end = NULL;
        long v = strtol(argv[i + 1], &end, 10);
        if (v <= 0 || *end != '\0' || end == argv[i + 1]) {
            fprintf(stderr, "tail: invalid number of lines '%s'\n", argv[i + 1]);
            return 1;
        }
        n = (int)v;
        i += 2;
    }

    int status = 0;
    if (i >= argc) {
        if (tail_stream(stdin, NULL, n) != 0)
            status = 1;
        return status;
    }

    int show_name = argc - i > 1;
    int first = 1;
    for (; i < argc; i++) {
        FILE *f = fopen(argv[i], "r");
        if (!f) {
            fprintf(stderr, "tail: %s: %s\n", argv[i], strerror(errno));
            status = 1;
            continue;
        }
        if (show_name) {
            if (!first)
                printf("\n");
            printf("==> %s <==\n", argv[i]);
        }
        first = 0;
        if (tail_stream(f, argv[i], n) != 0)
            status = 1;
        fclose(f);
    }
    return status;
}
