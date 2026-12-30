#include <stdio.h>
#include <time.h>

int main(void) {
    struct timespec ts;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0) {
        perror("clock_gettime");
        return 1;
    }
    long long secs = (long long)ts.tv_sec;
    long long hours = secs / 3600;
    long long mins = (secs % 3600) / 60;
    printf("up %lld:%02lld:%02lld\n", hours, mins, secs % 60);
    return 0;
}
