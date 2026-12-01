#if !defined MYLWIPOPTS_H
#define MYLWIPOPTS_H

/* for esp8266/Arduino, based on lwip-2.1.3 lwip/opt.h */

#define NO_SYS                          1 // 0

#define LWIP_TCPIP_CORE_LOCKING         0 // 1

#define MEM_LIBC_MALLOC                 1 // 0

#define mem_clib_free(p)     			vPortFree(p, NULL, -1)
#define mem_clib_malloc(s)   			pvPortMalloc(s, NULL, -1)
#define mem_clib_calloc(n,s) 			pvPortZalloc(n*s, NULL, -1)

#define MEM_ALIGNMENT                   4 // 1

#define MEMP_MEM_MALLOC                 1 // 0
#define MEMP_NUM_PBUF                   10 //16
#define MEMP_NUM_TCP_PCB_LISTEN         2 // 8
#define MEMP_NUM_TCP_SEG                10 // 16
#define MEMP_NUM_REASSDATA              0 // 5
#define MEMP_NUM_FRAG_PBUF              0 // 15
#define MEMP_NUM_ARP_QUEUE              10 // 30
#define MEMP_NUM_NETBUF                 0 // 2
#define MEMP_NUM_NETCONN                0 // 4
#define MEMP_NUM_TCPIP_MSG_API          4 // 8
#define MEMP_NUM_TCPIP_MSG_INPKT        4 // 8
#define MEMP_NUM_LOCALHOSTLIST          0 // 1

#define PBUF_POOL_SIZE                  10 // 16

#define ARP_QUEUEING                    1 // 0

#define IP_FORWARD                      LWIP_FEATURES // 0
#define IP_REASSEMBLY                   LWIP_FEATURES // 1
#define IP_FRAG                         LWIP_FEATURES // 1

#define IP_NAPT                         (LWIP_FEATURES && !LWIP_IPV6)

#define LWIP_RAW                        1 // 0
#define LWIP_DHCP                       1 // 0
#define DHCP_DOES_ARP_CHECK             0 // (LWIP_DHCP && LWIP_ARP)
#define LWIP_DHCP_GET_NTP_SRV           1 // 0
#define LWIP_AUTOIP                     LWIP_FEATURES // 0
#define LWIP_DHCP_AUTOIP_COOP           LWIP_FEATURES // 0

#define LWIP_IGMP                       1 // 0
#define LWIP_DNS                        1 // 0
#define DNS_TABLE_SIZE                  3 // 4
#define DNS_MAX_NAME_LENGTH             128 // 256
#define DNS_DOES_NAME_CHECK             0 // 1
#define LWIP_DNS_SECURE                 0 // (LWIP_DNS_SECURE_RAND_XID | LWIP_DNS_SECURE_NO_MULTIPLE_OUTSTANDING | LWIP_DNS_SECURE_RAND_SRC_PORT)
#define LWIP_DNS_SUPPORT_MDNS_QUERIES   1 // 0

#define TCP_QUEUE_OOSEQ                 LWIP_FEATURES // LWIP_TCP
#define LWIP_TCP_SACK_OUT               LWIP_FEATURES // 0
#define LWIP_TCP_MAX_SACK_NUM           2 // 4
#define TCP_OOSEQ_MAX_BYTES             TCP_MSS // 0
#define TCP_OOSEQ_MAX_PBUFS             1 // 0
#define TCP_LISTEN_BACKLOG              LWIP_FEATURES // 0
#define TCP_OVERSIZE                    TCP_MSS // TCP_MSS required for esp8266

#define PBUF_LINK_ENCAPSULATION_HLEN    36 // required for esp8266 (36 is EP_OFFSET from original esp implementation)

#define LWIP_SINGLE_NETIF               0 // AP, STA, spi ethernet...
#define LWIP_NETIF_HOSTNAME             1 // 0
#define LWIP_NETIF_STATUS_CALLBACK      1 // 0
#define LWIP_NETIF_TX_SINGLE_PBUF       1 // expected by esp8266 physical layer

#define LWIP_NETCONN                    0 // 1
#define LWIP_SOCKET                     0 // 1
#define LWIP_TCP_KEEPALIVE              1 // 0
#define SO_REUSE                        1 // 0

#define LWIP_STATS                      0 // 1

/**
 * LWIP_CHKSUM_ALGORITHM==3: Checksum algorithm fastest for ESP8266
 */
