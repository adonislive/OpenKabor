// 0x0052169e EQSwitch::RepopFrequency (Mac, PPC, MMOBUGS EQClasses.h:5808; our earlier name GetSwitchStateChangeTime):
// the ms before the switch returns to DefaultState
// Source shape: do{...}while(0) is a zero-cost region (an `if` guard costs 7 bytes for its test): the switch's
// fall-out leaves the do-body, so [20000][done] is the fall-out of the region, not of the switch.

#include "EQSwitch.h"

unsigned int EQSwitch::RepopFrequency()   // 0x0052169e
{
    short param;
    unsigned int stateChangeTime;
    short switchParam;

    while (1) {
        switch (SwitchType) {
        case 0:
        case 5:
            stateChangeTime = 10000;
            goto done;
        case 0x28:
        case 0x2d:
        case 0x32:
            switchParam = Param;
            if (switchParam > 0) {
                stateChangeTime = (unsigned int)switchParam;
                if (switchParam == 0x7d01)
                    stateChangeTime = 1800000;
                goto done;
            }
            break;
        case 0x35:
            stateChangeTime = (unsigned int)(HasCombo == 0);
            goto done;
        case 0x39:
        case 0x3a:
        case 0x8c:
            stateChangeTime = 2000;
            goto done;
        case 0x3b:
            if (Param > 0xaa) {
                stateChangeTime = 0;
                goto done;
            }
            break;
        case 0x69:
        case 0x6a:
        case 0x6b:
            stateChangeTime = 0;
            goto done;
        case 0x73:
            stateChangeTime = 1;
            goto done;
        case 0x78:
        case 0x7d:
        case 0x87:
        case 0x92:
            stateChangeTime = 3000;
            goto done;
        case 0x98:
            stateChangeTime = 3000;
            goto done;
        case 0x82:
            stateChangeTime = 800;
            goto done;
        case 0x23:
        case 0x74:
        case 0x91:
        case 0x97:
            stateChangeTime = 6000;
            goto done;
        case 0x96:
            stateChangeTime = 4000;
            goto done;
        }
        break;
    }
    stateChangeTime = 20000;
done:
    param = Param;
    if (param == -2 || param == -3)
        stateChangeTime = 0;
    return stateChangeTime;
}
