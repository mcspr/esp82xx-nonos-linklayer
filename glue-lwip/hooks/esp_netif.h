/*
 * SPDX-FileContributor: ESP8266 Arduino Core Maintainers
 * SPDX-License-Identifier: BSD-3-Clause
 */

#if !defined ESP_NETIF_H
#define ESP_NETIF_H

/** always export ethernet header contents */
#include "lwip/netif.h"

#ifdef __cplusplus
extern "C" {
#endif

/** status callback for netif, whenever it is set UP or DOWN */
void netif_status_changed (struct netif*);

/** packet capture callback from esp side */
#define HAS_PHY_CAPTURE 1
extern void (*phy_capture) (int netif_idx, const char* data, size_t len, int out, int success);

#ifdef __cplusplus
} // extern "C"
#endif

#endif /* ESP_NETIF_H */
