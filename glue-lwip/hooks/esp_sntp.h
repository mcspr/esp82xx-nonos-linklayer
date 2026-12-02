/*
 * SPDX-FileContributor: ESP8266 Arduino Core Maintainers
 * SPDX-License-Identifier: BSD-3-Clause
 */

#if !defined ESP_SNTP_H
#define ESP_SNTP_H

/** always export lwip sntp app header contents */
#include "lwip/apps/sntp.h"

#ifdef __cplusplus
extern "C" {
#endif

/** user-redefinable functions */
void sntp_set_system_time_us(s32_t sec, u32_t frac);
void sntp_set_system_time(s32_t sec);

/** sntp app startup&update delays as weak functions
 * names are also provided through lwipopts.h for sntp_opts.h */

u32_t sntp_startup_delay_MS_rfc_not_less_than_60000(void);
u32_t sntp_update_delay_MS_rfc_not_less_than_15000(void);

u32_t lwip_sntp_startup_delay(void);
u32_t lwip_sntp_update_delay(void);

#ifdef __cplusplus
} // extern "C"
#endif

#endif /* ESP_SNTP_H */
