#include <math.h>  // pow (the real C runtime header)
extern const double g_0x005e8618;   // 0x005e8618 .rdata 10.0 (pow base; const: the binary holds it in .rdata; shared with 0x004b7bfc, 0x004b961b, 0x00530fd3; defined once, after its last caller)
extern const double g_0x005e8df0;   // 0x005e8df0 .rdata 0.0005 (exponent multiplier; const; defined in SoundManager's data file)

// 0x0054e6ac MillibelsToPercent (Mac, PPC, a free function: Mac's in SoundManager.o, PPC's in this slot; our earlier name
// SoundManager_CalculateSoundVolume): 0 below -10000 millibels, 1 above 0, else 10 to the power millibels * 0.0005 (pow 0x005ca079)


float __cdecl MillibelsToPercent(int volume)   // 0x0054e6ac; float: eqgame loads its 0.0f / 1.0f as floats (and the link name carries it: M)
{
    if (volume < -10000)
        return 0.0f;   // 0x005e6f4c
    if (volume > 0)
        return 1.0f;   // 0x005e780c
    return pow(g_0x005e8618, (double)volume * g_0x005e8df0);  // 0x005ca079
}
