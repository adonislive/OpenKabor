#include "Hardware.h"
#include "Rdtsc.h"

// 0x100336f0 -- the seconds of the computer's clock chip
int __cdecl GetCmosTick()
{
    int seconds = 0;

    RTC_READ_SECONDS(seconds)
    return seconds;
}
