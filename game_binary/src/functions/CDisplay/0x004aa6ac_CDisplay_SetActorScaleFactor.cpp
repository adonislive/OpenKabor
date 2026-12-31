#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetActorScaleFactor

// 0x004aa6ac CDisplay_SetActorScaleFactor

// 0x004aa6ac
void CDisplay::SetActorScaleFactor(int actorId, float scale, unsigned char flags) {
    if (actorId)
        t3dSetActorScaleFactor(actorId, scale, (int)flags);   // 0x007f9ac8
}
