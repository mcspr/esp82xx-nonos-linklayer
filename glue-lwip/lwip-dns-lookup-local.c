#include "hooks/esp_dns.h"

err_t lwip_dns_lookup_local(const char *name, ip_addr_t *addr, u8_t dns_addrtype)
	__attribute__((weak));

err_t
lwip_dns_lookup_local (const char *name, ip_addr_t *addr, u8_t dns_addrtype)
{
	(void)name;
	(void)addr;
	(void)dns_addrtype;
	return ERR_ARG;
}
