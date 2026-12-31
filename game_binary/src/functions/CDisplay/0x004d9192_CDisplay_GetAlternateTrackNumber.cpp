#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
extern int g_0x007b9644; // best guess: CastingRelated_Particle__
// 0x004d9192 CDisplay_GetAlternateTrackNumber
// Mac (__ZN8CDisplay23GetAlternateTrackNumberEiP8EQPlayerPh) and PPC (GetAlternateTrackNumber__8CDisplayFiP8EQPlayerPUc) name it
// as our code does; the file name and the label were ours, getFallbackAnimationId.
// a CDisplay member (its callers pass this in ECX), RET 0xc (3 stack params)
// EBX=entityPtr, ESI=animVariantPtr, EDI=requestedAnimId

#include "EQPlayer.h"

int CDisplay::GetAlternateTrackNumber(int requestedAnimId, EQPlayer* entityPtr, unsigned char* animVariantPtr)   // 0x004d9192 (Mac GetAlternateTrackNumber)
{
    int result;
    unsigned char variantResult = GetAlternateAnimVariation(requestedAnimId, entityPtr, *animVariantPtr);   // 0x004d9126
    if (variantResult != *animVariantPtr) {
        *animVariantPtr = variantResult;
        result = requestedAnimId;
        goto exit;
    }
    switch (requestedAnimId) {
    case 0x25:
        if (entityPtr != 0 && (entityPtr->Race == RACE_SHIP || entityPtr->Race == RACE_WOLF)) { result = 0x12; goto exit; }
        result = 0x11; goto exit;
    case 1: case 2: case 3: case 4:
    case 6: case 7: case 8: case 9:
        result = 5; goto exit;
    case 0xa: result = 0x25; goto exit;
    case 0xb: result = 1; goto exit;
    case 0xc: case 0xe: case 0xf: result = 0xd; goto exit;
    case 0xd: result = 0xc; goto exit;
    case 0x12: result = 0x11; goto exit;
    case 0x15: result = 0x25; goto exit;
    case 0x19: result = 0x25; goto exit;
    case 0x1a: result = 0x20; goto exit;
    case 0x27: result = 0x28; goto exit;
    case 0x2a: case 0x2c: result = 0x2b; goto exit;
    case 0x48: result = 0x1a; goto exit;
    case 0x4b: result = 0x11; goto exit;
    case 0x4e: result = 0x4a; goto exit;
    case 0x11: case 0x4c: result = 0x12; goto exit;
    }
    if (g_0x007b9644 == 1 && requestedAnimId != 0x2b) {
        result = 0x2b;
        goto exit;
    }
    result = 0x20;
exit:
    return result;
}
