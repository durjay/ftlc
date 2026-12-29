// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// The names of the packet headers are free for a program that does not include them, that includes them in a branch that
// is not taken, or before it includes them. C and C++. Exits 0.
#include <netinet/in.h>
#include <sys/socket.h>
#ifdef USE_RAW_SOCKETS
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <netinet/tcp.h>
#endif
#if 0
#include <netinet/ip6.h>
#include <netinet/icmp6.h>
#include <net/ethernet.h>
#endif

struct holder { struct tcphdr* later; };
typedef struct udphdr_like { struct ip { unsigned char v; unsigned src, dst; } ip; } nested;
struct iphdr { char mine; };
struct tcphdr { char mine[3]; };
struct ether_header { long mine; };
#ifndef TH_SYN
#define TH_SYN 77
#endif
#ifndef ETHERTYPE_IP
#define ETHERTYPE_IP 78
#endif
enum { TCP_CLOSE = 5, ICMP_ECHO = 6, IPOPT_NOP = 7 };

struct ping { int icmp_id, icmp_seq; unsigned icmp6_id; };
struct options { int TCP_MSS, MAXTTL; };
static int early(void) {
  struct ping p = {1, 2, 3};
  struct options o = {4, 5};
  return p.icmp_id + p.icmp_seq + (int)p.icmp6_id + o.TCP_MSS + o.MAXTTL;
}
#include <netinet/udp.h>
#include <netinet/ip6.h>
static int later(void) {
  struct ip6_hdr h;
  h.ip6_nxt = 6;
  return h.ip6_ctlun.ip6_un1.ip6_un1_nxt + (int)sizeof(struct udphdr);
}

// The usual fallback for a missing header, and a copy of the BSD structure.
#ifdef HAVE_NETINET_IP_ICMP_H
#include <netinet/ip_icmp.h>
#else
struct icmp {
  unsigned char icmp_type, icmp_code;
  union { unsigned char ih_pptr; struct ih_idseq { unsigned short icd_id, icd_seq; } ih_idseq; } icmp_hun;
};
#endif

int main(void) {
  struct tcphdr t = {{1, 2, 3}};
  struct holder o = {&t};
  nested n = {{4, 1, 2}};
  if (sizeof *o.later != 3 || o.later->mine[2] != 3 || sizeof(struct icmp) != 6) return 4;
  if (n.ip.v != 4 || n.ip.src != 1 || n.ip.dst != 2) return 5;
  if (early() != 15 || later() != 14) return 3;
  int icmp_id = 1, icmp_seq = 2, icmp6_id = 3, arp_op = 4;
  if (icmp_id + icmp_seq + icmp6_id + arp_op != 10) return 1;
  if (sizeof(struct iphdr) != 1 || sizeof(struct tcphdr) != 3 || sizeof(struct ether_header) != sizeof(long)) return 2;
  return TH_SYN != 77 || ETHERTYPE_IP != 78 || TCP_CLOSE != 5 || ICMP_ECHO != 6 || IPOPT_NOP != 7;
}
