/** declare internal funcs and hook overrides here */

#pragma once

#include "lwip/opt.h"

#include "lwip/netif.h"

#include "lwip/tcp.h"
#include "lwip/priv/tcp_priv.h"

#include "lwip/dhcp.h"
#include "lwip/prot/dhcp.h"

#ifndef LWIP_ERR_T
#error LWIP_ERR_T definition should come from lwip1.4 from espressif
#endif

/* user-redefinable packet handling. */
extern err_t lwip_unhandled_packet(struct pbuf* pbuf, struct netif* netif);
#define LWIP_HOOK_UNKNOWN_ETH_PROTOCOL(pbuf, netif) \
	lwip_unhandled_packet((pbuf), (netif))

/** status callback for netif, whenever it is set UP or DOWN */
void netif_status_changed (struct netif*);

/** externally declared hook for DHCP opts */
extern void lwip_hook_dhcp_parse_option(struct netif *netif, struct dhcp *dhcp, int state, struct dhcp_msg *msg,
										int msg_type, int option, int option_len, struct pbuf *pbuf,
										int option_value_offset);
#define LWIP_HOOK_DHCP_PARSE_OPTION lwip_hook_dhcp_parse_option

/** internally declared hook for DHCP opts */
extern void lwip_hook_dhcp_amend_options(struct netif *netif, struct dhcp *dhcp, int state, struct dhcp_msg *msg,
										 int msg_type, u16_t *option_len_ptr);
#define LWIP_HOOK_DHCP_APPEND_OPTIONS(netif, dhcp, state, msg, msg_type, option_len_ptr) \
{ \
	/* https://github.com/esp8266/Arduino/issues/8223 */ \
	lwip_hook_dhcp_amend_options(netif, dhcp, state, msg, msg_type, option_len_ptr); \
	/* https://github.com/esp8266/Arduino/issues/8247 */ \
	if ((msg_type) == DHCP_DISCOVER) \
		*(option_len_ptr) = dhcp_option_hostname(*(option_len_ptr), (msg)->options, netif); \
}

/** resolve dns names through local func */
extern LWIP_ERR_T lwip_dns_lookup_local(const char *name, ip_addr_t *addr, u8_t dns_addrtype);
#define DNS_LOOKUP_LOCAL_EXTERN lwip_dns_lookup_local

/** after tcp_init, randomize port in tcp_new_port yet again instead of
 * simply incrementing by 1. note of lazy expansion, this gets called
 * in the middle of tcp.c */
#if defined LWIP_RAND
#define LWIP_HOOK_TCP_NEW_PORT(PORT) \
	(PORT) = TCP_ENSURE_LOCAL_PORT_RANGE(LWIP_RAND())
#endif

/**
 * port @me-no-dev time-wait tweak
 * https://github.com/esp8266/Arduino/commit/07f4d4c241df2c552899857f39a4295164f686f2#diff-f8258e71e25fb9985ca3799e3d8b88ecR399
 
 * kills pcbs in TIME_WAIT state until the total number becomes `limit`
 * tcp_kill_timewait(void) calls tcp_abort(struct tcp_pcb*) internally */
static inline
void tcp_timewait_limit (u32_t limit)
{
	if (!limit || !tcp_tw_pcbs)
		return;

	u32_t count;
	struct tcp_pcb* tmp;

	count = 1;
	for (tmp = tcp_tw_pcbs; tmp != NULL; tmp = tmp->next)
		++count;

	while (--count > limit)
		tcp_kill_timewait();
}

#ifndef MEMP_NUM_TCP_PCB_TIME_WAIT
#error MEMP_NUM_TCP_PCB_TIME_WAIT must be set
#else
#if (MEMP_NUM_TCP_PCB_TIME_WAIT) < 0
#error MEMP_NUM_TCP_PCB_TIME_WAIT must be positive
#endif
#endif

/** this gets called before TCP_REG, assume theres one more pcb in the list */
#define TCP_TW_LIMIT() tcp_timewait_limit(MEMP_NUM_TCP_PCB_TIME_WAIT - 1)

/** sntp app startup&update delays as weak functions. names are provided through lwipopts */
extern u32_t SNTP_STARTUP_DELAY_NAME (void);
extern u32_t SNTP_UPDATE_DELAY_NAME (void);

/** whenever SNTP_SET_SYSTEM_TIME_US is unavailable */
extern void sntp_set_system_time (u32_t);
