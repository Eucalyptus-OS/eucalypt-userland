#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
    uid_t uid = getuid();
    gid_t gid = getgid();
    printf("uid=%u(%u) gid=%u(%u) euid=%u(%u) egid=%u(%u)\n",
           (unsigned)uid, (unsigned)uid,
           (unsigned)gid, (unsigned)gid,
           (unsigned)geteuid(), (unsigned)geteuid(),
           (unsigned)getegid(), (unsigned)getegid());
    return 0;
}
