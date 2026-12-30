// Build with -freuse-memory.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if !defined(_WIN32)
#include <pthread.h>
#include <sys/resource.h>
#endif

typedef struct {
    unsigned char* p;
    unsigned n;
    unsigned char v;
} Block;
#define N 30000
static Block b[N];
static unsigned long long state = 88172645463325252ULL;

static unsigned rnd(void) {
    state ^= state << 13;
    state ^= state >> 7;
    state ^= state << 17;
    return (unsigned)(state >> 11);
}
static int bad(const Block* x) {
    for (unsigned i = 0; i < x->n; i++)
        if (x->p[i] != x->v) return 1;
    return 0;
}
static unsigned size_of(int mode) {
    switch (mode) {
    case 0: return 1 + rnd() % 256;
    case 1: return 1 + rnd() % 1024;
    case 2: return 1000 + rnd() % 6000;
    case 3: return 5000 + rnd() % 40000;
    default: return rnd() % 8 ? 1 + rnd() % 500 : rnd() % 20000;
    }
}

#if defined(_WIN32)
static int stays_small(void) { return 1; }
#else
static void* p[300000];
static void use(int bytes, int size) {
    int n = bytes / size;
    for (int i = 0; i < n; i++) memset(p[i] = malloc(size), 1, size);
    for (int i = 0; i < n; i++) free(p[i]);
}
static void* use_60_mb(void* size) {
    use(60000000, *(const int*)size);
    return 0;
}
static long peak_kilobytes(void) {
    struct rusage u;
    getrusage(RUSAGE_SELF, &u);
    return u.ru_maxrss > 10000000 ? u.ru_maxrss / 1024 : u.ru_maxrss;
}

// Each round frees all its blocks before the next one takes blocks of another size.
static int stays_small(void) {
    static const int cycle[] = {100, 1000, 10000, 100000};
    for (int r = 0; r < 1000; r++) use(10000000, cycle[r % 4]);
    if (peak_kilobytes() > 60000) return 0;
    static const int sizes[] = {200, 1000, 2000, 4000, 8000, 16000};
    for (int s = 0; s < 6; s++) use(60000000, sizes[s]);
    for (int s = 0; s < 6; s++) {
        pthread_t t;
        if (pthread_create(&t, 0, use_60_mb, (void*)&sizes[s])) return 0;
        pthread_join(t, 0);
    }
    return peak_kilobytes() < 250000;
}
#endif

// No block may overlap another one, and calloc must return zeros also in reused memory.
static int stays_intact(void) {
    for (int r = 0; r < 12; r++) {
        int mode = rnd() % 5, keep = rnd() % 3 ? 0 : rnd() % 200;
        long total = 0;
        for (int i = 0; i < N; i++) {
            Block* x = &b[i];
            if (!x->p || (int)(rnd() % 1000) < keep) continue;
            if (bad(x)) return 0;
            free(x->p);
            x->p = 0;
        }
        for (int i = 0; i < N && total < 50000000; i++) {
            Block* x = &b[rnd() % N];
            if (x->p) continue;
            x->n = size_of(mode);
            x->v = (unsigned char)rnd();
            total += x->n;
            if (rnd() % 4 == 0) {
                x->p = calloc(1, x->n);
                for (unsigned k = 0; k < x->n; k++)
                    if (x->p[k]) return 0;
            } else {
                x->p = malloc(x->n);
            }
            memset(x->p, x->v, x->n);
            if (rnd() % 16) continue;
            unsigned n = size_of(mode), old = x->n;
            x->p = realloc(x->p, n);
            x->n = n < old ? n : old;
            if (bad(x)) return 0;
            x->n = n;
            memset(x->p, x->v, n);
        }
    }
    return 1;
}

int main(void) {
    if (!stays_small()) return 1;
    if (!stays_intact()) return 2;
    return 0;
}
