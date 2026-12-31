#include "EQPlayer.h"
// 0x004f3848 get_range_squared
extern "C" float get_range_squared(EQPlayer* playerA, EQPlayer* playerB)   // 0x004f3848
{
    float deltaX = playerA->Y - playerB->Y;
    float deltaY = playerA->X - playerB->X;
    float deltaZ = (playerA->Z - playerA->ModelHeightOffset) - (playerB->Z - playerB->ModelHeightOffset);
    return deltaZ * deltaZ + deltaY * deltaY + deltaX * deltaX;
}
