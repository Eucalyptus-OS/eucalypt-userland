#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Fixed-string grep with -i, -n, -v, -l and -h.

static int contains(const char *haystack, const char *needle, int ignore_case) {
    if (!*needle)
        return 1;
    for (; *haystack; haystack++) {
        const char *h = haystack;
        const char *n = needle;
        while (*n) {
            int a = ignore_case ? tolower((unsigned char)*h) : (unsigned char)*h;
            int b = ignore_case ? tolower((unsigned char)*n) : (unsigned char)*n;
            if (!a || a != b)
                break;
            h++;
            n++;
        }
        if (!*n)
            return 1;
    }
    return 0;
}

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-i] [-n] [-v] [-l] [-h] <pattern> [file...]\n", argv0);
}

static int grep_stream(FILE *f, const char *name, const char *pattern,
                       int ignore_case, int line_no, int invert, int list_files,
                       int show_name) {
    char *line = NULL;
    size_t cap = 0;
    ssize_t len;
    unsigned long lineno = 0;
    int found = 0;

    while ((len = getline(&line, &cap, f)) != -1) {
        lineno++;
        // Strip the trailing newline for matching.
        if (len > 0 && line[len - 1] == '\n')
            line[len - 1] = '\0';
        int match = contains(line, pattern, ignore_case);
        if (invert)
            match = !match;
        if (!match)
            continue;
        found = 1;
        if (list_files) {
            if (name)
                printf("%s\n", name);
            else
                printf("(standard input)\n");
            break;
        }
        if (show_name)
            printf("%s:", name);
        if (line_no)
            printf("%lu:", lineno);
        printf("%s\n", line);
    }

    if (ferror(f)) {
        fprintf(stderr, "grep: %s: %s\n", name ? name : "standard input", strerror(errno));
        free(line);
        return -1;
    }
    free(line);
    return found;
}

int main(int argc, char *argv[]) {
    int ignore_case = 0, line_no = 0, invert = 0, list_files = 0, no_name = 0;
    int i = 1;
    while (i < argc && argv[i][0] == '-' && argv[i][1] != '\0') {
        if (strcmp(argv[i], "--") == 0) {
            i++;
            break;
        }
        for (const char *p = argv[i] + 1; *p; p++) {
            switch (*p) {
                case 'i': ignore_case = 1; break;
                case 'n': line_no = 1; break;
                case 'v': invert = 1; break;
                case 'l': list_files = 1; break;
                case 'h': no_name = 1; break;
                default:
                    usage(argv[0]);
                    return 1;
            }
        }
        i++;
    }
    if (i >= argc) {
        usage(argv[0]);
        return 1;
    }

    const char *pattern = argv[i++];
    int any_match = 0;
    int error = 0;
    if (i >= argc) {
        int r = grep_stream(stdin, NULL, pattern, ignore_case, line_no,
                            invert, list_files, 0);
        if (r < 0)
            error = 1;
        else if (r > 0)
            any_match = 1;
    } else {
        int show_name = !no_name && argc - i > 1;
        for (; i < argc; i++) {
            FILE *f = fopen(argv[i], "r");
            if (!f) {
                fprintf(stderr, "grep: %s: %s\n", argv[i], strerror(errno));
                error = 1;
                continue;
            }
            int r = grep_stream(f, argv[i], pattern, ignore_case, line_no,
                                invert, list_files, show_name);
            fclose(f);
            if (r < 0)
                error = 1;
            else if (r > 0)
                any_match = 1;
        }
    }
    if (error)
        return 2;
    return any_match ? 0 : 1;
}
