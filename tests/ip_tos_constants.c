// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// The IPTOS_* constants of <netinet/ip.h>. Exits 0 when each has the value of
// the system header: glibc 2.39 on Linux, the macOS SDK on macOS.
#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#ifndef HEADER
#define HEADER <netinet/ip.h>
#endif
#include HEADER
#include <stdio.h>

static int failed;
#define CHECK(name, value) \
  do { \
    if ((name) != (value)) { \
      printf("FAIL: %s is %d, expected %d\n", #name, (int)(name), (int)(value)); \
      failed = 1; \
    } \
  } while (0)

// The low two bits of the traffic class, as a QUIC stack reads them.
static int congestion(int tos) {
  switch (tos & IPTOS_ECN_MASK) {
    case IPTOS_ECN_CE: return 2;
    case IPTOS_ECN_ECT0:
    case IPTOS_ECN_ECT1: return 1;
    default: return 0;
  }
}

int main(void) {
  CHECK(IPTOS_ECN_MASK, 0x03);
  CHECK(IPTOS_ECN_ECT1, 0x01);
  CHECK(IPTOS_ECN_ECT0, 0x02);
  CHECK(IPTOS_ECN_CE, 0x03);
  CHECK(IPTOS_LOWDELAY, 0x10);
  CHECK(IPTOS_THROUGHPUT, 0x08);
  CHECK(IPTOS_RELIABILITY, 0x04);
  CHECK(IPTOS_MINCOST, 0x02);
  CHECK(IPTOS_PREC_ROUTINE, 0x00);
  CHECK(IPTOS_PREC_PRIORITY, 0x20);
  CHECK(IPTOS_PREC_IMMEDIATE, 0x40);
  CHECK(IPTOS_PREC_FLASH, 0x60);
  CHECK(IPTOS_PREC_FLASHOVERRIDE, 0x80);
  CHECK(IPTOS_PREC_CRITIC_ECP, 0xa0);
  CHECK(IPTOS_PREC_INTERNETCONTROL, 0xc0);
  CHECK(IPTOS_PREC_NETCONTROL, 0xe0);
#if defined(__linux__)
  CHECK(IPTOS_ECN_NOT_ECT, 0x00);
  CHECK(IPTOS_LOWCOST, 0x02);
  CHECK(IPTOS_TOS_MASK, 0x1e);
  CHECK(IPTOS_PREC_MASK, 0xe0);
  CHECK(IPTOS_CLASS_MASK, 0xe0);
  CHECK(IPTOS_CLASS_DEFAULT, 0x00);
  CHECK(IPTOS_CLASS_CS0, 0x00);
  CHECK(IPTOS_CLASS_CS1, 0x20);
  CHECK(IPTOS_CLASS_CS2, 0x40);
  CHECK(IPTOS_CLASS_CS3, 0x60);
  CHECK(IPTOS_CLASS_CS4, 0x80);
  CHECK(IPTOS_CLASS_CS5, 0xa0);
  CHECK(IPTOS_CLASS_CS6, 0xc0);
  CHECK(IPTOS_CLASS_CS7, 0xe0);
  CHECK(IPTOS_DSCP_MASK, 0xfc);
  CHECK(IPTOS_DSCP_AF11, 0x28);
  CHECK(IPTOS_DSCP_AF12, 0x30);
  CHECK(IPTOS_DSCP_AF13, 0x38);
  CHECK(IPTOS_DSCP_AF21, 0x48);
  CHECK(IPTOS_DSCP_AF22, 0x50);
  CHECK(IPTOS_DSCP_AF23, 0x58);
  CHECK(IPTOS_DSCP_AF31, 0x68);
  CHECK(IPTOS_DSCP_AF32, 0x70);
  CHECK(IPTOS_DSCP_AF33, 0x78);
  CHECK(IPTOS_DSCP_AF41, 0x88);
  CHECK(IPTOS_DSCP_AF42, 0x90);
  CHECK(IPTOS_DSCP_AF43, 0x98);
  CHECK(IPTOS_DSCP_EF, 0xb8);
  CHECK(IPTOS_DSCP_VA, 0xb0);
  CHECK(IPTOS_DSCP_LE, 0x04);
  CHECK(IPTOS_ECN(0xbb), 0x03);
  CHECK(IPTOS_DSCP(0xbb), 0xb8);
  CHECK(IPTOS_CLASS(0xbb), 0xa0);
  CHECK(IPTOS_PREC(0xbb), 0xa0);
  CHECK(IPTOS_TOS(0xbb), 0x1a);
#elif defined(__APPLE__)
  CHECK(IPTOS_ECN_NOTECT, 0x00);
  CHECK(IPTOS_CE, 0x01);
  CHECK(IPTOS_ECT, 0x02);
  CHECK(IPTOS_DSCP_SHIFT, 2);
#endif
#ifndef IPTOS_ECN_CE
  printf("FAIL: #ifndef does not see IPTOS_ECN_CE\n");
  failed = 1;
#endif
  if (congestion(0xbb) != 2 || congestion(0xba) != 1 || congestion(0xb9) != 1 || congestion(0xb8) != 0) {
    printf("FAIL: congestion bits\n");
    failed = 1;
  }
  return failed;
}
