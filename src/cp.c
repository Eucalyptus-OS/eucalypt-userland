#include <dirent.h>
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

// Copy a single regular file from src to dst (creates/truncates dst).
static int copy_file(const char *src, const char *dst) {
    int in = open(src, O_RDONLY);
    if (in < 0) {
        fprintf(stderr, "cp: open %s: %s\n", src, strerror(errno));
        return -1;
    }

    struct stat st;
    mode_t mode = 0644;
    if (fstat(in, &st) == 0)
        mode = st.st_mode & 0777;

    int out = open(dst, O_CREAT | O_WRONLY | O_TRUNC, mode);
    if (out < 0) {
        fprintf(stderr, "cp: open %s: %s\n", dst, strerror(errno));
        close(in);
        return -1;
    }

    char buf[4096];
    for (;;) {
        ssize_t r = read(in, buf, sizeof(buf));
        if (r == 0)
            break;
        if (r < 0) {
            fprintf(stderr, "cp: read %s: %s\n", src, strerror(errno));
            close(in);
            close(out);
            return -1;
        }
        ssize_t off = 0;
        while (off < r) {
            ssize_t w = write(out, buf + off, (size_t)(r - off));
            if (w < 0) {
                fprintf(stderr, "cp: write %s: %s\n", dst, strerror(errno));
                close(in);
                close(out);
                return -1;
            }
            off += w;
        }
    }

    close(in);
    close(out);
    return 0;
}

// Join dir/name into out.
static int join_path(char *out, size_t outsz, const char *dir, const char *name) {
    int n = snprintf(out, outsz, "%s/%s", dir, name);
    if (n < 0 || (size_t)n >= outsz) {
        fprintf(stderr, "cp: path too long: %s/%s\n", dir, name);
        return -1;
    }
    return 0;
}

// Return basename of path (no allocation).
static const char *base_name(const char *path) {
    const char *b = strrchr(path, '/');
    return b ? b + 1 : path;
}

// Forward decl.
static int copy_path(const char *src, const char *dst, int recursive);

// Copy directory contents of src into dst (dst must exist).
static int copy_dir_contents(const char *src, const char *dst, int recursive) {
    DIR *d = opendir(src);
    if (!d) {
        fprintf(stderr, "cp: opendir %s: %s\n", src, strerror(errno));
        return -1;
    }

    int rc = 0;
    struct dirent *ent;
    while ((ent = readdir(d)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;

        char spath[512];
        char dpath[512];
        if (join_path(spath, sizeof(spath), src, ent->d_name) != 0 ||
            join_path(dpath, sizeof(dpath), dst, ent->d_name) != 0) {
            rc = -1;
            continue;
        }
        if (copy_path(spath, dpath, recursive) != 0)
            rc = -1;
    }

    closedir(d);
    return rc;
}

// Copy src to dst. If src is a dir, copies contents into dst (creating dst).
static int copy_path(const char *src, const char *dst, int recursive) {
    struct stat st;
    if (stat(src, &st) != 0) {
        fprintf(stderr, "cp: stat %s: %s\n", src, strerror(errno));
        return -1;
    }

    if (S_ISDIR(st.st_mode)) {
        if (!recursive) {
            fprintf(stderr, "cp: omitting directory '%s' (use -r)\n", src);
            return -1;
        }
        // Create dst dir if needed, then copy contents.
        if (mkdir(dst, st.st_mode & 0777) != 0 && errno != EEXIST) {
            fprintf(stderr, "cp: mkdir %s: %s\n", dst, strerror(errno));
            return -1;
        }
        return copy_dir_contents(src, dst, recursive);
    }

    return copy_file(src, dst);
}

static void usage(const char *argv0) {
    fprintf(stderr, "Usage: %s [-r] <src> <dst>\n", argv0);
    fprintf(stderr, "       %s [-r] <src> <dir>   (copy into dir)\n", argv0);
}

int main(int argc, char *argv[]) {
    int recursive = 0;
    int argi = 1;

    if (argi < argc && strcmp(argv[argi], "-r") == 0) {
        recursive = 1;
        argi++;
    }

    if (argc - argi != 2) {
        usage(argv[0]);
        return 1;
    }

    const char *src = argv[argi];
    const char *dst = argv[argi + 1];

    struct stat srcst;
    if (stat(src, &srcst) != 0) {
        fprintf(stderr, "cp: %s: %s\n", src, strerror(errno));
        return 1;
    }

    // If dst is an existing directory, copy src into it.
    struct stat dstst;
    char dstbuf[512];
    const char *target = dst;
    if (stat(dst, &dstst) == 0 && S_ISDIR(dstst.st_mode)) {
        if (join_path(dstbuf, sizeof(dstbuf), dst, base_name(src)) != 0)
            return 1;
        target = dstbuf;
    }

    // Special case: "cp -r /ram/bin /bins" when target exists as dir means
    // copy contents; but also allow "cp -r /ram/bin /bins" to work as expected.
    if (S_ISDIR(srcst.st_mode) && recursive) {
        // If target is an existing dir, copy contents into it (so /ram/bin -> /bins).
        struct stat tst;
        if (stat(target, &tst) == 0 && S_ISDIR(tst.st_mode))
            return copy_dir_contents(src, target, 1) == 0 ? 0 : 1;
        // Otherwise create target dir and copy contents.
        if (mkdir(target, srcst.st_mode & 0777) != 0 && errno != EEXIST) {
            fprintf(stderr, "cp: mkdir %s: %s\n", target, strerror(errno));
            return 1;
        }
        return copy_dir_contents(src, target, 1) == 0 ? 0 : 1;
    }

    return copy_path(src, target, recursive) == 0 ? 0 : 1;
}
