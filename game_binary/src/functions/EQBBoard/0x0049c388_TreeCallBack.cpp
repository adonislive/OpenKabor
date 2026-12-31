#include "CDisplay.h"
// 0x0049c388 TreeCallBack: SpriteCallBack filter C  (71B original)
// Identical to filter B except the call code is 8 instead of 6.

#include "EQGfx_Dx8.h"   // t3dSetActorUserData

extern "C" int __cdecl TreeCallBack(int* msgType, int unused, int actorPtr)   // 0x0049c388
{
    int m = *msgType;
    if (m != 0x3e) {
        if (m > 0x3f && m <= 0x41) return 1;
        return 0;
    }
    (g_pDisplay)->SetActorBoundingRadius(actorPtr, 1.0f, 0.0f);  // radius discarded ; 0x004b0486
    t3dSetActorUserData(actorPtr, 8);   // 0x007f9ad4
    return 1;
}
