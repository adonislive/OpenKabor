#include "Hardware.h"
#include <wchar.h>

// 0x1002f750 -- finds out the processor's maker, features and speed, when the DLL's screens start
void __cdecl initializeCpuInfo()
{
    if (checkCpuidSupport()) {
        cpuMaker = identifyCpuMaker();   // 0x1028cda4
        switch (cpuMaker) {   // 0x1028cda4
        default:
            bIntel = 0;   // 0x1028cdac
            bAMDK3D = 0;   // 0x1028cdb4
            cpuSpeed = measureCpuMhz();   // 0x1028cdbc
            break;
        case CPUMAKER_AMD:
            bIntel = 0;   // 0x1028cdac
            bAMDK3D = 0;   // 0x1028cdb4
            readAMDFeatures();
            wcscpy(cpuMakerText, cpuMakerTextAMD);   // 0x100595fc, 0x10059600
            cpuSpeed = measureCpuMhz();   // 0x1028cdbc
            break;
        case CPUMAKER_INTEL:
            bIntel = 1;   // 0x1028cdac
            bAMDK3D = 0;   // 0x1028cdb4
            readIntelFeatures();
            cpuSpeed = measureCpuMhz();   // 0x1028cdbc
            break;
        }
    }
}
