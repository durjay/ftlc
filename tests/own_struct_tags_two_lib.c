#include <sys/socket.h>
#define TIME_HEADER <sys/time.h>
#include TIME_HEADER
#include <sys/uio.h>

struct timeval;

// Only passes on pointers to the other file's structure.
struct timeval* own_time(void);
int own_id(struct timeval* t);
extern struct timeval shared, *current;
int pass_own_time(void) {
    if (own_id(&shared) != 11 || own_id(current) != 11) return 0;
    struct timeval* (*get)(void) = own_time;
    int (*id)(struct timeval*) = own_id;
    return id(get());
}

int library_linger(void) {
    struct linger l = {1, 70000};
    return l.l_onoff != 1 || l.l_linger != 70000;
}

// Only pointers, but the size matters.
static void copy(struct iovec* to, const struct iovec* from) { *to = *from; }
static struct iovec* second(struct iovec* v) { return v + 1; }

int library_iovec(void) {
    long from[4] = {1, 2, 3, 4}, to[2] = {0, 0};
    copy((void*)to, second((void*)from));
    return to[0] != 3 || to[1] != 4;
}

int library_timeval(void) {
    struct timeval t = {0, 0};
    return gettimeofday(&t, 0) || t.tv_sec < 1000;
}
