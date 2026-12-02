/** always externally available function declarations, hooks that are user redefinable */

#pragma once

#include "lwip/opt.h"

#if !defined LWIP_ERR_T
#error LWIP_ERR_T definition should come from lwip1.4 from espressif
#endif

#include "hooks/esp_dhcp.h"
#include "hooks/esp_dns.h"
#include "hooks/esp_ethernet.h"
#include "hooks/esp_netif.h"
#include "hooks/esp_sntp.h"
