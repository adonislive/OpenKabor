#include "Hardware.h"

// 0x1002f7e0 -- the processor's speed as a line of the list REGTEXT_CPU_SPEED, 0 (Don't Know) to 8 (400, also for more)
int __cdecl getCpuSpeedChoice()
{
    if (cpuSpeed < 100)   // 0x1028cdbc
        return 0;
    if (cpuSpeed < 150)   // 0x1028cdbc
        return 1;
    if (cpuSpeed < 190)   // 0x1028cdbc
        return 2;
    if (cpuSpeed < 220)   // 0x1028cdbc
        return 3;
    if (cpuSpeed < 250)   // 0x1028cdbc
        return 4;
    if (cpuSpeed < 290)   // 0x1028cdbc
        return 5;
    if (cpuSpeed < 320)   // 0x1028cdbc
        return 6;
    if (cpuSpeed < 390)   // 0x1028cdbc
        return 7;
    return 8;
}
