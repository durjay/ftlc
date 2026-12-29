// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once
#include "front/lexer.h"

namespace Ftl {

// The structures, constants and field names of the packet headers. The lexer inserts them where a program includes the
// header, so they are unknown to a program that does not. A header with a '*' has them only by default, not in strict
// mode. Only the first of the entries in one group is used.
struct PacketLines { StringView headers, lines, group = {}; };
inline constexpr u8 SufPacket = 0x80;  // on the '#' of an inserted macro
#if defined(FTL_OS_LINUX)
inline constexpr StringView packet_default_source =
    "if defined(__cplusplus) || defined(_DEFAULT_SOURCE) || defined(_GNU_SOURCE) || defined(_BSD_SOURCE) || "
    "defined(_SVID_SOURCE) || !(defined(__STRICT_ANSI__) || defined(_POSIX_SOURCE) || defined(_POSIX_C_SOURCE) || "
    "defined(_XOPEN_SOURCE) || defined(_ISOC99_SOURCE) || defined(_ISOC11_SOURCE) || defined(_ISOC2X_SOURCE))";
#else
inline constexpr StringView packet_default_source =
    "if defined(_DARWIN_C_SOURCE) || !(defined(_POSIX_C_SOURCE) || defined(_POSIX_SOURCE) || defined(_XOPEN_SOURCE))";
#endif
inline constexpr PacketLines packet_types[] = {
#if defined(FTL_OS_LINUX)
    {"netinet/ip.h* netinet/ip_icmp.h*",
     "struct ip { unsigned int ip_hl : 4, ip_v : 4; unsigned char ip_tos; unsigned short ip_len, ip_id, ip_off; "
     "unsigned char ip_ttl, ip_p; unsigned short ip_sum; struct in_addr ip_src, ip_dst; }; struct ip_timestamp { "
     "unsigned char ipt_code, ipt_len, ipt_ptr; unsigned int ipt_flg : 4, ipt_oflw : 4; unsigned int data[9]; };"},
    {"netinet/ip.h netinet/ip_icmp.h* linux/ip.h",
     "struct iphdr { unsigned int ihl : 4, version : 4; unsigned char tos; unsigned short tot_len, id, frag_off; "
     "unsigned char ttl, protocol; unsigned short check; unsigned int saddr, daddr; };"},
    {"netinet/ip6.h",
     "struct ip6_hdr { union { struct ip6_hdrctl { unsigned int ip6_un1_flow; unsigned short ip6_un1_plen; "
     "unsigned char ip6_un1_nxt, ip6_un1_hlim; } ip6_un1; unsigned char ip6_un2_vfc; } ip6_ctlun; struct in6_addr "
     "ip6_src, ip6_dst; }; struct ip6_ext { unsigned char ip6e_nxt, ip6e_len; }; struct ip6_hbh { unsigned char "
     "ip6h_nxt, ip6h_len; }; struct ip6_dest { unsigned char ip6d_nxt, ip6d_len; }; struct ip6_rthdr { unsigned "
     "char ip6r_nxt, ip6r_len, ip6r_type, ip6r_segleft; }; struct ip6_frag { unsigned char ip6f_nxt, "
     "ip6f_reserved; unsigned short ip6f_offlg; unsigned int ip6f_ident; };"},
    {"netinet/icmp6.h",
     "struct icmp6_filter { unsigned int icmp6_filt[8]; }; struct icmp6_hdr { unsigned char icmp6_type, icmp6_code; unsigned short icmp6_cksum; union { unsigned int "
     "icmp6_un_data32[1]; unsigned short icmp6_un_data16[2]; unsigned char icmp6_un_data8[4]; } icmp6_dataun; };"},
    {"netinet/ip_icmp.h*",
     "struct icmp_ra_addr { unsigned int ira_addr, ira_preference; }; struct icmp { unsigned char icmp_type, "
     "icmp_code; unsigned short icmp_cksum; union { unsigned char ih_pptr; struct in_addr ih_gwaddr; struct "
     "ih_idseq { unsigned short icd_id, icd_seq; } ih_idseq; unsigned int ih_void; struct ih_pmtu { unsigned short "
     "ipm_void, ipm_nextmtu; } ih_pmtu; struct ih_rtradv { unsigned char irt_num_addrs, irt_wpa; unsigned short "
     "irt_lifetime; } ih_rtradv; } icmp_hun; union { struct { unsigned int its_otime, its_rtime, its_ttime; } "
     "id_ts; struct { struct ip idi_ip; } id_ip; struct icmp_ra_addr id_radv; unsigned int id_mask; unsigned char "
     "id_data[1]; } icmp_dun; };"},
    {"netinet/ip_icmp.h",
     "struct icmphdr { unsigned char type, code; unsigned short checksum; union { struct { unsigned short id, "
     "sequence; } echo; unsigned int gateway; struct { unsigned short __glibc_reserved, mtu; } frag; } un; };", "icmphdr"},
    {"linux/icmp.h",
     "struct icmphdr { unsigned char type, code; unsigned short checksum; union { struct { unsigned short id, "
     "sequence; } echo; unsigned int gateway; struct { unsigned short __unused, mtu; } frag; unsigned char "
     "reserved[4]; } un; };", "icmphdr"},
    {"linux/icmp.h", "struct icmp_filter { unsigned int data; };"},
    {"net/ethernet.h netinet/if_ether.h* netinet/ether.h*",
     "struct ether_addr { unsigned char ether_addr_octet[6]; } __attribute__((packed)); struct ether_header { "
     "unsigned char ether_dhost[6], ether_shost[6]; unsigned short ether_type; } __attribute__((packed));"},
    {"net/ethernet.h netinet/if_ether.h netinet/ether.h linux/if_ether.h",
     "struct ethhdr { unsigned char h_dest[6], h_source[6]; unsigned short h_proto; } __attribute__((packed));"},
    {"net/if_arp.h netinet/if_ether.h* netinet/ether.h*",
     "struct arphdr { unsigned short ar_hrd, ar_pro; unsigned char ar_hln, ar_pln; unsigned short ar_op; }; "
     "struct arpreq { struct sockaddr arp_pa, arp_ha; int arp_flags; struct sockaddr arp_netmask; char arp_dev[16]; "
     "}; struct arpreq_old { struct sockaddr arp_pa, arp_ha; int arp_flags; struct sockaddr arp_netmask; }; struct "
     "arpd_request { unsigned short req; unsigned int ip; unsigned long dev, stamp, updated; unsigned char ha[7]; "
     "};"},
    {"netinet/if_ether.h* netinet/ether.h*",
     "struct ether_arp { struct arphdr ea_hdr; unsigned char arp_sha[6], arp_spa[4], arp_tha[6], arp_tpa[4]; };"},
    {"netinet/udp.h linux/udp.h",
     "struct udphdr { __extension__ union { struct { unsigned short uh_sport, uh_dport, uh_ulen, uh_sum; }; struct "
     "{ unsigned short source, dest, len, check; }; }; };"},
    {"netinet/tcp.h*",
     "struct tcphdr { __extension__ union { struct { unsigned short th_sport, th_dport; unsigned int th_seq, "
     "th_ack; unsigned char th_x2 : 4, th_off : 4, th_flags; unsigned short th_win, th_sum, th_urp; }; struct { "
     "unsigned short source, dest; unsigned int seq, ack_seq; unsigned short res1 : 4, doff : 4, fin : 1, syn : 1, "
     "rst : 1, psh : 1, ack : 1, urg : 1, res2 : 2, window, check, urg_ptr; }; }; }; enum tcp_ca_state { "
     "TCP_CA_Open, TCP_CA_Disorder, TCP_CA_CWR, TCP_CA_Recovery, TCP_CA_Loss }; enum { TCP_NO_QUEUE, "
     "TCP_RECV_QUEUE, TCP_SEND_QUEUE, TCP_QUEUES_NR };", "tcphdr"},
    {"netinet/tcp.h*",
     "typedef unsigned int tcp_seq; enum { TCP_ESTABLISHED = 1, TCP_SYN_SENT, TCP_SYN_RECV, TCP_FIN_WAIT1, "
     "TCP_FIN_WAIT2, TCP_TIME_WAIT, TCP_CLOSE, TCP_CLOSE_WAIT, TCP_LAST_ACK, TCP_LISTEN, TCP_CLOSING }; struct "
     "tcp_info { unsigned char tcpi_state, tcpi_ca_state, tcpi_retransmits, tcpi_probes, tcpi_backoff, "
     "tcpi_options, tcpi_snd_wscale : 4, tcpi_rcv_wscale : 4; unsigned int tcpi_rto, tcpi_ato, tcpi_snd_mss, "
     "tcpi_rcv_mss, tcpi_unacked, tcpi_sacked, tcpi_lost, tcpi_retrans, tcpi_fackets, tcpi_last_data_sent, "
     "tcpi_last_ack_sent, tcpi_last_data_recv, tcpi_last_ack_recv, tcpi_pmtu, tcpi_rcv_ssthresh, tcpi_rtt, "
     "tcpi_rttvar, tcpi_snd_ssthresh, tcpi_snd_cwnd, tcpi_advmss, tcpi_reordering, tcpi_rcv_rtt, tcpi_rcv_space, "
     "tcpi_total_retrans; }; struct tcp_cookie_transactions { unsigned short tcpct_flags; unsigned char __tcpct_pad1, "
     "tcpct_cookie_desired; unsigned short tcpct_s_data_desired, tcpct_used; unsigned char tcpct_value[536]; }; "
     "struct tcp_zerocopy_receive { unsigned long address; unsigned int length, recv_skip_hint; "
     "}; struct tcp_md5sig { "
     "struct sockaddr_storage tcpm_addr; unsigned char tcpm_flags, tcpm_prefixlen; unsigned short tcpm_keylen; int "
     "tcpm_ifindex; unsigned char tcpm_key[80]; }; struct tcp_repair_opt { unsigned int opt_code, opt_val; }; struct "
     "tcp_repair_window { unsigned int snd_wl1, snd_wnd, max_window, rcv_wnd, rcv_wup; };", "tcp_info"},
    {"linux/tcp.h",
     "struct tcphdr { unsigned short source, dest; unsigned int seq, ack_seq; unsigned short res1 : 4, doff : 4, fin "
     ": 1, syn : 1, rst : 1, psh : 1, ack : 1, urg : 1, ece : 1, cwr : 1, window, check, urg_ptr; }; enum "
     "tcp_ca_state { TCP_CA_Open, TCP_CA_Disorder, TCP_CA_CWR, TCP_CA_Recovery, TCP_CA_Loss }; enum { TCP_NO_QUEUE, "
     "TCP_RECV_QUEUE, TCP_SEND_QUEUE, TCP_QUEUES_NR };", "tcphdr"},
    {"linux/tcp.h",
     "struct tcp_info { unsigned char tcpi_state, tcpi_ca_state, tcpi_retransmits, tcpi_probes, tcpi_backoff, "
     "tcpi_options, tcpi_snd_wscale : 4, tcpi_rcv_wscale : 4, tcpi_delivery_rate_app_limited : 1, "
     "tcpi_fastopen_client_fail : 2; unsigned int tcpi_rto, tcpi_ato, tcpi_snd_mss, tcpi_rcv_mss, tcpi_unacked, "
     "tcpi_sacked, tcpi_lost, tcpi_retrans, tcpi_fackets, tcpi_last_data_sent, tcpi_last_ack_sent, "
     "tcpi_last_data_recv, tcpi_last_ack_recv, tcpi_pmtu, tcpi_rcv_ssthresh, tcpi_rtt, tcpi_rttvar, "
     "tcpi_snd_ssthresh, tcpi_snd_cwnd, tcpi_advmss, tcpi_reordering, tcpi_rcv_rtt, tcpi_rcv_space, "
     "tcpi_total_retrans; __extension__ unsigned long long tcpi_pacing_rate, tcpi_max_pacing_rate, "
     "tcpi_bytes_acked, tcpi_bytes_received; unsigned int tcpi_segs_out, tcpi_segs_in, tcpi_notsent_bytes, "
     "tcpi_min_rtt, tcpi_data_segs_in, tcpi_data_segs_out; __extension__ unsigned long long tcpi_delivery_rate, "
     "tcpi_busy_time, tcpi_rwnd_limited, tcpi_sndbuf_limited; unsigned int tcpi_delivered, tcpi_delivered_ce; "
     "__extension__ unsigned long long tcpi_bytes_sent, tcpi_bytes_retrans; unsigned int tcpi_dsack_dups, "
     "tcpi_reord_seen, tcpi_rcv_ooopack, tcpi_snd_wnd, tcpi_rcv_wnd, tcpi_rehash; unsigned short tcpi_total_rto, "
     "tcpi_total_rto_recoveries; unsigned int tcpi_total_rto_time; }; struct tcp_zerocopy_receive { __extension__ "
     "unsigned long long address; unsigned int length, recv_skip_hint, inq; int err; __extension__ unsigned long "
     "long copybuf_address; int copybuf_len; unsigned int flags; __extension__ unsigned long long msg_control, "
     "msg_controllen; unsigned int msg_flags, reserved; }; struct tcp_md5sig { "
     "struct sockaddr_storage tcpm_addr; unsigned char tcpm_flags, tcpm_prefixlen; unsigned short tcpm_keylen; int "
     "tcpm_ifindex; unsigned char tcpm_key[80]; }; struct tcp_repair_opt { unsigned int opt_code, opt_val; }; struct "
     "tcp_repair_window { unsigned int snd_wl1, snd_wnd, max_window, rcv_wnd, rcv_wup; };", "tcp_info"},
#elif defined(FTL_OS_MACOS)
    {"netinet/ip.h netinet/ip_icmp.h",
     "struct ip { unsigned int ip_hl : 4, ip_v : 4; unsigned char ip_tos; unsigned short ip_len, ip_id, ip_off; "
     "unsigned char ip_ttl, ip_p; unsigned short ip_sum; struct in_addr ip_src, ip_dst; };"},
    {"netinet/ip6.h",
     "struct ip6_hdr { union { struct ip6_hdrctl { unsigned int ip6_un1_flow; unsigned short ip6_un1_plen; "
     "unsigned char ip6_un1_nxt, ip6_un1_hlim; } ip6_un1; unsigned char ip6_un2_vfc; } ip6_ctlun; struct in6_addr "
     "ip6_src, ip6_dst; } __attribute__((packed)); struct ip6_ext { unsigned char ip6e_nxt, ip6e_len; }; struct "
     "ip6_hbh { unsigned char ip6h_nxt, ip6h_len; }; struct ip6_dest { unsigned char ip6d_nxt, ip6d_len; }; struct "
     "ip6_rthdr { unsigned char ip6r_nxt, ip6r_len, ip6r_type, ip6r_segleft; }; struct ip6_frag { unsigned char "
     "ip6f_nxt, ip6f_reserved; unsigned short ip6f_offlg; unsigned int ip6f_ident; } __attribute__((packed));"},
    {"netinet/icmp6.h",
     "struct icmp6_filter { unsigned int icmp6_filt[8]; }; struct icmp6_hdr { unsigned char icmp6_type, icmp6_code; unsigned short icmp6_cksum; union { unsigned int "
     "icmp6_un_data32[1]; unsigned short icmp6_un_data16[2]; unsigned char icmp6_un_data8[4]; } icmp6_dataun; } "
     "__attribute__((packed));"},
    {"netinet/ip_icmp.h",
     "struct icmp_ra_addr { unsigned int ira_addr, ira_preference; }; struct icmp { unsigned char icmp_type, "
     "icmp_code; unsigned short icmp_cksum; union { unsigned char ih_pptr; struct in_addr ih_gwaddr; struct "
     "ih_idseq { unsigned short icd_id, icd_seq; } ih_idseq; int ih_void; struct ih_pmtu { unsigned short "
     "ipm_void, ipm_nextmtu; } ih_pmtu; struct ih_rtradv { unsigned char irt_num_addrs, irt_wpa; unsigned short "
     "irt_lifetime; } ih_rtradv; } icmp_hun; union { struct { unsigned int its_otime, its_rtime, its_ttime; } "
     "id_ts; struct { struct ip idi_ip; } id_ip; struct icmp_ra_addr id_radv; unsigned int id_mask; char "
     "id_data[1]; } icmp_dun; };"},
    {"net/ethernet.h netinet/if_ether.h",
     "struct ether_addr { unsigned char octet[6]; } __attribute__((packed)); struct ether_header { unsigned char "
     "ether_dhost[6], ether_shost[6]; unsigned short ether_type; }; typedef struct ether_header ether_header_t; "
     "typedef struct ether_addr ether_addr_t;"},
    {"net/if_arp.h netinet/if_ether.h",
     "struct arphdr { unsigned short ar_hrd, ar_pro; unsigned char ar_hln, ar_pln; unsigned short ar_op; }; "
     "struct arpreq { struct sockaddr arp_pa, arp_ha; int arp_flags; };"},
    {"netinet/if_ether.h",
     "struct ether_arp { struct arphdr ea_hdr; unsigned char arp_sha[6], arp_spa[4], arp_tha[6], arp_tpa[4]; };"},
    {"netinet/udp.h",
     "struct udphdr { unsigned short uh_sport, uh_dport, uh_ulen, uh_sum; };"},
    {"netinet/tcp.h*",
     "typedef unsigned int tcp_seq; struct tcphdr { unsigned short th_sport, th_dport; tcp_seq th_seq, th_ack; "
     "unsigned int th_x2 : 4, th_off : 4; unsigned char th_flags; unsigned short th_win, th_sum, th_urp; };"},
#endif
    {},
};
inline constexpr PacketLines packet_macros[] = {
#if defined(FTL_OS_LINUX)
    {"netinet/ip.h netinet/ip_icmp.h*",
     "IPFRAGTTL 60\nIPOPT_DEBMEAS 64\nIPOPT_SATID 136\nIPOPT_SECURITY 130\nIPOPT_SECUR_CONFID 61749\n"
     "IPOPT_SECUR_EFTO 30874\nIPOPT_SECUR_MMMM 48205\nIPOPT_SECUR_RESTR 44819\nIPOPT_SECUR_SECRET 55176\n"
     "IPOPT_SECUR_TOPSECRET 27589\nIPOPT_SECUR_UNCLASS 0\nIPTTLDEC 1\nIP_MAXPACKET 65535\n"
     "IP_MSS 576\n"},
    {"netinet/ip.h* netinet/ip_icmp.h*", "IP_DF 16384\nIP_MF 8192\nIP_OFFMASK 8191\nIP_RF 32768\n"},
    {"netinet/ip.h netinet/ip_icmp.h* linux/ip.h",
     "IPDEFTTL 64\nIPOPT_CLASS_MASK 96\nIPOPT_CONTROL 0\nIPOPT_COPY 128\nIPOPT_END 0\nIPOPT_EOL 0\n"
     "IPOPT_LSRR 131\nIPOPT_MEASUREMENT 64\nIPOPT_MINOFF 4\nIPOPT_NOOP 1\nIPOPT_NOP 1\nIPOPT_NUMBER_MASK 31\n"
     "IPOPT_OFFSET 2\nIPOPT_OLEN 1\nIPOPT_OPTVAL 0\nIPOPT_RA 148\nIPOPT_RESERVED1 32\nIPOPT_RESERVED2 96\n"
     "IPOPT_RR 7\nIPOPT_SEC 130\nIPOPT_SID 136\nIPOPT_SSRR 137\nIPOPT_TIMESTAMP 68\nIPOPT_TS 68\n"
     "IPOPT_TS_PRESPEC 3\nIPOPT_TS_TSANDADDR 1\nIPOPT_TS_TSONLY 0\nIPVERSION 4\nMAXTTL 255\nMAX_IPOPTLEN 40\n"},
    {"netinet/udp.h linux/udp.h",
     "UDP_CORK 1\nUDP_ENCAP 100\nUDP_ENCAP_ESPINUDP 2\nUDP_ENCAP_ESPINUDP_NON_IKE 1\nUDP_ENCAP_GTP0 4\n"
     "UDP_ENCAP_GTP1U 5\nUDP_ENCAP_L2TPINUDP 3\nUDP_GRO 104\nUDP_NO_CHECK6_RX 102\nUDP_NO_CHECK6_TX 101\n"
     "UDP_SEGMENT 103\n"},
    {"netinet/tcp.h*",
     "TCPOLEN_MAXSEG 4\nTCPOLEN_SACK_PERMITTED 2\nTCPOLEN_TIMESTAMP 10\nTCPOLEN_TSTAMP_APPA 12\n"
     "TCPOLEN_WINDOW 3\nTCPOPT_EOL 0\nTCPOPT_MAXSEG 2\nTCPOPT_NOP 1\nTCPOPT_SACK 5\nTCPOPT_SACK_PERMITTED 4\n"
     "TCPOPT_TIMESTAMP 8\nTCPOPT_TSTAMP_HDR 16844810\nTCPOPT_WINDOW 3\nTCP_COOKIE_IN_ALWAYS 1\n"
     "TCP_COOKIE_MAX 16\nTCP_COOKIE_MIN 8\nTCP_COOKIE_OUT_NEVER 2\nTCP_COOKIE_PAIR_SIZE 32\n"
     "TCP_MAXWIN 65535\nTCP_MAX_WINSHIFT 14\nTCP_MSS 512\nTCP_S_DATA_IN 4\n"
     "TCP_S_DATA_OUT 8\nTH_ACK 16\nTH_FIN 1\nTH_PUSH 8\nTH_RST 4\nTH_SYN 2\nTH_URG 32\n"},
    {"netinet/tcp.h linux/tcp.h",
     "TCP_CC_INFO 26\nTCP_CM_INQ 36\nTCP_CONGESTION 13\nTCP_FASTOPEN_CONNECT 30\nTCP_FASTOPEN_KEY 33\n"
     "TCP_FASTOPEN_NO_COOKIE 34\nTCP_INFO 11\nTCP_INQ 36\nTCP_LINGER2 8\nTCP_MD5SIG 14\nTCP_MD5SIG_EXT 32\n"
     "TCP_QUEUE_SEQ 21\nTCP_REPAIR 19\nTCP_REPAIR_OFF 0\nTCP_REPAIR_OFF_NO_WP -1\nTCP_REPAIR_ON 1\n"
     "TCP_REPAIR_OPTIONS 22\nTCP_REPAIR_QUEUE 20\nTCP_REPAIR_WINDOW 29\nTCP_SAVED_SYN 28\nTCP_SAVE_SYN 27\n"
     "TCP_SYNCNT 7\nTCP_THIN_DUPACK 17\nTCP_THIN_LINEAR_TIMEOUTS 16\nTCP_TIMESTAMP 24\nTCP_TX_DELAY 37\n"
     "TCP_ULP 31\nTCP_WINDOW_CLAMP 10\nTCP_ZEROCOPY_RECEIVE 35\n"},
    {"netinet/tcp.h* linux/tcp.h",
     "TCPI_OPT_ECN 8\nTCPI_OPT_ECN_SEEN 16\nTCPI_OPT_SACK 2\nTCPI_OPT_SYN_DATA 32\nTCPI_OPT_TIMESTAMPS 1\n"
     "TCPI_OPT_WSCALE 4\nTCP_MD5SIG_FLAG_IFINDEX 2\nTCP_MD5SIG_FLAG_PREFIX 1\nTCP_MD5SIG_MAXKEYLEN 80\n"
     "TCP_MSS_DEFAULT 536U\nTCP_MSS_DESIRED 1220U\n"},
    {"netinet/tcp.h", "TCP_COOKIE_TRANSACTIONS 15\n"},
    {"netinet/ip_icmp.h*",
     "ICMP_ADVLENMIN 36UL\nICMP_IREQ 15\nICMP_IREQREPLY 16\nICMP_MASKLEN 12\nICMP_MASKREPLY 18\n"
     "ICMP_MASKREQ 17\nICMP_MAXTYPE 18\nICMP_MINLEN 8\nICMP_PARAMPROB 12\nICMP_PARAMPROB_OPTABSENT 1\n"
     "ICMP_REDIRECT_HOST 1\nICMP_REDIRECT_NET 0\nICMP_REDIRECT_TOSHOST 3\nICMP_REDIRECT_TOSNET 2\n"
     "ICMP_ROUTERADVERT 9\nICMP_ROUTERSOLICIT 10\nICMP_SOURCEQUENCH 4\nICMP_TIMXCEED 11\n"
     "ICMP_TIMXCEED_INTRANS 0\nICMP_TIMXCEED_REASS 1\nICMP_TSLEN 20UL\nICMP_TSTAMP 13\nICMP_TSTAMPREPLY 14\n"
     "ICMP_UNREACH 3\nICMP_UNREACH_FILTER_PROHIB 13\nICMP_UNREACH_HOST 1\nICMP_UNREACH_HOST_PRECEDENCE 14\n"
     "ICMP_UNREACH_HOST_PROHIB 10\nICMP_UNREACH_HOST_UNKNOWN 7\nICMP_UNREACH_ISOLATED 8\n"
     "ICMP_UNREACH_NEEDFRAG 4\nICMP_UNREACH_NET 0\nICMP_UNREACH_NET_PROHIB 9\nICMP_UNREACH_NET_UNKNOWN 6\n"
     "ICMP_UNREACH_PORT 3\nICMP_UNREACH_PRECEDENCE_CUTOFF 15\nICMP_UNREACH_PROTOCOL 2\nICMP_UNREACH_SRCFAIL 5\n"
     "ICMP_UNREACH_TOSHOST 12\nICMP_UNREACH_TOSNET 11\nicmp_data icmp_dun.id_data\n"
     "icmp_gwaddr icmp_hun.ih_gwaddr\nicmp_id icmp_hun.ih_idseq.icd_id\nicmp_ip icmp_dun.id_ip.idi_ip\n"
     "icmp_lifetime icmp_hun.ih_rtradv.irt_lifetime\nicmp_mask icmp_dun.id_mask\n"
     "icmp_nextmtu icmp_hun.ih_pmtu.ipm_nextmtu\nicmp_num_addrs icmp_hun.ih_rtradv.irt_num_addrs\n"
     "icmp_otime icmp_dun.id_ts.its_otime\nicmp_pmvoid icmp_hun.ih_pmtu.ipm_void\nicmp_pptr icmp_hun.ih_pptr\n"
     "icmp_radv icmp_dun.id_radv\nicmp_rtime icmp_dun.id_ts.its_rtime\nicmp_seq icmp_hun.ih_idseq.icd_seq\n"
     "icmp_ttime icmp_dun.id_ts.its_ttime\nicmp_void icmp_hun.ih_void\nicmp_wpa icmp_hun.ih_rtradv.irt_wpa\n"},
    {"netinet/ip_icmp.h linux/icmp.h",
     "ICMP_ADDRESS 17\nICMP_ADDRESSREPLY 18\nICMP_AFI_IP 1\nICMP_AFI_IP6 2\nICMP_DEST_UNREACH 3\nICMP_ECHO 8\n"
     "ICMP_ECHOREPLY 0\nICMP_EXC_FRAGTIME 1\nICMP_EXC_TTL 0\nICMP_EXT_CODE_MAL_QUERY 1\n"
     "ICMP_EXT_CODE_MULT_IFS 4\nICMP_EXT_CODE_NO_IF 2\nICMP_EXT_CODE_NO_TABLE_ENT 3\nICMP_EXT_ECHO 42\n"
     "ICMP_EXT_ECHOREPLY 43\nICMP_EXT_ECHOREPLY_ACTIVE 4\nICMP_EXT_ECHOREPLY_IPV4 2\nICMP_EXT_ECHOREPLY_IPV6 1\n"
     "ICMP_EXT_ECHO_CTYPE_ADDR 3\nICMP_EXT_ECHO_CTYPE_INDEX 2\nICMP_EXT_ECHO_CTYPE_NAME 1\nICMP_FRAG_NEEDED 4\n"
     "ICMP_HOST_ANO 10\nICMP_HOST_ISOLATED 8\nICMP_HOST_UNKNOWN 7\nICMP_HOST_UNREACH 1\nICMP_HOST_UNR_TOS 12\n"
     "ICMP_INFO_REPLY 16\nICMP_INFO_REQUEST 15\nICMP_NET_ANO 9\nICMP_NET_UNKNOWN 6\nICMP_NET_UNREACH 0\n"
     "ICMP_NET_UNR_TOS 11\nICMP_PARAMETERPROB 12\nICMP_PKT_FILTERED 13\nICMP_PORT_UNREACH 3\n"
     "ICMP_PREC_CUTOFF 15\nICMP_PREC_VIOLATION 14\nICMP_PROT_UNREACH 2\nICMP_REDIRECT 5\nICMP_REDIR_HOST 1\n"
     "ICMP_REDIR_HOSTTOS 3\nICMP_REDIR_NET 0\nICMP_REDIR_NETTOS 2\nICMP_SOURCE_QUENCH 4\nICMP_SR_FAILED 5\n"
     "ICMP_TIMESTAMP 13\nICMP_TIMESTAMPREPLY 14\nICMP_TIME_EXCEEDED 11\nNR_ICMP_TYPES 18\nNR_ICMP_UNREACH 15\n"},
    {"net/ethernet.h netinet/if_ether.h linux/if_ether.h netinet/ether.h",
     "ETH_ALEN 6\nETH_DATA_LEN 1500\nETH_FCS_LEN 4\nETH_FRAME_LEN 1514\nETH_HLEN 14\nETH_MAX_MTU 65535U\n"
     "ETH_MIN_MTU 68\nETH_P_1588 35063\nETH_P_8021AD 34984\nETH_P_8021AH 35047\nETH_P_8021Q 33024\n"
     "ETH_P_80221 35095\nETH_P_802_2 4\nETH_P_802_3 1\nETH_P_802_3_MIN 1536\nETH_P_802_EX1 34997\n"
     "ETH_P_AARP 33011\nETH_P_AF_IUCV 64507\nETH_P_ALL 3\nETH_P_AOE 34978\nETH_P_ARCNET 26\nETH_P_ARP 2054\n"
     "ETH_P_ATALK 32923\nETH_P_ATMFATE 34948\nETH_P_ATMMPOA 34892\nETH_P_AX25 2\nETH_P_BATMAN 17157\n"
     "ETH_P_BPQ 2303\nETH_P_CAIF 247\nETH_P_CAN 12\nETH_P_CANFD 13\nETH_P_CANXL 14\nETH_P_CFM 35074\n"
     "ETH_P_CONTROL 22\nETH_P_CUST 24582\nETH_P_DDCMP 6\nETH_P_DEC 24576\nETH_P_DIAG 24581\nETH_P_DNA_DL 24577\n"
     "ETH_P_DNA_RC 24578\nETH_P_DNA_RT 24579\nETH_P_DSA 27\nETH_P_DSA_8021Q 56027\nETH_P_DSA_A5PSW 57345\n"
     "ETH_P_ECONET 24\nETH_P_EDSA 56026\nETH_P_ERSPAN 35006\nETH_P_ERSPAN2 8939\nETH_P_ETHERCAT 34980\n"
     "ETH_P_FCOE 35078\nETH_P_FIP 35092\nETH_P_HDLC 25\nETH_P_HSR 35119\nETH_P_IBOE 35093\n"
     "ETH_P_IEEE802154 246\nETH_P_IEEEPUP 2560\nETH_P_IEEEPUPAT 2561\nETH_P_IFE 60734\nETH_P_IP 2048\n"
     "ETH_P_IPV6 34525\nETH_P_IPX 33079\nETH_P_IRDA 23\nETH_P_LAT 24580\nETH_P_LINK_CTL 34924\n"
     "ETH_P_LLDP 35020\nETH_P_LOCALTALK 9\nETH_P_LOOP 96\nETH_P_LOOPBACK 36864\nETH_P_MACSEC 35045\n"
     "ETH_P_MAP 249\nETH_P_MCTP 250\nETH_P_MOBITEX 21\nETH_P_MPLS_MC 34888\nETH_P_MPLS_UC 34887\n"
     "ETH_P_MRP 35043\nETH_P_MVRP 35061\nETH_P_NCSI 35064\nETH_P_NSH 35151\nETH_P_PAE 34958\nETH_P_PAUSE 34824\n"
     "ETH_P_PHONET 245\nETH_P_PPPTALK 16\nETH_P_PPP_DISC 34915\nETH_P_PPP_MP 8\nETH_P_PPP_SES 34916\n"
     "ETH_P_PREAUTH 35015\nETH_P_PROFINET 34962\nETH_P_PRP 35067\nETH_P_PUP 512\nETH_P_PUPAT 513\n"
     "ETH_P_QINQ1 37120\nETH_P_QINQ2 37376\nETH_P_QINQ3 37632\nETH_P_RARP 32821\nETH_P_REALTEK 34969\n"
     "ETH_P_SCA 24583\nETH_P_SLOW 34825\nETH_P_SNAP 5\nETH_P_TDLS 35085\nETH_P_TEB 25944\nETH_P_TIPC 35018\n"
     "ETH_P_TRAILER 28\nETH_P_TR_802_2 17\nETH_P_TSN 8944\nETH_P_WAN_PPP 7\nETH_P_WCCP 34878\nETH_P_X25 2053\n"
     "ETH_P_XDSA 248\nETH_TLEN 2\nETH_ZLEN 60\n"},
    {"net/ethernet.h netinet/if_ether.h* netinet/ether.h*",
     "ETHERMIN 46\nETHERMTU 1500\nETHERTYPE_AARP 33011\nETHERTYPE_ARP 2054\nETHERTYPE_AT 32923\n"
     "ETHERTYPE_IP 2048\nETHERTYPE_IPV6 34525\nETHERTYPE_IPX 33079\nETHERTYPE_LOOPBACK 36864\n"
     "ETHERTYPE_NTRAILER 16\nETHERTYPE_PUP 512\nETHERTYPE_REVARP 32821\nETHERTYPE_SPRITE 1280\n"
     "ETHERTYPE_TRAIL 4096\nETHERTYPE_VLAN 33024\nETHER_ADDR_LEN 6\nETHER_CRC_LEN 4\nETHER_HDR_LEN 14\n"
     "ETHER_MAX_LEN 1518\nETHER_MIN_LEN 64\nETHER_TYPE_LEN 2\n"},
    {"netinet/ip6.h",
     "IP6F_MORE_FRAG 256\nIP6F_OFF_MASK 63743\nIP6F_RESERVED_MASK 1536\nIP6OPT_JUMBO 194\nIP6OPT_JUMBO_LEN 6\n"
     "IP6OPT_NSAP_ADDR 195\nIP6OPT_PAD1 0\nIP6OPT_PADN 1\nIP6OPT_ROUTER_ALERT 5\nIP6OPT_TUNNEL_LIMIT 4\n"
     "IP6OPT_TYPE_DISCARD 64\nIP6OPT_TYPE_FORCEICMP 128\nIP6OPT_TYPE_ICMP 192\nIP6OPT_TYPE_MUTABLE 32\n"
     "IP6OPT_TYPE_SKIP 0\nIP6_ALERT_AN 512\nIP6_ALERT_MLD 0\nIP6_ALERT_RSVP 256\n"
     "ip6_flow ip6_ctlun.ip6_un1.ip6_un1_flow\nip6_hlim ip6_ctlun.ip6_un1.ip6_un1_hlim\n"
     "ip6_hops ip6_ctlun.ip6_un1.ip6_un1_hlim\nip6_nxt ip6_ctlun.ip6_un1.ip6_un1_nxt\n"
     "ip6_plen ip6_ctlun.ip6_un1.ip6_un1_plen\nip6_vfc ip6_ctlun.ip6_un2_vfc\n"},
    {"netinet/icmp6.h",
     "ICMP6_DST_UNREACH 1\nICMP6_DST_UNREACH_ADDR 3\nICMP6_DST_UNREACH_ADMIN 1\n"
     "ICMP6_DST_UNREACH_BEYONDSCOPE 2\nICMP6_DST_UNREACH_NOPORT 4\nICMP6_DST_UNREACH_NOROUTE 0\n"
     "ICMP6_ECHO_REPLY 129\nICMP6_ECHO_REQUEST 128\nICMP6_FILTER 1\nICMP6_FILTER_BLOCK 1\n"
     "ICMP6_FILTER_BLOCKOTHERS 3\nICMP6_FILTER_PASS 2\nICMP6_FILTER_PASSONLY 4\nICMP6_INFOMSG_MASK 128\n"
     "ICMP6_PACKET_TOO_BIG 2\nICMP6_PARAMPROB_HEADER 0\nICMP6_PARAMPROB_NEXTHEADER 1\nICMP6_PARAMPROB_OPTION 2\n"
     "ICMP6_PARAM_PROB 4\nICMP6_ROUTER_RENUMBERING 138\nICMP6_RR_FLAGS_FORCEAPPLY 32\n"
     "ICMP6_RR_FLAGS_PREVDONE 8\nICMP6_RR_FLAGS_REQRESULT 64\nICMP6_RR_FLAGS_SPECSITE 16\n"
     "ICMP6_RR_FLAGS_TEST 128\nICMP6_RR_PCOUSE_FLAGS_DECRPLTIME 64\nICMP6_RR_PCOUSE_FLAGS_DECRVLTIME 128\n"
     "ICMP6_RR_PCOUSE_RAFLAGS_AUTO 16\nICMP6_RR_PCOUSE_RAFLAGS_ONLINK 32\nICMP6_RR_RESULT_FLAGS_FORBIDDEN 256\n"
     "ICMP6_RR_RESULT_FLAGS_OOB 512\nICMP6_TIME_EXCEEDED 3\nICMP6_TIME_EXCEED_REASSEMBLY 1\n"
     "ICMP6_TIME_EXCEED_TRANSIT 0\nicmp6_data16 icmp6_dataun.icmp6_un_data16\n"
     "icmp6_data32 icmp6_dataun.icmp6_un_data32\nicmp6_data8 icmp6_dataun.icmp6_un_data8\n"
     "icmp6_id icmp6_data16[0]\nicmp6_maxdelay icmp6_data16[0]\nicmp6_mtu icmp6_data32[0]\n"
     "icmp6_pptr icmp6_data32[0]\nicmp6_seq icmp6_data16[1]\n"},
    {"netinet/if_ether.h* net/if_arp.h netinet/ether.h*",
     "ARPD_FLUSH 3\nARPD_LOOKUP 2\nARPD_UPDATE 1\nARPHRD_ADAPT 264\nARPHRD_APPLETLK 8\nARPHRD_ARCNET 7\n"
     "ARPHRD_ASH 781\nARPHRD_ATM 19\nARPHRD_AX25 3\nARPHRD_BIF 775\nARPHRD_CAN 280\nARPHRD_CHAOS 5\n"
     "ARPHRD_CISCO 513\nARPHRD_CSLIP 257\nARPHRD_CSLIP6 259\nARPHRD_DDCMP 517\nARPHRD_DLCI 15\n"
     "ARPHRD_ECONET 782\nARPHRD_EETHER 2\nARPHRD_ETHER 1\nARPHRD_EUI64 27\nARPHRD_FCAL 785\n"
     "ARPHRD_FCFABRIC 787\nARPHRD_FCPL 786\nARPHRD_FCPP 784\nARPHRD_FDDI 774\nARPHRD_FRAD 770\nARPHRD_HDLC 513\n"
     "ARPHRD_HIPPI 780\nARPHRD_HWX25 272\nARPHRD_IEEE1394 24\nARPHRD_IEEE802 6\nARPHRD_IEEE80211 801\n"
     "ARPHRD_IEEE80211_PRISM 802\nARPHRD_IEEE80211_RADIOTAP 803\nARPHRD_IEEE802154 804\n"
     "ARPHRD_IEEE802154_PHY 805\nARPHRD_IEEE802_TR 800\nARPHRD_INFINIBAND 32\nARPHRD_IPDDP 777\n"
     "ARPHRD_IPGRE 778\nARPHRD_IRDA 783\nARPHRD_LAPB 516\nARPHRD_LOCALTLK 773\nARPHRD_LOOPBACK 772\n"
     "ARPHRD_MCTP 290\nARPHRD_METRICOM 23\nARPHRD_NETROM 0\nARPHRD_NONE 65534\nARPHRD_PIMREG 779\n"
     "ARPHRD_PPP 512\nARPHRD_PRONET 4\nARPHRD_RAWHDLC 518\nARPHRD_RAWIP 519\nARPHRD_ROSE 270\nARPHRD_RSRVD 260\n"
     "ARPHRD_SIT 776\nARPHRD_SKIP 771\nARPHRD_SLIP 256\nARPHRD_SLIP6 258\nARPHRD_TUNNEL 768\n"
     "ARPHRD_TUNNEL6 769\nARPHRD_VOID 65535\nARPHRD_X25 271\nARPOP_InREPLY 9\nARPOP_InREQUEST 8\nARPOP_NAK 10\n"
     "ARPOP_REPLY 2\nARPOP_REQUEST 1\nARPOP_RREPLY 4\nARPOP_RREQUEST 3\nATF_COM 2\nATF_DONTPUB 64\n"
     "ATF_MAGIC 128\nATF_NETMASK 32\nATF_PERM 4\nATF_PUBL 8\nATF_USETRAILERS 16\nMAX_ADDR_LEN 7\n"},
    {"linux/udp.h",
     "TCP_ENCAP_ESPINTCP 7\nUDP_ENCAP_RXRPC 6\n"},
    {"linux/tcp.h",
     "TCPF_CA_CWR 4\nTCPF_CA_Disorder 2\nTCPF_CA_Loss 16\nTCPF_CA_Open 1\nTCPF_CA_Recovery 8\n"
     "TCPI_OPT_USEC_TS 64\n"
     ""
     "TCP_RECEIVE_ZEROCOPY_FLAG_TLB_CLEAN_HINT 1\n"},
    {"linux/ip.h",
     "IPOPT_CIPSO 134\n"},
    {"linux/icmp.h",
     "ICMP_FILTER 1\n"},
    {"netinet/if_ether.h* netinet/ether.h*",
     "arp_hln ea_hdr.ar_hln\narp_hrd ea_hdr.ar_hrd\narp_op ea_hdr.ar_op\narp_pln ea_hdr.ar_pln\n"
     "arp_pro ea_hdr.ar_pro\n"},
    {"netinet/ip.h netinet/ip_icmp.h* linux/ip.h",
     "IPOPT_CLASS(o) ((o) & IPOPT_CLASS_MASK)\nIPOPT_COPIED(o) ((o) & IPOPT_COPY)\n"
     "IPOPT_NUMBER(o) ((o) & IPOPT_NUMBER_MASK)\n"},
    {"netinet/ip_icmp.h*",
     "ICMP_ADVLEN(p) (8 + ((p)->icmp_ip.ip_hl << 2) + 8)\n"
     "ICMP_INFOTYPE(type) ((type) == ICMP_ECHOREPLY || (type) == ICMP_ECHO || (type) == ICMP_ROUTERADVERT || (type) == ICMP_ROUTERSOLICIT || (type) == ICMP_TSTAMP || (type) == ICMP_TSTAMPREPLY || (type) == ICMP_IREQ || (type) == ICMP_IREQREPLY || (type) == ICMP_MASKREQ || (type) == ICMP_MASKREPLY)\n"},
    {"net/ethernet.h netinet/if_ether.h* netinet/ether.h*",
     "ETHER_IS_VALID_LEN(foo) ((foo) >= ETHER_MIN_LEN && (foo) <= ETHER_MAX_LEN)\n"},
    {"netinet/ip6.h",
     "IP6OPT_TYPE(o) ((o) & 192)\n"},
    {"netinet/icmp6.h",
     "ICMP6_FILTER_WILLPASS(type, filterp) ((((filterp)->icmp6_filt[(type) >> 5]) & (1U << ((type) & 31))) == 0)\n"
     "ICMP6_FILTER_WILLBLOCK(type, filterp) ((((filterp)->icmp6_filt[(type) >> 5]) & (1U << ((type) & 31))) != 0)\n"
     "ICMP6_FILTER_SETPASS(type, filterp) (((filterp)->icmp6_filt[(type) >> 5]) &= ~(1U << ((type) & 31)))\n"
     "ICMP6_FILTER_SETBLOCK(type, filterp) (((filterp)->icmp6_filt[(type) >> 5]) |= (1U << ((type) & 31)))\n"
     "ICMP6_FILTER_SETPASSALL(filterp) __builtin_memset(filterp, 0, sizeof(struct icmp6_filter))\n"
     "ICMP6_FILTER_SETBLOCKALL(filterp) __builtin_memset(filterp, 255, sizeof(struct icmp6_filter))\n"},
#elif defined(FTL_OS_MACOS)
    {"net/ethernet.h netinet/if_ether.h", "ether_addr_octet octet\n"},
    {"netinet/ip.h netinet/ip_icmp.h",
     "IPDEFTTL 64\nIPFRAGTTL 30\nIPOPT_CONTROL 0\nIPOPT_DEBMEAS 64\nIPOPT_EOL 0\nIPOPT_LSRR 131\n"
     "IPOPT_MINOFF 4\nIPOPT_NOP 1\nIPOPT_OFFSET 2\nIPOPT_OLEN 1\nIPOPT_OPTVAL 0\nIPOPT_RA 148\n"
     "IPOPT_RESERVED1 32\nIPOPT_RESERVED2 96\nIPOPT_RR 7\nIPOPT_SATID 136\nIPOPT_SECURITY 130\n"
     "IPOPT_SECUR_CONFID 61749\nIPOPT_SECUR_EFTO 30874\nIPOPT_SECUR_MMMM 48205\nIPOPT_SECUR_RESTR 44819\n"
     "IPOPT_SECUR_SECRET 55176\nIPOPT_SECUR_TOPSECRET 27589\nIPOPT_SECUR_UNCLASS 0\nIPOPT_SSRR 137\n"
     "IPOPT_TS 68\nIPOPT_TS_PRESPEC 3\nIPOPT_TS_TSANDADDR 1\nIPOPT_TS_TSONLY 0\nIPTTLDEC 1\nIPVERSION 4\n"
     "IP_DF 16384\nIP_MAXPACKET 65535\nIP_MF 8192\nIP_MSS 576\nIP_OFFMASK 8191\nIP_RF 32768\nMAXTTL 255\n"},
    {"netinet/tcp.h*",
     "TCP6_MSS 1024\nTCPOLEN_ACCECN_COUNTER 3\nTCPOLEN_ACCECN_EMPTY 2\nTCPOLEN_CC 6\nTCPOLEN_CC_APPA 8\n"
     "TCPOLEN_EOL 1\nTCPOLEN_FASTOPEN_REQ 2\nTCPOLEN_MAXSEG 4\nTCPOLEN_NOP 1\nTCPOLEN_SACK 8\n"
     "TCPOLEN_SACKHDR 2\nTCPOLEN_SACK_PERMITTED 2\nTCPOLEN_SIGNATURE 18\nTCPOLEN_TIMESTAMP 10\n"
     "TCPOLEN_TSTAMP_APPA 12\nTCPOLEN_WINDOW 3\nTCPOPT_ACCECN0 172\nTCPOPT_ACCECN1 174\nTCPOPT_CC 11\n"
     "TCPOPT_CCECHO 13\nTCPOPT_CCNEW 12\nTCPOPT_EOL 0\nTCPOPT_FASTOPEN 34\nTCPOPT_MAXSEG 2\nTCPOPT_NOP 1\n"
     "TCPOPT_SACK 5\nTCPOPT_SACK_HDR 16844032\nTCPOPT_SACK_PERMITTED 4\nTCPOPT_SACK_PERMIT_HDR 16843778\n"
     "TCPOPT_SIGNATURE 19\nTCPOPT_TIMESTAMP 8\nTCPOPT_TSTAMP_HDR 16844810\nTCPOPT_WINDOW 3\nTCP_MAXHLEN 60\n"
     "TCP_MAXOLEN 40UL\nTCP_MAXWIN 65535\nTCP_MAX_SACK 4\nTCP_MAX_WINSHIFT 14\nTCP_MINMSS 216\nTCP_MSS 512\n"
     "TH_ACCEPT 23\nTH_ACE 448\nTH_ACK 16\nTH_AE 256\nTH_CWR 128\nTH_ECE 64\nTH_FIN 1\nTH_FLAGS 247\n"
     "TH_FLAGS_ALL 255\nTH_PUSH 8\nTH_RST 4\nTH_SYN 2\nTH_URG 32\n"},
    {"netinet/ip_icmp.h",
     "ICMP_ADVLENMIN 36UL\nICMP_ALTHOSTADDR 6\nICMP_DATACONVERR 31\nICMP_ECHO 8\nICMP_ECHOREPLY 0\n"
     "ICMP_IPV6_IAMHERE 34\nICMP_IPV6_WHEREAREYOU 33\nICMP_IREQ 15\nICMP_IREQREPLY 16\nICMP_MASKLEN 12\n"
     "ICMP_MASKREPLY 18\nICMP_MASKREQ 17\nICMP_MAXTYPE 40\nICMP_MINLEN 8\nICMP_MOBILE_REDIRECT 32\n"
     "ICMP_MOBILE_REGREPLY 36\nICMP_MOBILE_REGREQUEST 35\nICMP_PARAMPROB 12\nICMP_PARAMPROB_ERRATPTR 0\n"
     "ICMP_PARAMPROB_LENGTH 2\nICMP_PARAMPROB_OPTABSENT 1\nICMP_PHOTURIS 40\nICMP_PHOTURIS_AUTH_FAILED 2\n"
     "ICMP_PHOTURIS_DECRYPT_FAILED 3\nICMP_PHOTURIS_UNKNOWN_INDEX 1\nICMP_REDIRECT 5\nICMP_REDIRECT_HOST 1\n"
     "ICMP_REDIRECT_NET 0\nICMP_REDIRECT_TOSHOST 3\nICMP_REDIRECT_TOSNET 2\nICMP_ROUTERADVERT 9\n"
     "ICMP_ROUTERADVERT_NORMAL 0\nICMP_ROUTERADVERT_NOROUTE_COMMON 16\nICMP_ROUTERSOLICIT 10\nICMP_SKIP 39\n"
     "ICMP_SOURCEQUENCH 4\nICMP_TIMXCEED 11\nICMP_TIMXCEED_INTRANS 0\nICMP_TIMXCEED_REASS 1\n"
     "ICMP_TRACEROUTE 30\nICMP_TSLEN 20UL\nICMP_TSTAMP 13\nICMP_TSTAMPREPLY 14\nICMP_UNREACH 3\n"
     "ICMP_UNREACH_FILTER_PROHIB 13\nICMP_UNREACH_HOST 1\nICMP_UNREACH_HOST_PRECEDENCE 14\n"
     "ICMP_UNREACH_HOST_PROHIB 10\nICMP_UNREACH_HOST_UNKNOWN 7\nICMP_UNREACH_ISOLATED 8\n"
     "ICMP_UNREACH_NEEDFRAG 4\nICMP_UNREACH_NET 0\nICMP_UNREACH_NET_PROHIB 9\nICMP_UNREACH_NET_UNKNOWN 6\n"
     "ICMP_UNREACH_PORT 3\nICMP_UNREACH_PRECEDENCE_CUTOFF 15\nICMP_UNREACH_PROTOCOL 2\nICMP_UNREACH_SRCFAIL 5\n"
     "ICMP_UNREACH_TOSHOST 12\nICMP_UNREACH_TOSNET 11\nicmp_data icmp_dun.id_data\n"
     "icmp_gwaddr icmp_hun.ih_gwaddr\nicmp_id icmp_hun.ih_idseq.icd_id\nicmp_ip icmp_dun.id_ip.idi_ip\n"
     "icmp_lifetime icmp_hun.ih_rtradv.irt_lifetime\nicmp_mask icmp_dun.id_mask\n"
     "icmp_nextmtu icmp_hun.ih_pmtu.ipm_nextmtu\nicmp_num_addrs icmp_hun.ih_rtradv.irt_num_addrs\n"
     "icmp_otime icmp_dun.id_ts.its_otime\nicmp_pmvoid icmp_hun.ih_pmtu.ipm_void\nicmp_pptr icmp_hun.ih_pptr\n"
     "icmp_radv icmp_dun.id_radv\nicmp_rtime icmp_dun.id_ts.its_rtime\nicmp_seq icmp_hun.ih_idseq.icd_seq\n"
     "icmp_ttime icmp_dun.id_ts.its_ttime\nicmp_void icmp_hun.ih_void\nicmp_wpa icmp_hun.ih_rtradv.irt_wpa\n"},
    {"net/ethernet.h netinet/if_ether.h",
     "ETHERMIN 46\nETHERMTU 1500\nETHERTYPE_ARP 2054\nETHERTYPE_IP 2048\nETHERTYPE_IPV6 34525\n"
     "ETHERTYPE_LOOPBACK 36864\nETHERTYPE_NTRAILER 16\nETHERTYPE_PAE 34958\nETHERTYPE_PTP 35063\n"
     "ETHERTYPE_PUP 512\nETHERTYPE_REVARP 32821\nETHERTYPE_RSN_PREAUTH 35015\nETHERTYPE_TRAIL 4096\n"
     "ETHERTYPE_VLAN 33024\nETHERTYPE_WAI 34996\nETHER_ADDR_LEN 6\nETHER_ALIGN 2\nETHER_CRC_LEN 4\n"
     "ETHER_HDR_LEN 14\nETHER_MAX_LEN 1518\nETHER_MIN_LEN 64\nETHER_TYPE_LEN 2\n"},
    {"netinet/ip6.h",
     "IP6FLOW_DSCP_MASK 264241152\nIP6FLOW_DSCP_SHIFT 22\nIP6F_MORE_FRAG 256\nIP6F_OFF_MASK 63743\n"
     "IP6F_RESERVED_MASK 1536\nIP6OPT_EID 138\nIP6OPT_JUMBO 194\nIP6OPT_JUMBO_LEN 6\nIP6OPT_MINLEN 2\n"
     "IP6OPT_MUTABLE 32\nIP6OPT_NSAP_ADDR 195\nIP6OPT_PAD1 0\nIP6OPT_PADN 1\nIP6OPT_ROUTER_ALERT 5\n"
     "IP6OPT_RTALERT 5\nIP6OPT_RTALERT_ACTNET 2\nIP6OPT_RTALERT_LEN 4\nIP6OPT_RTALERT_MLD 0\n"
     "IP6OPT_RTALERT_RSVP 1\nIP6OPT_TUNNEL_LIMIT 4\nIP6OPT_TYPE_DISCARD 64\nIP6OPT_TYPE_FORCEICMP 128\n"
     "IP6OPT_TYPE_ICMP 192\nIP6OPT_TYPE_SKIP 0\nIP6TOS_CE 1\nIP6TOS_ECT 2\nIP6_ALERT_AN 512\nIP6_ALERT_MLD 0\n"
     "IP6_ALERT_RSVP 256\nIPV6_DEFHLIM 64\nIPV6_FLOWINFO_MASK 4294967055U\nIPV6_FLOWLABEL_MASK 4294905600U\n"
     "IPV6_FLOW_ECN_MASK 12288\nIPV6_MAXHLIM 255\nIPV6_MAXOPTHDR 2048\nIPV6_MAXPACKET 65535\nIPV6_MMTU 1280\n"
     "IPV6_VERSION 96\nIPV6_VERSION_MASK 240\nip6_flow ip6_ctlun.ip6_un1.ip6_un1_flow\n"
     "ip6_hlim ip6_ctlun.ip6_un1.ip6_un1_hlim\nip6_hops ip6_ctlun.ip6_un1.ip6_un1_hlim\n"
     "ip6_nxt ip6_ctlun.ip6_un1.ip6_un1_nxt\nip6_plen ip6_ctlun.ip6_un1.ip6_un1_plen\n"
     "ip6_vfc ip6_ctlun.ip6_un2_vfc\n"},
    {"netinet/icmp6.h",
     "ICMP6_DST_UNREACH 1\nICMP6_DST_UNREACH_ADDR 3\nICMP6_DST_UNREACH_ADMIN 1\n"
     "ICMP6_DST_UNREACH_BEYONDSCOPE 2\nICMP6_DST_UNREACH_NOPORT 4\nICMP6_DST_UNREACH_NOROUTE 0\n"
     "ICMP6_DST_UNREACH_NOTNEIGHBOR 2\nICMP6_ECHO_REPLY 129\nICMP6_ECHO_REQUEST 128\nICMP6_FQDN_QUERY 139\n"
     "ICMP6_FQDN_REPLY 140\nICMP6_INFOMSG_MASK 128\nICMP6_MAXTYPE 201\nICMP6_MEMBERSHIP_QUERY 130\n"
     "ICMP6_MEMBERSHIP_REDUCTION 132\nICMP6_MEMBERSHIP_REPORT 131\nICMP6_NI_QUERY 139\nICMP6_NI_REFUSED 1\n"
     "ICMP6_NI_REPLY 140\nICMP6_NI_SUBJ_FQDN 1\nICMP6_NI_SUBJ_IPV4 2\nICMP6_NI_SUBJ_IPV6 0\nICMP6_NI_SUCCESS 0\n"
     "ICMP6_NI_UNKNOWN 2\nICMP6_PACKET_TOO_BIG 2\nICMP6_PARAMPROB_FIRSTFRAG_INCOMP_HDR 3\n"
     "ICMP6_PARAMPROB_HEADER 0\nICMP6_PARAMPROB_NEXTHEADER 1\nICMP6_PARAMPROB_OPTION 2\nICMP6_PARAM_PROB 4\n"
     "ICMP6_ROUTER_RENUMBERING 138\nICMP6_ROUTER_RENUMBERING_COMMAND 0\nICMP6_ROUTER_RENUMBERING_RESULT 1\n"
     "ICMP6_ROUTER_RENUMBERING_SEQNUM_RESET 255\nICMP6_RR_FLAGS_FORCEAPPLY 32\nICMP6_RR_FLAGS_PREVDONE 8\n"
     "ICMP6_RR_FLAGS_REQRESULT 64\nICMP6_RR_FLAGS_SPECSITE 16\nICMP6_RR_FLAGS_TEST 128\n"
     "ICMP6_RR_PCOUSE_FLAGS_DECRPLTIME 64\nICMP6_RR_PCOUSE_FLAGS_DECRVLTIME 128\n"
     "ICMP6_RR_PCOUSE_RAFLAGS_AUTO 64\nICMP6_RR_PCOUSE_RAFLAGS_ONLINK 128\nICMP6_RR_RESULT_FLAGS_FORBIDDEN 256\n"
     "ICMP6_RR_RESULT_FLAGS_OOB 512\nICMP6_TIME_EXCEEDED 3\nICMP6_TIME_EXCEED_REASSEMBLY 1\n"
     "ICMP6_TIME_EXCEED_TRANSIT 0\nICMP6_WRUREPLY 140\nICMP6_WRUREQUEST 139\n"
     "icmp6_data16 icmp6_dataun.icmp6_un_data16\nicmp6_data32 icmp6_dataun.icmp6_un_data32\n"
     "icmp6_data8 icmp6_dataun.icmp6_un_data8\nicmp6_id icmp6_data16[0]\nicmp6_maxdelay icmp6_data16[0]\n"
     "icmp6_mtu icmp6_data32[0]\nicmp6_pptr icmp6_data32[0]\nicmp6_seq icmp6_data16[1]\n"},
    {"netinet/if_ether.h net/if_arp.h",
     "ARPHRD_ETHER 1\nARPHRD_FRELAY 15\nARPHRD_IEEE1394 24\nARPHRD_IEEE1394_EUI64 27\nARPHRD_IEEE802 6\n"
     "ARPOP_INVREPLY 9\nARPOP_INVREQUEST 8\nARPOP_REPLY 2\nARPOP_REQUEST 1\nARPOP_REVREPLY 4\n"
     "ARPOP_REVREQUEST 3\nATF_COM 2\nATF_INUSE 1\nATF_PERM 4\nATF_PUBL 8\nATF_USETRAILERS 16\n"},
    {"netinet/if_ether.h",
     "arp_hln ea_hdr.ar_hln\narp_hrd ea_hdr.ar_hrd\narp_op ea_hdr.ar_op\narp_pln ea_hdr.ar_pln\n"
     "arp_pro ea_hdr.ar_pro\n"},
    {"netinet/ip.h netinet/ip_icmp.h",
     "IPOPT_CLASS(o) ((o) & 96)\nIPOPT_COPIED(o) ((o) & 128)\nIPOPT_NUMBER(o) ((o) & 31)\n"},
    {"netinet/ip_icmp.h",
     "ICMP_ADVLEN(p) (8 + ((p)->icmp_ip.ip_hl << 2) + 8)\n"
     "ICMP_INFOTYPE(type) ((type) == ICMP_ECHOREPLY || (type) == ICMP_ECHO || (type) == ICMP_ROUTERADVERT || (type) == ICMP_ROUTERSOLICIT || (type) == ICMP_TSTAMP || (type) == ICMP_TSTAMPREPLY || (type) == ICMP_IREQ || (type) == ICMP_IREQREPLY || (type) == ICMP_MASKREQ || (type) == ICMP_MASKREPLY)\n"},
    {"net/ethernet.h netinet/if_ether.h",
     "ETHER_IS_VALID_LEN(foo) ((foo) >= ETHER_MIN_LEN && (foo) <= ETHER_MAX_LEN)\n"},
    {"netinet/ip6.h",
     "IP6OPT_TYPE(o) ((o) & 192)\n"},
    {"netinet/icmp6.h",
     "ICMP6_FILTER_WILLPASS(type, filterp) ((((filterp)->icmp6_filt[(type) >> 5]) & (1U << ((type) & 31))) != 0)\n"
     "ICMP6_FILTER_WILLBLOCK(type, filterp) ((((filterp)->icmp6_filt[(type) >> 5]) & (1U << ((type) & 31))) == 0)\n"
     "ICMP6_FILTER_SETPASS(type, filterp) (((filterp)->icmp6_filt[(type) >> 5]) |= (1U << ((type) & 31)))\n"
     "ICMP6_FILTER_SETBLOCK(type, filterp) (((filterp)->icmp6_filt[(type) >> 5]) &= ~(1U << ((type) & 31)))\n"
     "ICMP6_FILTER_SETPASSALL(filterp) __builtin_memset(filterp, 255, sizeof(struct icmp6_filter))\n"
     "ICMP6_FILTER_SETBLOCKALL(filterp) __builtin_memset(filterp, 0, sizeof(struct icmp6_filter))\n"},
#endif
    {},
};
// These enclose the structures for the writer of -E output.
inline constexpr StringView packet_begin = "__FTL_PACKET_BEGIN", packet_end = "__FTL_PACKET_END";
// The macro that says that an entry has been inserted.
inline String packet_guard(const PacketLines& m) {
    const bool types = &m >= std::begin(packet_types) && &m < std::end(packet_types);
    String name = types ? "__FTL_PACKET_T" : "__FTL_PACKET_M";
    return name + (m.group.empty() ? std::to_string(&m - (types ? packet_types : packet_macros)) : String(m.group));
}
// Whether the headers have a structure of this name.
inline bool packet_type(StringView name) {
    const String def = "struct " + String(name) + " {";
    return any_of(packet_types, [&](const PacketLines& m) { return m.lines.find(def) != StringView::npos; });
}
// The end of the header's name in the list, or null.
inline const char* packet_header(StringView headers, StringView h) {
    for (usize k = headers.find(h); k != StringView::npos; k = headers.find(h, k + 1)) {
        usize e = k + h.size();
        if ((!k || headers[k - 1] == ' ') && (e == headers.size() || headers[e] == ' ' || headers[e] == '*'))
            return headers.data() + e;
    }
    return nullptr;
}

}
