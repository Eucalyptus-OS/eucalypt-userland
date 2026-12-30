#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// Minimal test(1) for use in shell && / || chains.

static int file_test(const char *op, const char *path) {
    struct stat st;
    if (stat(path, &st) != 0)
        return 0;
    if (strcmp(op, "-e") == 0) return 1;
    if (strcmp(op, "-f") == 0) return S_ISREG(st.st_mode);
    if (strcmp(op, "-d") == 0) return S_ISDIR(st.st_mode);
    if (strcmp(op, "-c") == 0) return S_ISCHR(st.st_mode);
    if (strcmp(op, "-b") == 0) return S_ISBLK(st.st_mode);
    if (strcmp(op, "-s") == 0) return st.st_size > 0;
    if (strcmp(op, "-r") == 0) return (st.st_mode & 0444) != 0;
    if (strcmp(op, "-w") == 0) return (st.st_mode & 0222) != 0;
    if (strcmp(op, "-x") == 0) return (st.st_mode & 0111) != 0 || S_ISDIR(st.st_mode);
    return -1;
}

int main(int argc, char *argv[]) {
    if (argc == 2)
        return argv[1][0] != '\0' ? 0 : 1;

    if (argc == 3) {
        const char *op = argv[1];
        if (strcmp(op, "-n") == 0) return argv[2][0] != '\0' ? 0 : 1;
        if (strcmp(op, "-z") == 0) return argv[2][0] == '\0' ? 0 : 1;
        int r = file_test(op, argv[2]);
        if (r < 0) {
            fprintf(stderr, "test: unknown operator '%s'\n", op);
            return 2;
        }
        return r ? 0 : 1;
    }

    if (argc == 4) {
        const char *a = argv[1], *op = argv[2], *b = argv[3];
        if (strcmp(op, "=") == 0) return strcmp(a, b) == 0 ? 0 : 1;
        if (strcmp(op, "!=") == 0) return strcmp(a, b) != 0 ? 0 : 1;
        char *ea = NULL, *eb = NULL;
        long la = strtol(a, &ea, 10);
        long lb = strtol(b, &eb, 10);
        if (ea == a || *ea != '\0' || eb == b || *eb != '\0') {
            fprintf(stderr, "test: invalid integer operand\n");
            return 2;
        }
        if (strcmp(op, "-eq") == 0) return la == lb ? 0 : 1;
        if (strcmp(op, "-ne") == 0) return la != lb ? 0 : 1;
        if (strcmp(op, "-lt") == 0) return la < lb ? 0 : 1;
        if (strcmp(op, "-le") == 0) return la <= lb ? 0 : 1;
        if (strcmp(op, "-gt") == 0) return la > lb ? 0 : 1;
        if (strcmp(op, "-ge") == 0) return la >= lb ? 0 : 1;
        fprintf(stderr, "test: unknown operator '%s'\n", op);
        return 2;
    }

    fprintf(stderr, "Usage: test [expr]\n");
    return 2;
}
