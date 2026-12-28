// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Without <netinet/ip.h> no IPTOS_* name is defined, so a program's own
// definitions apply, whatever their values. Exits 0. C and C++.
#include <netinet/in.h>
#include <sys/socket.h>

#ifndef IPTOS_DSCP_EF
#define IPTOS_DSCP_EF 46
#endif
#ifndef IPTOS_ECN_MASK
#define IPTOS_ECN_MASK 3
#define IPTOS_ECN(x) ((x) & 3)
#endif
#if defined(IPTOS_ECN_CE) || defined(IPTOS_LOWDELAY)
#error "IPTOS_* is defined without <netinet/ip.h>"
#endif

int main(void) { return (IPTOS_DSCP_EF << 2) != 0xb8 || IPTOS_ECN(0xbb) != 3; }
