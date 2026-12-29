// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Without a socket header, a program's own #ifndef definitions apply, whatever their values. Exits 0. C and C++.
#include <stdio.h>

#ifndef MSG_FIN
#define MSG_FIN 7
#endif
#ifndef SOCK_RDM
#define SOCK_RDM 9
#define own_socket_type(x) ((x) == SOCK_RDM)
#endif
#if defined(AF_XDP) || defined(SO_TIMESTAMPING) || defined(SIOCGSTAMPNS_OLD)
#error "a socket constant is defined without <sys/socket.h>"
#endif

int main(void) { return MSG_FIN != 7 || !own_socket_type(9); }
