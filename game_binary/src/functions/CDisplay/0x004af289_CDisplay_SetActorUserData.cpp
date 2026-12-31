
// 0x004af289 CDisplay_SetActorUserData
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dSetActorUserData


// 0x004af289
void CDisplay::SetActorUserData(int actorId, int userData) {
    if (actorId)
        t3dSetActorUserData(actorId, userData);   // 0x007f9ad4
}
