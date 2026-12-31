// COMPILE_FLAGS: /O2
// Hardware: the zero-filled variables from 0x1028cda4 to 0x1028cdc8. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "Hardware.h"

#pragma bss_seg(".datz$1028cda4")
int cpuMaker;                           // 0x1028cda4 (our name): the processor's maker, a CPUMAKER_ word
#pragma bss_seg(".datz$1028cda8")
int bMMX;                               // 0x1028cda8 (our name): 1 with MMX (feature bit 23); nothing reads it
#pragma bss_seg(".datz$1028cdac")
int bIntel;                             // 0x1028cdac (our name): 1 for an Intel processor; nothing reads it
#pragma bss_seg(".datz$1028cdb0")
int bCMOV;                              // 0x1028cdb0 (our name): 1 with conditional moves (feature bit 15); nothing reads it
#pragma bss_seg(".datz$1028cdb4")
int bAMDK3D;                            // 0x1028cdb4 (our name): 1 for an AMD processor with 3DNow!; nothing reads it
#pragma bss_seg(".datz$1028cdb8")
int hasCpuid;                           // 0x1028cdb8 (our name): not 0 when the processor has cpuid
#pragma bss_seg(".datz$1028cdbc")
int cpuSpeed;                           // 0x1028cdbc (our name): the processor's speed in MHz
#pragma bss_seg(".datz$1028cdc0")
int clone_flag;                         // 0x1028cdc0 (Intel's name): 1 when the processor isn't Intel's
#pragma bss_seg(".datz$1028cdc4")
int graphicsCardZero;                   // 0x1028cdc4 (our name): always 0; goes into the report for each display adapter
#pragma bss_seg(".datz$1028cdc8")
int graphicsCardCount;                  // 0x1028cdc8 (our name): how many display adapters there are
#pragma bss_seg()
