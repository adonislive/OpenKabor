#include "Hardware.h"

// 0x1002fc40 -- the computer's memory in bytes
unsigned int __cdecl getTotalPhysicalMemory()
{
    MEMORYSTATUS status;

    GlobalMemoryStatus(&status);
    return status.dwTotalPhys;
}
