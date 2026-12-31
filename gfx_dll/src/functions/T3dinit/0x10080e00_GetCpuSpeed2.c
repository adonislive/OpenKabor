/* 0x10080e00 GetCpuSpeed2: measures the speed of the processor in kHz: how far its counter comes in a second of timeGetTime. Also writes it to
   the debugger. The DLL's own mistake, as in t3dInitializeLibrary 0x10080650: it gives too little on a processor faster than about
   4,280 MHz. */
#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include "Rdtsc.h"

int GetCpuSpeed2(void)
{
    char text[64];
    unsigned int first, last;
    unsigned int speed;
    int before, start;

    before = timeGetTime();
    start = timeGetTime();
    while (start - before <= 1)
        start = timeGetTime();
    first = 0;
    RDTSC_READ_LOW(first)
    while ((int)timeGetTime() - start <= 1002)
        ;
    last = 0;
    RDTSC_READ_LOW(last)
    speed = (last - first) / 1000;
    sprintf(text, "TimeGetTime-cpuSpeed: %d\n", speed);
    OutputDebugStringA(text);
    return speed;
}
