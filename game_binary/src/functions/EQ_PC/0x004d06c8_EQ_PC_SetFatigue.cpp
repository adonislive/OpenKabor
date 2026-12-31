
// 0x004d06c8 EQ_PC_SetFatigue
#include "EQ_PC.h"
// 0x004d06c8
void EQ_PC::SetFatigue(int fatigueValue)
{
    if (fatigueValue > 100) {
        Fatigue = 100;
    } else if (fatigueValue < 0) {
        Fatigue = 0;
    } else {
        Fatigue = (char)fatigueValue;
    }
}
