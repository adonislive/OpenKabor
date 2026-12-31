#include "Hardware.h"

// 0x1002fc60 -- the computer's memory as a line of the list REGTEXT_MEMORY, 1 (< 16M) to 9 (128M, also for more)
short __cdecl getMemoryChoice()
{
    unsigned int megabytes = getTotalPhysicalMemory() >> 20;

    if (megabytes < 15)
        return 1;
    if (megabytes < 23)
        return 2;
    if (megabytes < 31)
        return 3;
    if (megabytes < 47)
        return 4;
    if (megabytes < 63)
        return 5;
    if (megabytes < 79)
        return 6;
    if (megabytes < 95)
        return 7;
    if (megabytes < 100)
        return 8;
    return 9;
}
