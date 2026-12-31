// 0x004b9eeb EQ_Character_generateRandomNumberInRange - real C++

extern "C" {

}
#include "EQMisc.h"

// removed (eqgame /O1): #pragma optimize("t", on)

int __cdecl EQ_Character_generateRandomNumberInRange(int maxVal)   // 0x004b9eeb
{
    int range = maxVal - 1;
    if (range <= 0)
        return 0;
    return RandNbr() % (range + 1);
}

#pragma optimize("", on)
