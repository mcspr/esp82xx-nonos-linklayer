#include "lwip-hooks.h"

#include <sys/time.h>  // timeval, timezone, settimeofday

static const struct timezone *sntp_tz = (struct timezone*)(0xfeedc0de);

void
sntp_set_system_time_us (s32_t sec, u32_t frac)
{
	const struct timeval tv = { sec, frac };
	settimeofday(&tv, sntp_tz);
}

/** SNTP update delay - in milliseconds
 * Default is 1 hour. Must not be below 60 seconds by specification (i.e. 60000)
 */
static const u32_t sntp_update_delay = 60000 * 60;

u32_t SNTP_UPDATE_DELAY_NAME (void) __attribute__((weak));

u32_t
SNTP_UPDATE_DELAY_NAME (void)
{
	return sntp_update_delay;
}

/** According to the RFC, this shall be a random delay
 * between 1 and 5 minutes (in milliseconds) to prevent load peaks.
 * This can be defined to a random generation function,
 * which must return the delay in milliseconds as u32_t.
 */

u32_t SNTP_STARTUP_DELAY_NAME (void) __attribute__((weak));

u32_t
SNTP_STARTUP_DELAY_NAME (void)
{
	return (LWIP_RAND() % 5000);
}
