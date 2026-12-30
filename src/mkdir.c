#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static int make_one(const char *path, int parents) {
    if (mkdir(path, 0755) == 0)
        return 0;

    int saved_errno = errno;
    if (parents && saved_errno == EEXIST) {
        struct stat st;
        if (stat(path, &st) == 0) {
            if (S_ISDIR(st.st_mode))
                return 0;
            errno = ENOTDIR;
        }
    } else {
        errno = saved_errno;
    }
    fprintf(stderr, "mkdir: %s: %s\n", path, strerror(errno));
    return -1;
}

static int make_parents(const char *path) {
    char copy[512];
    size_t len = strlen(path);
    if (len == 0 || len >= sizeof(copy)) {
        fprintf(stderr, "mkdir: invalid or too-long path\n");
        return -1;
    }
    memcpy(copy, path, len + 1);

    int result = 0;
    char *component = copy + (copy[0] == '/' ? 1 : 0);
    for (char *p = component;; p++) {
        if (*p != '/' && *p != '\0')
            continue;

        char end = *p;
        *p = '\0';
        if (*copy && strcmp(copy, ".") != 0 && make_one(copy, 1) != 0)
            result = -1;
        *p = end;
        if (result != 0 || end == '\0')
            break;
    }
    return result;
}

int main(int argc, char **argv) {
    int parents = 0;
    int argi = 1;
    if (argi < argc && strcmp(argv[argi], "-p") == 0) {
        parents = 1;
        argi++;
    }
    if (argi < argc && strcmp(argv[argi], "--") == 0)
        argi++;
    if (argi >= argc) {
        fprintf(stderr, "Usage: %s [-p] <directory>...\n", argv[0]);
        return 2;
    }

    int status = 0;
    for (; argi < argc; argi++) {
        if ((parents ? make_parents(argv[argi]) : make_one(argv[argi], 0)) != 0)
            status = 1;
    }
    return status;
}
