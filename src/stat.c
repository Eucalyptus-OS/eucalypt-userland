#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static const char *file_type(mode_t mode) {
    if (S_ISDIR(mode)) return "directory";
    if (S_ISCHR(mode)) return "character device";
    if (S_ISBLK(mode)) return "block device";
    if (S_ISFIFO(mode)) return "fifo";
    if (S_ISLNK(mode)) return "symbolic link";
    if (S_ISSOCK(mode)) return "socket";
    if (S_ISREG(mode)) return "regular file";
    return "unknown";
}

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s <file>...\n", argv0);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        usage(argv[0]);
        return 1;
    }

    int status = 0;
    for (int i = 1; i < argc; i++) {
        struct stat st;
        if (stat(argv[i], &st) != 0) {
            fprintf(stderr, "stat: %s: %s\n", argv[i], strerror(errno));
            status = 1;
            continue;
        }
        printf("  File: %s\n", argv[i]);
        printf("  Type: %s\n", file_type(st.st_mode));
        printf("  Size: %lld\tBlocks: %lld\n",
               (long long)st.st_size, (long long)st.st_blocks);
        printf("Access: (%04o)\n", (unsigned)(st.st_mode & 07777));
        printf("  Link: %llu\tUid: %u\tGid: %u\n",
               (unsigned long long)st.st_nlink, (unsigned)st.st_uid, (unsigned)st.st_gid);
    }
    return status;
}
