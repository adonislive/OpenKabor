#include "EQSwitch.h"

// 0x005215cd EQSwitch::RepopSwitch (Mac, PPC, MMOBUGS EQClasses.h:5813; our earlier name ToggleDoorState): unsolves the
// combination and starts the switch back toward DefaultState (types 0x28 and 0x2D go through UseSwitch)

void EQSwitch::RepopSwitch()   // 0x005215cd
{
    Combo[0] = 1 - ComboTarget[0];   // unsolves the combination
    unsigned char a = DefaultState;
    if (State == a) return;

    unsigned char dt = SwitchType;
    if (dt == 0x28 || dt == 0x2d) {
        UseSwitch(0, 0, 0xff); // 0x00521d91
        return;
    }

    if (a == 0) {
        State = 3;
    } else if (a == 1) {
        State = 2;
    } else {
        State = a;
    }
}
