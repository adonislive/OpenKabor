/* 0x10080e90 GetCpuSpeed3: as GetCpuSpeed2 0x10080e00, with a second of the clock (time) in place of timeGetTime. The DLL's own
   mistake there is in this one too. */
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "Rdtsc.h"

int GetCpuSpeed3(void)
{
    char text[64];
    unsigned int first, last;
    unsigned int speed;
    time_t before, start;

    before = time(0);
    start = time(0);
    while (start == before)
        start = time(0);
    first = 0;
    RDTSC_READ_LOW(first)
    while (start == time(0))
        ;
    last = 0;
    RDTSC_READ_LOW(last)
    speed = (last - first) / 1000;
    sprintf(text, "time()-cpuSpeed:%d\n", speed);
    OutputDebugStringA(text);
    return speed;
}
