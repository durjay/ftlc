// Source-specific multicast: the structures and options of <netinet/in.h>, and datagrams that are let through by source.
#include <arpa/inet.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#define CHECK(x) do { if (!(x)) return __LINE__; } while (0)

static struct in_addr group, only_by_source, any_source, source, other, loopback;
#ifdef __APPLE__
// macOS delivers datagrams of a blocked source all the same, and ignores imr_ifindex in IP_ADD_MEMBERSHIP.
static const int macos = 1;
#else
static const int macos = 0;
#endif

static int receiver(unsigned short* port) {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in a;
    socklen_t n = sizeof a;
    struct timeval wait = {0, 200000};
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    if (bind(s, (struct sockaddr*)&a, sizeof a) || getsockname(s, (struct sockaddr*)&a, &n)) return -1;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &wait, sizeof wait);
    *port = a.sin_port;
    return s;
}

// Sends one datagram from 127.0.0.1 to the group: does the socket get it?
static int arrives(int s, unsigned short port) {
    int out = socket(AF_INET, SOCK_DGRAM, 0);
    struct sockaddr_in a;
    char c = 'x';
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr = loopback;
    setsockopt(out, IPPROTO_IP, IP_MULTICAST_IF, &loopback, sizeof loopback);
    bind(out, (struct sockaddr*)&a, sizeof a);
    a.sin_addr = group;
    a.sin_port = port;
    long sent = sendto(out, &c, 1, 0, (struct sockaddr*)&a, sizeof a);
    close(out);
    return sent == 1 && recv(s, &c, 1, 0) == 1;
}

static struct sockaddr_storage storage(struct in_addr ip) {
    struct sockaddr_storage st;
    struct sockaddr_in a;
    memset(&st, 0, sizeof st);
    memset(&a, 0, sizeof a);
    a.sin_family = AF_INET;
    a.sin_addr = ip;
    memcpy(&st, &a, sizeof a);
    return st;
}

static int by_address(void) {
    unsigned short port;
    int s = receiver(&port);
    struct ip_mreq_source m;
    CHECK(s >= 0);
    group = only_by_source;
    m.imr_multiaddr = group;
    m.imr_interface = loopback;
    m.imr_sourceaddr = other;
    CHECK(!setsockopt(s, IPPROTO_IP, IP_ADD_SOURCE_MEMBERSHIP, &m, sizeof m));
    CHECK(!arrives(s, port));
    m.imr_sourceaddr = source;
    CHECK(!setsockopt(s, IPPROTO_IP, IP_ADD_SOURCE_MEMBERSHIP, &m, sizeof m));
    CHECK(arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, IP_DROP_SOURCE_MEMBERSHIP, &m, sizeof m));
    CHECK(!arrives(s, port));
    CHECK(setsockopt(s, IPPROTO_IP, IP_ADD_SOURCE_MEMBERSHIP, &m, 4));
    close(s);

    s = receiver(&port);
    struct ip_mreq any;
    group = any_source;
    m.imr_multiaddr = any.imr_multiaddr = group;
    any.imr_interface = loopback;
    CHECK(!setsockopt(s, IPPROTO_IP, IP_ADD_MEMBERSHIP, &any, sizeof any));
    CHECK(arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, IP_BLOCK_SOURCE, &m, sizeof m));
    CHECK(macos || !arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, IP_UNBLOCK_SOURCE, &m, sizeof m));
    CHECK(arrives(s, port));
    close(s);
    return 0;
}

static int by_index(unsigned int lo) {
    unsigned short port;
    int s = receiver(&port);
    struct group_source_req g;
    CHECK(s >= 0);
    group = only_by_source;
    memset(&g, 0, sizeof g);
    g.gsr_interface = lo;
    g.gsr_group = storage(group);
    g.gsr_source = storage(other);
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_JOIN_SOURCE_GROUP, &g, sizeof g));
    CHECK(!arrives(s, port));
    g.gsr_source = storage(source);
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_JOIN_SOURCE_GROUP, &g, sizeof g));
    CHECK(arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_LEAVE_SOURCE_GROUP, &g, sizeof g));
    CHECK(!arrives(s, port));
    close(s);

    s = receiver(&port);
    struct group_req r;
    memset(&r, 0, sizeof r);
    r.gr_interface = lo;
    group = any_source;
    r.gr_group = g.gsr_group = storage(group);
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_JOIN_GROUP, &r, sizeof r));
    CHECK(arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_BLOCK_SOURCE, &g, sizeof g));
    CHECK(macos || !arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_UNBLOCK_SOURCE, &g, sizeof g));
    CHECK(arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, MCAST_LEAVE_GROUP, &r, sizeof r));
    CHECK(!arrives(s, port));

    struct ip_mreqn n;
    n.imr_multiaddr = group;
    n.imr_address.s_addr = 0;
    n.imr_ifindex = (int)lo;
    CHECK(!setsockopt(s, IPPROTO_IP, IP_ADD_MEMBERSHIP, &n, sizeof n));
    CHECK(macos || arrives(s, port));
    CHECK(!setsockopt(s, IPPROTO_IP, IP_MULTICAST_IF, &n, sizeof n));
    close(s);
    return 0;
}

static int version6(unsigned int lo) {
    int s = socket(AF_INET6, SOCK_DGRAM, 0);
    struct group_source_req g;
    struct sockaddr_in6 a;
    if (s < 0) return 0;
    memset(&g, 0, sizeof g);
    memset(&a, 0, sizeof a);
    g.gsr_interface = lo;
    a.sin6_family = AF_INET6;
    inet_pton(AF_INET6, "ff31::1234", &a.sin6_addr);
    memcpy(&g.gsr_group, &a, sizeof a);
    inet_pton(AF_INET6, "::1", &a.sin6_addr);
    memcpy(&g.gsr_source, &a, sizeof a);
    CHECK(!setsockopt(s, IPPROTO_IPV6, MCAST_JOIN_SOURCE_GROUP, &g, sizeof g));
    CHECK(setsockopt(s, IPPROTO_IPV6, MCAST_JOIN_SOURCE_GROUP, &g, sizeof g));
    CHECK(!setsockopt(s, IPPROTO_IPV6, MCAST_LEAVE_SOURCE_GROUP, &g, sizeof g));
    close(s);
    return 0;
}

int main(void) {
    unsigned int lo = 1;  // the loopback interface
    int r;
    only_by_source.s_addr = inet_addr("232.1.2.3");  // 232.0.0.0/8 is for source-specific multicast
    any_source.s_addr = inet_addr("239.1.2.3");
    source.s_addr = loopback.s_addr = inet_addr("127.0.0.1");
    other.s_addr = inet_addr("10.9.8.7");
    if ((r = by_address()) || (r = by_index(lo)) || (r = version6(lo))) return r;
    return 0;
}
