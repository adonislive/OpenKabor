#include "CDisplay.h"
extern const float g_0x005e7814;   // 0x005e7814 .rdata 80.0f (radius threshold; const: the binary holds it in .rdata; shared with 0x0049bf8c, 0x0049c251; defined in EQBBoard_data.cpp)
// 0x0049c2ed SpriteCallBack2: SpriteCallBack filter A  (84B original)
// Family: A=0x0049c2ed, B=0x0049c341, C=0x0049c388. A branches radius vs threshold (push 4/7).

#include "EQGfx_Dx8.h"   // t3dSetActorUserData

extern "C" int __cdecl SpriteCallBack2(int* msgType, int unused, int actorPtr)   // 0x0049c2ed
{
    int m = *msgType;
    if (m != 0x3e) {
        if (m > 0x3f && m <= 0x41) return 1;
        return 0;
    }
    float radius = (g_pDisplay)->SetActorBoundingRadius(actorPtr, 1.0f, 0.0f); // 0x004b0486
    if (radius > g_0x005e7814)
        t3dSetActorUserData(actorPtr, 4);   // 0x007f9ad4
    else
        t3dSetActorUserData(actorPtr, 7);   // 0x007f9ad4
    return 1;
}
