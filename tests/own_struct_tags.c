// A program's own structures keep their members when they have the name of one of the library's.
typedef struct ip_mreq group;
struct node { struct timeval* next; volatile struct timeval* last; };
struct packet {
    struct iovec* chain;
    struct linger { char tag; short len; } l;
    struct iovec { struct iovec* next; int id; } v;
    union pollfd { char c; double d; } u;
    int n;
};
struct ip_mreq { char c; };
struct timeval { struct timeval* next; int id; };

int main(void) {
    struct packet p = {0, {'a', 7}, {0, 5}, {'b'}, 9};
    struct linger l = p.l;
    struct timeval t = {0, 3};
    struct node n = {&t, &t};
    p.chain = &p.v;
    if (l.tag != 'a' || l.len != 7 || sizeof l != 4 || p.n != 9) return 1;
    if (p.chain->id != 5 || p.u.c != 'b' || sizeof(union pollfd) != sizeof(double)) return 2;
    if (sizeof(group) != 1 || n.next->id != 3 || sizeof *n.last != sizeof t) return 3;
    struct outer { struct linger { double d; } l; } o = {{2.5}};
    return o.l.d != 2.5 || sizeof(struct linger) != sizeof(double) ? 4 : 0;
}
