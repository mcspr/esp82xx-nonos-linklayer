/*
 * SPDX-FileContributor: ESP8266 Arduino Core Maintainers
 * SPDX-License-Identifier: BSD-3-Clause
 */

#if !defined ESP_DNS_H
#define ESP_DNS_H

/** always export lwip dns header contents */
#include "lwip/dns.h"

#ifdef __cplusplus
extern "C" {
#endif

/** resolve dns names through local func */
err_t lwip_dns_lookup_local(const char *name, ip_addr_t *addr, u8_t dns_addrtype);

#ifdef __cplusplus
} // extern "C"
#endif

#endif /* ESP_DNS_H */
