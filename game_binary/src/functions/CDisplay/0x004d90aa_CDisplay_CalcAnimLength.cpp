#include "EQPlayer.h"
#include "EQPMInfo.h"
class EQPlayer;
// 0x004d90aa CDisplay_CalcAnimLength
// Mac (__ZN8CDisplay14CalcAnimLengthEP8EQPlayeri) and PPC (CalcAnimLength__8CDisplayFP8EQPlayeri) name it as our code does. The
// file had no label line and was named DoParticleEffect, the name of DoParticleEffect 0x0052bee2.
// THE ECX PIN + PLAIN FORMAL.
// ecxpin reached SIZE MATCHED 124B / 50-of-50 instructions with ECX never written -- the member
// callee's implicit `this` occupies ECX from entry to the call for zero instructions.
#include "EQGfx_Dx8.h"   // t3dGetTrackDefaultUpdateInterval


#include "CDisplay.h"

int CDisplay::CalcAnimLength(EQPlayer* entityPtr, int animIndex)   // 0x004d90aa (Mac CalcAnimLength)
{
    unsigned char variant;
    int result;
    char* proto;

    if (entityPtr == 0 || (proto = (char*)entityPtr->ActorInfo->Prototype) == 0)
        return 0;

    variant = 0;
    int track = 0;
    int* entry = *(int**)(proto + 0x30 + animIndex * 4);
    if (entry != 0)
        track = entry[1];

    if (track == 0) {
        int fallbackId = GetAlternateTrackNumber(animIndex, entityPtr, &variant);
        entry = *(int**)(proto + 0x30 + fallbackId * 4);
        if (entry != 0)
            track = entry[variant * 0x91 + 1];
    }

    if (track != 0) {
        int animationFrameCount = t3dGetTrackDefaultUpdateInterval(track);   // 0x007f9a3c
        int effectDuration = _imp__t3dGetTrackNumFrames(track);   // 0x007f9a48
        result = effectDuration * animationFrameCount;
    } else {
        result = 0;
    }
    return result;
}
