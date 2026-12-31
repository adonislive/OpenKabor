#include "Options.h"

// 0x1001e600 -- the computer's memory in MB
int __cdecl getSystemMemoryInMegabytes()
{
    MEMORYSTATUS status;

    GlobalMemoryStatus(&status);
    return (status.dwTotalPhys >> 20) + 1;   // rounded up: Windows reports a little less than the computer has
}
