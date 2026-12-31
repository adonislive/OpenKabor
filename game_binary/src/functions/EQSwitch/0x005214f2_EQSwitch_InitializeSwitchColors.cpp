
// 0x005214f2 EQSwitch_InitializeSwitchColors (the label is an old one: it resets the combination arrays)
#include "EQSwitch.h"
void EQSwitch::InitializeSwitchColors()   // 0x005214f2
{
    int i = 0;
    do {
        LinkedCombo[i] |= (char)0xFF;
        Combo[i] &= 0;
        ComboTarget[i] &= 0;
        LinkedIds[i] |= 0xFF;
        i++;
    } while (i < 5);
    Unknown5C &= 0;
    ComboTarget[0] = 1;
}
