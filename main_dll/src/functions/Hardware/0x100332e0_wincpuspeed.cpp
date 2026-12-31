#include "Hardware.h"
#include <string.h>

// 0x100332e0 -- the processor's speed. With a cycle counter in the processor it compares that with Windows' counter when clocks is 0, and with the
// clock chip when clocks is below 0 or over MAXCLOCKS. Without one, or with clocks from 1 to MAXCLOCKS, it times bsf instructions, each of which
// takes clocks cycles (0 or less: as processor_cycles says). The DLL only passes 0. All fields are 0 when the maker isn't Intel, so an AMD processor
// has 0 MHz in the report. Mistake of the DLL: a Pentium 4 is family 15, for which it reads past the end of processor_cycles; no harm, because that
// processor has a cycle counter and the value isn't used
FREQ_INFO __cdecl wincpuspeed(int clocks)
{
    unsigned int cycles;
    unsigned short family = wincpuid();
    unsigned int features = wincpufeatures();
    int given = 0;
    FREQ_INFO speed;

    memset(&speed, 0, sizeof(speed));
    if (family & CLONE_MASK)
        return speed;
    if (clocks <= 0) {
        cycles = ITERATIONS * processor_cycles[family];   // 0x10059778
    } else if (clocks <= MAXCLOCKS) {
        cycles = ITERATIONS * clocks;
        given = 1;
    }
    if ((features & 0x10) && !given) {     // bit 4: the cycle counter
        if (clocks == 0)
            return GetRDTSCCpuSpeed();
        else
            return GetCmosCpuSpeed();
    } else if (family >= 3) {
        return GetBSFCpuSpeed(cycles);
    }
    return speed;
}
