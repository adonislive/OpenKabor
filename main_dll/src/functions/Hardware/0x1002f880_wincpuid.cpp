#include "Hardware.h"

// 0x1002f880 -- the processor's family: 0 for an 8086, else 2 (286), 3, 4, 5 and so on. CLONE_MASK is added when the processor isn't Intel's
unsigned short __cdecl wincpuid()
{
    unsigned short family;

    if (wincpuidsupport()) {
        family = check_IDProc();
    } else {
        clone_flag = check_clone();   // 0x1028cdc0
        family = check_8086();
        if (family != 0) {
            family = check_80286();
            if (family != 2) {
                family = check_80386();
                if (family != 3)
                    family = 4;
            }
        }
    }
    if (clone_flag)   // 0x1028cdc0
        family |= CLONE_MASK;
    return family;
}
