#include "CDisplay.h"
#include <string.h>  // _strnicmp (the real C runtime header)
extern const float g_0x005e7814;   // 0x005e7814 .rdata 80.0f (const: the binary holds it in .rdata; shared with 0x0049bf8c, 0x0049c2ed; defined in EQBBoard_data.cpp)

// 0x0049c251 SpriteCallBack = 4 functions

#include "EQGfx_Dx8.h"   // t3dSetActorUserData

// Function 1: 0x0049c251 (156B) - full SpriteCallBack
extern "C" int __cdecl SpriteCallBack(int *messageType, int unused, int actorPtr) {   // 0x0049c251
    int msgType = *messageType;
    if (msgType != 0x3e) {
        if (msgType > 0x3f && msgType <= 0x41) return 1;
        return 0;
    }
    float radius = (g_pDisplay)->SetActorBoundingRadius(actorPtr, 1.0f, 0.0f); // 0x004b0486
    if (_strnicmp(*(char**)(*(int*)(actorPtr + 0x64) + 8), "LADDER", 6) == 0) {  // 0x005d6660; 0x0060231c
        t3dSetActorUserData(actorPtr, 6);   // 0x007f9ad4
    } else if (_strnicmp(*(char**)(*(int*)(actorPtr + 0x64) + 8), "ISLANDPALM", 10) == 0) {  // 0x005d6660; 0x00602310
        t3dSetActorUserData(actorPtr, 8);   // 0x007f9ad4
    } else if (radius > g_0x005e7814) {
        t3dSetActorUserData(actorPtr, 4);   // 0x007f9ad4
    } else {
        t3dSetActorUserData(actorPtr, 7);   // 0x007f9ad4
    }
    return 1;
}
