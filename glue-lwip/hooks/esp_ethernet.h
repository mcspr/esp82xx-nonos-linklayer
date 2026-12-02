/*
 * SPDX-FileContributor: ESP8266 Arduino Core Maintainers
 * SPDX-License-Identifier: BSD-3-Clause
 */

#if !defined ESP_ETHERNET_H
#define ESP_ETHERNET_H

/** always export ethernet header contents */
#include "netif/ethernet.h"

#ifdef __cplusplus
extern "C" {
#endif

/* user-redefinable packet handling */
err_t lwip_hook_unknown_eth_protocol(struct pbuf* pbuf, struct netif* netif);

/* backwards-compatible hook name, alias for the above */
err_t lwip_unhandled_packet(struct pbuf* pbuf, struct netif* netif);

#ifdef __cplusplus
} // extern "C"
#endif

#endif /* ESP_ETHERNET_H */
