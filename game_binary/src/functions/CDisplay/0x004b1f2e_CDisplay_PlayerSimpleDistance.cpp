
// 0x004b1f2e CDisplay_PlayerSimpleDistance

#include "CDisplay.h"
#include "EQPlayer.h"




// 0x004b1f2e
float CDisplay::PlayerSimpleDistance(EQPlayer* sourceEntity, EQPlayer* targetEntity, float scaleFactor)
{
    if (!sourceEntity || !targetEntity)
        return (-1.0e+27f);   // 0x005e76f4
    return SimpleDistance(
        sourceEntity->Y,
        sourceEntity->X,
        sourceEntity->Z,
        targetEntity->Y,
        targetEntity->X,
        targetEntity->Z,
        scaleFactor
    );
}