#define LWIP_CHKSUM_ALGORITHM           3 // 2

#define LWIP_CHECKSUM_CTRL_PER_NETIF    1 // 0

#define LWIP_IPV6_NUM_ADDRESSES         4 // 3
#define LWIP_IPV6_FRAG                  0 // 1
#define LWIP_IPV6_REASS                 0 // LWIP_IPV6
#define LWIP_ND6_QUEUEING               0 // LWIP_IPV6
#define LWIP_ND6_NUM_NEIGHBORS          4 // 10
#define LWIP_ND6_NUM_DESTINATIONS       5 // 10
#define LWIP_ND6_NUM_ROUTERS            2 // 3
#define LWIP_IPV6_DHCP6                 1 // 0
#define LWIP_DHCP6_GET_NTP_SRV          1 // 0

#define LWIP_HOOK_FILENAME "lwip-hooks.h"

/**
 * lwip/opt.h
 * > #include lwipopts.h
 * > #include lwip/debug.h
 * > > #include arch/cc.h - first time gluedebug.h appears
 *
 * debug logging is configured for the whole stack
 * ensure that glue macros are loaded first */
#include "gluedebug.h"

#if ULWIPDEBUG
#define LWIP_DBG_TYPES_ON	(LWIP_DBG_ON|LWIP_DBG_TRACE|LWIP_DBG_STATE|LWIP_DBG_FRESH)  // LWIP_DBG_ON
#endif

/** netif/ppp/ppp_opts.h */

#define PPPOS_SUPPORT       IP_NAPT         // because we don't have proxyarp yet
#define PPP_SUPPORT         PPPOS_SUPPORT
#define PPP_SERVER          1

#if ULWIPDEBUG
#define PRINTPKT_SUPPORT    1
#define PPP_DEBUG           LWIP_DBG_ON
#endif

/** lwip/apps/sntp_opts.h */

// if SNTP_SERVER_ADDRESS is defined, it always overrides user's config
// so we do not define it. sntp server can come from dhcp server, or by
// user.
//#define SNTP_SERVER_ADDRESS	"pool.ntp.org"   // default
//#define SNTP_GET_SERVERS_FROM_DHCP        // implicitely enabled by LWIP_DHCP_GET_NTP_SRV

#define SNTP_SERVER_DNS      1  // support DNS names through sntp_setservername / sntp_getservername

// ref. glue-lwip/lwip-sntp.c for implementation
#define SNTP_SET_SYSTEM_TIME_US(SEC, FRAC) \
	do { \
		extern void sntp_set_system_time_us (s32_t sec, u32_t frac); \
		sntp_set_system_time_us((SEC), (FRAC)); \
	} while (0)

// update delay is a function call, remove macro block comparing it w/ hard-coded limit
#define SNTP_SUPPRESS_DELAY_CHECK 1

/* notice that its not suffixed as FUNC */
#define SNTP_UPDATE_DELAY_NAME sntp_update_delay_MS_rfc_not_less_than_15000  // nb. outdated, actual delay minimum is 60s
#define SNTP_UPDATE_DELAY (u32_t)(SNTP_UPDATE_DELAY_NAME ())

#if LWIP_FEATURES
/** espressif lwip-1.4 hardcoded 3 possible SNTP servers */
#define SNTP_MAX_SERVERS                3
#endif

/** According to the RFC, this shall be a random delay
 * between 1 and 5 minutes (in milliseconds) to prevent load peaks.
 * This can be defined to a random generation function,
 * which must return the delay in milliseconds as u32_t.
 */

/** enable support for startup delay func */
#define SNTP_STARTUP_DELAY 1

#define SNTP_STARTUP_DELAY_NAME sntp_startup_delay_MS_rfc_not_less_than_60000
#define SNTP_STARTUP_DELAY_FUNC (u32_t)(SNTP_STARTUP_DELAY_NAME ())

/**
 * TIME_WAIT tweak
 *
 * MEMP_NUM_TCP_PCB_TIME_WAIT: the number of TCP pcbs in TIME_WAIT state.
 * esp82xx compatibility. not really a memp, manually handled when updating tw list
 * (requires the LWIP_TCP option, 0 = disabled)
 */
#define MEMP_NUM_TCP_PCB_TIME_WAIT 5

#endif /* MYLWIPOPTS_H */
