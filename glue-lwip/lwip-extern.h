/** always externally available function declarations, hooks that are user redefinable */

#pragma once

#include "lwip/opt.h"

#include "lwip/pbuf.h"
#include "lwip/netif.h"

#include "lwip/dhcp.h"
#include "lwip/prot/dhcp.h"

#include "lwip/tcp.h"

#ifdef __cplusplus
extern "C" {
#endif

#if !defined LWIP_ERR_T
#error LWIP_ERR_T definition should come from lwip1.4 from espressif
#endif

/* user-redefinable packet handling */
err_t lwip_unhandled_packet(struct pbuf* pbuf, struct netif* netif);

/* packet capture callback from esp side */
#define HAS_PHY_CAPTURE 1
void (*phy_capture) (int netif_idx, const char* data, size_t len, int out, int success);

/** status callback for netif, whenever it is set UP or DOWN */
void netif_status_changed (struct netif*);

/** externally declared hook for DHCP opts */
void lwip_hook_dhcp_parse_option(struct netif *netif, struct dhcp *dhcp, int state, struct dhcp_msg *msg,
										int msg_type, int option, int option_len, struct pbuf *pbuf,
										int option_value_offset);

/** resolve dns names through local func */
LWIP_ERR_T lwip_dns_lookup_local(const char *name, ip_addr_t *addr, u8_t dns_addrtype);

/** sntp app startup&update delays as weak functions. names are provided through lwipopts */
u32_t SNTP_STARTUP_DELAY_NAME (void);
u32_t SNTP_UPDATE_DELAY_NAME (void);

void sntp_set_system_time (u32_t);

#ifdef __cplusplus
} // extern "C"
#endif
