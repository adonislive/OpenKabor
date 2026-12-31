// 0x005217ba EQSwitch_GetSwitchDamage - single switch, all cases (the damage a trap type does; 0 for the others)

#include "EQSwitch.h"
int EQSwitch::GetSwitchDamage()   // 0x005217ba
{
    int result = 0;
    switch (SwitchType) {
        case 0x73: case 0x74: result = 4; break;
        case 0x78: case 0x7d: result = 30; break;
        case 0x82: case 0x87: result = 4; break;
        case 0x8c: result = 10; break;
        case 0x91: result = 10; break;
        case 0x92: result = 50; break;
        case 0x96: result = 10; break;
        case 0x97: result = 10; break;
        case 0x98: result = 50; break;
    }
    return result;
}
