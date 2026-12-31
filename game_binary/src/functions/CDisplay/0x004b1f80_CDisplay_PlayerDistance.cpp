
// 0x004b1f80 CDisplay_PlayerDistance

#include "CDisplay.h"
#include "EQPlayer.h"




// 0x004b1f80
float CDisplay::PlayerDistance(EQPlayer* sourceEntity, EQPlayer* targetEntity, float scaleFactor)
{
    if (!sourceEntity || !targetEntity)
        return (-1.0e+27f);   // 0x005e76f4
    return TrueDistance(
        sourceEntity->Y,
        sourceEntity->X,
        sourceEntity->Z,
        targetEntity->Y,
        targetEntity->X,
        targetEntity->Z,
        scaleFactor
    );
}
