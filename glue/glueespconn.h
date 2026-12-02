#pragma once

#include "gluedebug.h"

#if ARDUINO
#undef os_printf
#undef os_printf_plus
#define os_printf udoprintf
#define os_printf udoprintf
#endif
