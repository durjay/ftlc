// Compile with own_struct_tags_two_lib.c, in either order: this file has structures of its own, the other the library's.
struct packet {
    struct linger { char tag; short len; } l;
    int n;
};
struct iovec { char c; };
struct timeval { char tag; int id; };

// Both files define these. A pointer to a structure whose name the library has is a pointer to the structure of each file.
struct option { struct option* next; int val; };
struct event { struct iovec *first, last; };
struct queue { struct part { struct timeval* time; }* part; };
struct alarm { struct tm* when; };

struct S { int size, n; } s = {.size = sizeof(union pollfd { char c; double d; }), 2};
union pollfd u = {'x'};
enum { TM_SIZE = sizeof(struct tm { char tag; int id; }) };

int library_linger(void), library_iovec(void), library_timeval(void);
int sum(struct option* o), library_event(void), library_queue(void), library_alarm(void);
int linger_len(struct linger* l) { return l->len; }
struct timeval* own_time(void) {
    static struct timeval t = {'o', 8};
    return &t;
}
int own_id(struct timeval* t) { return t->id; }
int pass_own_time(void);
struct timeval shared = {'s', 11};
struct timeval* current = &shared;

int main(void) {
    struct packet p = {{'a', 7}, 9};
    struct iovec v = {'v'};
    struct timeval t = {'t', 3};
    struct tm m = {'m', 4};
    if (p.l.tag != 'a' || p.l.len != 7 || linger_len(&p.l) != 7 || p.n != 9) return 1;
    if (v.c != 'v' || sizeof v != 1 || t.tag != 't' || t.id != 3) return 2;
    if (s.size != sizeof(double) || s.n != 2 || u.c != 'x') return 3;
    if (m.tag != 'm' || m.id != 4 || TM_SIZE != sizeof m) return 7;
    if (own_time()->id != 8 || pass_own_time() != 8 || shared.id + current->id != 22) return 8;
    struct option b = {0, 2}, a = {&b, 1};
    struct event e = {&v, v};
    struct part part = {&t};
    struct queue q = {&part};
    struct alarm alarm = {&m};
    if (sum(&a) != 3 || a.next->val != 2 || sizeof e.last != 1 || e.first->c != 'v') return 9;
    if ((char*)(q.part->time + 1) - (char*)&t != sizeof t || alarm.when->id != 4) return 10;
    if (library_event() || library_queue() || library_alarm()) return 11;
    return library_linger() ? 4 : library_iovec() ? 5 : library_timeval() ? 6 : 0;
}
