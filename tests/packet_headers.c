// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// The packet structures of <netinet/ip.h>, <netinet/ip6.h>, <netinet/tcp.h>, <netinet/udp.h>, <netinet/ip_icmp.h>,
// <netinet/icmp6.h>, <net/ethernet.h> and <netinet/if_ether.h>. Linux and macOS, C and C++. Exits 0.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <net/if.h>
#include <netinet/in.h>
#include <netinet/in_systm.h>
#include <arpa/inet.h>
#include <net/ethernet.h>
#include <net/if_arp.h>
#include <netinet/if_ether.h>
#include <netinet/ip.h>
#include <netinet/ip6.h>
#include <netinet/ip_icmp.h>
#include <netinet/icmp6.h>
#include <netinet/tcp.h>
#include <netinet/udp.h>
#if defined(__linux__)
#include <unistd.h>
#endif

static int failed;
#define CHECK(x) \
  do { \
    if (!(x)) printf("FAIL line %d: %s\n", __LINE__, #x), failed = 1; \
  } while (0)

#if defined(__linux__)
// Enumerators, so they obey scope.
struct states { int TCP_LISTEN, TCP_CLOSE; };
#if defined(__cplusplus)
enum class State { TCP_ESTABLISHED = 9, TCP_CA_Open };
#endif
#endif

static unsigned short checksum(const void* p, unsigned long n) {
  const unsigned char* b = (const unsigned char*)p;
  unsigned long s = 0;
  for (unsigned long i = 0; i < n; i += 2) s += (unsigned long)(b[i] << 8 | b[i + 1]);
  while (s >> 16) s = (s & 0xffff) + (s >> 16);
  return htons((unsigned short)~s);
}

int main(void) {
  CHECK(sizeof(struct ip) == 20 && sizeof(struct ip6_hdr) == 40 && sizeof(struct tcphdr) == 20);
  CHECK(sizeof(struct udphdr) == 8 && sizeof(struct icmp) == 28 && sizeof(struct icmp6_hdr) == 8);
  CHECK(sizeof(struct ether_header) == 14 && sizeof(struct ether_arp) == 28 && sizeof(struct ether_addr) == 6);
  CHECK(offsetof(struct ip, ip_dst) == 16 && offsetof(struct tcphdr, th_flags) == 13);
  CHECK(offsetof(struct ip6_hdr, ip6_nxt) == 6 && offsetof(struct ether_arp, arp_tpa) == 24);

  // A TCP SYN over IPv4 with the DF flag, from 192.168.0.1:4660 to 192.168.0.199:80. The header checksum is known.
  const unsigned char wire[40] = {0x45, 0, 0, 0x73, 0, 0, 0x40, 0, 0x40, 0x11, 0xb8, 0x61, 192, 168, 0, 1, 192, 168, 0, 199,
      0x12, 0x34, 0, 80, 1, 2, 3, 4, 0, 0, 0, 0, 0x50, 0x02, 0xff, 0xff, 0, 0, 0, 0};
  unsigned char b[40];
  memset(b, 0, sizeof b);
  struct ip ip;
  memset(&ip, 0, sizeof ip);
  ip.ip_v = IPVERSION, ip.ip_hl = 5, ip.ip_len = htons(115), ip.ip_off = htons(IP_DF), ip.ip_ttl = MAXTTL / 4 + 1;
  ip.ip_p = IPPROTO_UDP, ip.ip_src.s_addr = htonl(0xc0a80001), ip.ip_dst.s_addr = htonl(0xc0a800c7);
  ip.ip_sum = checksum(&ip, sizeof ip);
  memcpy(b, &ip, sizeof ip);
  struct tcphdr tcp;
  memset(&tcp, 0, sizeof tcp);
  tcp.th_sport = htons(0x1234), tcp.th_dport = htons(80), tcp.th_seq = htonl(0x01020304), tcp.th_off = 5;
  tcp.th_flags = TH_SYN, tcp.th_win = htons(IP_MAXPACKET);
  memcpy(b + 20, &tcp, sizeof tcp);
  CHECK(!memcmp(b, wire, sizeof b));

  struct icmp echo;
  memset(&echo, 0, sizeof echo);
  echo.icmp_type = ICMP_ECHO, echo.icmp_id = 0x1111, echo.icmp_seq = 0x2222;
  CHECK(((unsigned char*)&echo)[0] == 8 && ((unsigned char*)&echo)[5] == 0x11 && ((unsigned char*)&echo)[7] == 0x22);
  struct icmp6_hdr echo6;
  memset(&echo6, 0, sizeof echo6);
  echo6.icmp6_type = ICMP6_ECHO_REQUEST, echo6.icmp6_seq = 0x3333;
  CHECK(((unsigned char*)&echo6)[0] == 128 && ((unsigned char*)&echo6)[7] == 0x33);
  struct ip6_hdr ip6;
  memset(&ip6, 0, sizeof ip6);
  ip6.ip6_vfc = 6 << 4, ip6.ip6_nxt = IPPROTO_TCP, ip6.ip6_hlim = 64;
  CHECK(((unsigned char*)&ip6)[0] == 0x60 && ((unsigned char*)&ip6)[6] == 6 && ((unsigned char*)&ip6)[7] == 64);
  struct ether_arp arp;
  memset(&arp, 0, sizeof arp);
  arp.arp_hrd = htons(ARPHRD_ETHER), arp.arp_pro = htons(ETHERTYPE_IP), arp.arp_hln = ETHER_ADDR_LEN;
  arp.arp_op = htons(ARPOP_REPLY);
  CHECK(!memcmp(&arp, "\0\1\10\0\6\0\0\2", 8));

#if defined(__linux__)
  // The Linux names of the same fields.
  struct iphdr ih;
  memcpy(&ih, wire, sizeof ih);
  CHECK(ih.version == 4 && ih.ihl == 5 && ih.ttl == 64 && ih.protocol == IPPROTO_UDP && ih.daddr == ip.ip_dst.s_addr);
  memcpy(&tcp, wire + 20, sizeof tcp);
  CHECK(tcp.syn && !tcp.ack && !tcp.fin && tcp.doff == 5 && tcp.dest == htons(80) && tcp.window == 0xffff);
  struct udphdr udp;
  udp.uh_dport = htons(53), udp.uh_ulen = htons(8);
  CHECK(udp.dest == htons(53) && udp.len == htons(8));
  CHECK(sizeof(struct icmphdr) == 8 && offsetof(struct icmphdr, un.echo.sequence) == 6);
  CHECK(sizeof(struct ethhdr) == 14 && ETH_P_IP == 0x800 && ETH_HLEN == 14 && UDP_SEGMENT == 103);
  // The kernel fills struct tcp_info.
  struct tcp_info info;
  socklen_t n = sizeof info;
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  memset(&info, 0xff, sizeof info);
  CHECK(sizeof info == 104 && getsockopt(fd, IPPROTO_TCP, TCP_INFO, &info, &n) == 0 && n == sizeof info);
  CHECK(info.tcpi_state == TCP_CLOSE && info.tcpi_retransmits == 0);
  close(fd);
#endif
  return failed;
}
