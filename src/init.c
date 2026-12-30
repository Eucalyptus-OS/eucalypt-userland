#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
#include <termios.h> 

static void exec_program(const char *path, const char *name) {
    char *const argv[] = { (char *)name, NULL };
    char *const envp[] = {
        "PATH=/ram/bin:/bins:/bin",
        "HOME=/home",
        "TERM=eucalypt",
        NULL
    };
    execve(path, argv, envp);
}

static pid_t spawn(const char *path, const char *name) {
    pid_t pid = fork();
    if (pid == 0) {
        exec_program(path, name);
        fprintf(stderr, "init: exec %s failed: %s\n", path, strerror(errno));
        _exit(127);
    }
    if (pid < 0)
        fprintf(stderr, "init: fork failed: %s\n", strerror(errno));
    return pid;
}

int main(void) {
    struct termios t;
    if (tcgetattr(0, &t) == 0) {
        t.c_lflag &= ~(ECHO | ICANON);
        tcsetattr(0, TCSANOW, &t);
    }
    if (tcgetattr(0, &t) == 0)
        fprintf(stderr, "init: echo is %s\n", (t.c_lflag & ECHO) ? "ON" : "off");
    else
        fprintf(stderr, "init: tcgetattr failed: %s\n", strerror(errno));
    if (chdir("/home") != 0)
        fprintf(stderr, "init: cannot enter /home: %s\n", strerror(errno));

    spawn("/ram/bin/nano-X", "nano-X");
    sleep(2);
    spawn("/ram/bin/nxclock", "nxclock");
    sleep(1);
    spawn("/ram/bin/nxeyes", "nxeyes");
    spawn("/ram/bin/tmterm", "txtetris");

    for (;;) {
        if (wait(NULL) < 0)
            sleep(1);
    }
}