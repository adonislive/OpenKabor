#include "rdplib.h"

// 0x1003bad0 time_get_ms (the Mac client's name) -- the time in milliseconds since Windows started
unsigned int __cdecl time_get_ms()
{
    return timeGetTime();
}
