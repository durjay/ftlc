// A program's own types keep their members when they have the name of a multicast structure of <netinet/in.h>.
typedef struct group_source_req filter;
struct chain { struct group_req* first; };
struct group_source_req { char tag; };
struct group_req { struct group_req* next; int id; };
struct packet {
    struct ip_mreqn { char tag; short len; } a;
    union ip_mreq_source { char c; short s; } b;
    int n;
};

static int group_req(int ip_mreqn) { return ip_mreqn + 1; }

int main(void) {
    struct packet p = {{'a', 7}, {'b'}, 9};
    struct group_req r = {0, 5};
    struct chain c = {&r};
    if (sizeof(filter) != 1 || c.first->id != 5) return 1;
    if (p.a.tag != 'a' || p.a.len != 7 || sizeof p.b != 2 || p.n != 9) return 2;
    return group_req(1) != 2;
}
