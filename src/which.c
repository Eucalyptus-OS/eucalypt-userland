#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

static int executable(const char *path) {
    struct stat st;
    return stat(path, &st) == 0 && S_ISREG(st.st_mode) && (st.st_mode & 0111);
}

static int find_command(const char *command, char *result, size_t result_size) {
    if (strchr(command, '/')) {
        if (executable(command)) {
            snprintf(result, result_size, "%s", command);
            return 1;
        }
        return 0;
    }

    const char *path = getenv("PATH");
    if (!path)
        return 0;

    while (*path) {
        const char *end = strchr(path, ':');
        size_t dir_len = end ? (size_t)(end - path) : strlen(path);
        int n;
        if (dir_len == 0) {
            n = snprintf(result, result_size, "./%s", command);
        } else {
            int slash = path[dir_len - 1] != '/';
            n = snprintf(result, result_size, "%.*s%s%s",
                         (int)dir_len, path, slash ? "/" : "", command);
        }
        if (n > 0 && (size_t)n < result_size && executable(result))
            return 1;
        if (!end)
            break;
        path = end + 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <command>...\n", argv[0]);
        return 2;
    }

    int status = 0;
    for (int i = 1; i < argc; i++) {
        char path[512];
        if (find_command(argv[i], path, sizeof(path)))
            puts(path);
        else {
            fprintf(stderr, "which: %s: not found\n", argv[i]);
            status = 1;
        }
    }
    return status;
}
