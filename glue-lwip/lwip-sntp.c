#include "hooks/esp_sntp.h"

#if ARDUINO
#include <sys/time.h>  // timeval, timezone, settimeofday

static const struct timezone *sntp_tz = (struct timezone*)(0xfeedc0de);

void
sntp_set_system_time_us (s32_t sec, u32_t frac)
{
	const struct timeval tv = { sec, frac };
	settimeofday(&tv, sntp_tz);
}
#endif

/** SNTP startup delay - in milliseconds
 *
 * According to the RFC, this shall be a random delay
 * between 1 and 5 minutes (in milliseconds) to prevent load peaks.
 * This can be defined to a random generation function,
 * which must return the delay in milliseconds as u32_t.
 */

u32_t sntp_startup_delay_MS_rfc_not_less_than_60000 (void) __attribute__((weak));

u32_t
sntp_startup_delay_MS_rfc_not_less_than_60000 (void)
{
	return 1000 + (LWIP_RAND() % 4000);
}

u32_t lwip_sntp_startup_delay (void)
	__attribute__((weak, alias("sntp_startup_delay_MS_rfc_not_less_than_60000")));

/** SNTP update delay - in milliseconds
 *
 * Default is 1 hour. Must not be below 60 seconds by specification (i.e. 60000)
 */
static const u32_t default_update_delay = 60000 * 60;

/** redirect for legacy function name */
u32_t sntp_update_delay_MS_rfc_not_less_than_15000 (void) __attribute__((weak));

u32_t
sntp_update_delay_MS_rfc_not_less_than_15000 (void)
{
	return default_update_delay;
}

u32_t lwip_sntp_update_delay (void)
	__attribute__((weak, alias("sntp_update_delay_MS_rfc_not_less_than_15000")));
