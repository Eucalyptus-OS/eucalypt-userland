#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

static void delay(void) {
    for (volatile long i = 0; i < 200000000L; i++);
}

int main(void) {
    printf("background: start pid=%d\n", getpid());

    int p1 = fork();
    if (p1 == 0) {
        _exit(11);
    }

    delay();

    int p2 = fork();
    if (p2 == 0) {
        delay();
        _exit(22);
    }

    delay();

    int st = 0;
    int r2 = waitpid(p2, &st, 0);
    printf("background: waited p2=%d got=%d status=%d\n", p2, r2, st);

    int r1 = waitpid(p1, &st, 0);
    printf("background: waited p1=%d got=%d status=%d\n", p1, r1, st);

    printf("background: done\n");
    return 0;
}
