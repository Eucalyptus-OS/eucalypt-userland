#include <dirent.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <abi/syscalls.h>

typedef long scw;
extern long __do_syscall_ret(unsigned long);
extern scw __do_syscall3(long, scw, scw, scw);

static void report(const char *name, int ok) {
    printf("init: %s %s\n", name, ok ? "OK" : "FAIL");
}

static void spawn(const char *path, const char *name, const char *arg) {
    pid_t pid = fork();
    if (pid == 0) {
        char *argv[3];
        int i = 0;
        argv[i++] = (char *)name;
        if (arg)
            argv[i++] = (char *)arg;
        argv[i] = NULL;
        char *const envp[] = { "PATH=/ram/bin:/bin", "HOME=/home", NULL };
        execve(path, argv, envp);
        printf("init: execve(%s) failed: %s\n", path, strerror(errno));
        _exit(127);
    } else if (pid < 0) {
        printf("init: fork for %s failed: %s\n", name, strerror(errno));
    }
}

static void print_motd(void) {
    printf("\n");
    printf("  eucalypt os\n");
    printf("  shell: /ram/bin/sh   home: /home (ramfs)\n");
    printf("  tip:   run 'desktop' for the GUI\n");
    printf("  tip:   run 'install /dev/sda' to persist /bins\n");
    printf("\n");
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    printf("init: start (mlibc build)\n");

    pid_t pid = getpid();
    report("getpid", pid > 0);

    uid_t uid = getuid();
    gid_t gid = getgid();
    printf("init: uid=%u gid=%u\n", (unsigned)uid, (unsigned)gid);
    report("getuid/getgid", 1);

    struct utsname uts;
    if (uname(&uts) == 0) {
        printf("init: uname sysname=%s machine=%s\n", uts.sysname, uts.machine);
        report("uname", strcmp(uts.sysname, "Eucalypt") == 0);
    } else {
        report("uname", 0);
    }

    // Default to writable home.
    if (chdir("/home") != 0)
        chdir("/");

    char cwd[256];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("init: cwd=%s\n", cwd);
        report("getcwd", 1);
    } else {
        report("getcwd", 0);
    }

    char *p = malloc(256);
    if (p) {
        strcpy(p, "heap works");
        free(p);
        report("malloc/free", 1);
    } else {
        report("malloc/free", 0);
    }

    // Quick listing of available binaries.
    DIR *d = opendir("/ram/bin");
    if (d) {
        int seen = 0;
        struct dirent *ent;
        while ((ent = readdir(d)) != NULL) {
            if (ent->d_name[0] != '.')
                seen++;
        }
        closedir(d);
        printf("init: /ram/bin entries=%d\n", seen);
        report("opendir/readdir", seen > 0);
    } else {
        report("opendir/readdir", 0);
    }

    print_motd();

    // Boot into an interactive shell; the compositor can be started with `desktop`.
    printf("init: starting /ram/bin/sh\n");
    spawn("/ram/bin/sh", "sh", NULL);

    // Reap children forever (init must not exit).
    for (;;) {
        int st = 0;
        int r = (int)__do_syscall_ret(
            (unsigned long)__do_syscall3(SYS_WAITPID, -1, (scw)&st, 0));
        if (r < 0) {
            // Nothing to reap / error; avoid busy-looping.
            for (volatile int i = 0; i < 1000000; i++) { }
        } else {
            printf("init: reaped pid=%d status=%d\n", r, st);
        }
    }
}
