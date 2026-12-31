
// 0x00521d6f EQSwitch_SwitchIsNotUsable (Mac, MMOBUGS EQClasses.h:5805; PPC has no function there; our earlier name
// GetSwitchDamage2): 1 for a trap (GetSwitchDamage 0x005217ba not 0) when the value passed is below 1 or is 0xFE
#include "EQSwitch.h"
unsigned char EQSwitch::SwitchIsNotUsable(short p)   // 0x00521d6f
{
    if(!(short)GetSwitchDamage()) return 0;   // 0x005217ba
    unsigned char ret = 1;
    if(p >= 1 && p != (short)0xFE) ret = 0;
    return ret;
}
