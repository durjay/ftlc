// ru_maxrss counts bytes on macOS and units of 1024 bytes elsewhere, for the process and for a child.
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>

#ifdef __APPLE__
enum { unit = 1 };
#else
enum { unit = 1024 };
#endif

static int plausible(long maxrss) {
    long mb = maxrss / (1024 * 1024 / unit);
    return mb >= 16 && mb < 1024;
}

int main(void) {
    size_t n = (size_t)64 << 20;
    volatile char* p = malloc(n);
    if (!p) return 1;
    for (size_t i = 0; i < n; i += 1024) p[i] = 1;
    struct rusage u;
    if (getrusage(RUSAGE_SELF, &u) || !plausible(u.ru_maxrss)) return 2;
    pid_t pid = fork();
    if (pid < 0) return 3;
    if (!pid) {
        volatile char* q = malloc(n);
        if (!q) _exit(1);
        for (size_t i = 0; i < n; i += 1024) q[i] = 1;
        _exit(0);
    }
    int status;
    if (wait4(pid, &status, 0, &u) != pid || status || !plausible(u.ru_maxrss)) return 4;
    if (getrusage(RUSAGE_CHILDREN, &u) || !plausible(u.ru_maxrss)) return 5;
    return 0;
}
