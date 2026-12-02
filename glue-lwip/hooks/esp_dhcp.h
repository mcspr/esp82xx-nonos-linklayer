/*
 * SPDX-FileContributor: ESP8266 Arduino Core Maintainers
 * SPDX-License-Identifier: BSD-3-Clause
 */

#if !defined ESP_DHCP_H
#define ESP_DHCP_H

/** always export lwip dhcp and dhcp prot header contents */
#include "lwip/dhcp.h"
#include "lwip/prot/dhcp.h"

#ifdef __cplusplus
extern "C" {
#endif

/** externally declared hook for DHCP opts */
void lwip_hook_dhcp_parse_option(struct netif *netif, struct dhcp *dhcp, int state, struct dhcp_msg *msg,
										int msg_type, int option, int option_len, struct pbuf *pbuf,
										int option_value_offset);

#ifdef __cplusplus
} // extern "C"
#endif

#endif /* ESP_DHCP_H */
