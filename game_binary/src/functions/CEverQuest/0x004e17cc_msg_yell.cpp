#include "EQPlayer.h"
#include "Packets.h"   // EntityId_Struct, message 0x41DA
// 0x004e17cc msg_yell  -- monster, 212 instrs, 20 branches

#include "CDisplay.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // get_bearing 0x004f3777


#pragma optimize("y", off)
extern "C" void __cdecl msg_yell(EntityId_Struct* msg)   // 0x004e17cc; message 0x41DA
{
    int zero = 0;
    EQPlayer* entityPtr;
    unsigned short entityIdValue = msg->entity_id;
    if (entityIdValue <= 0 || entityIdValue >= 5000) {
        entityPtr = 0;
    } else {
        entityPtr = g_EntityArray[entityIdValue];
    }
    if (entityPtr == 0) return;
    if (g_pSelf == 0) return;

    float targetBearing = get_bearing(g_pSelf->Y, g_pSelf->X, entityPtr->Y, entityPtr->X);
    g_pDisplay->TrueDistance(g_pSelf->Y, g_pSelf->X, g_pSelf->Z, entityPtr->Y, entityPtr->X, entityPtr->Z, 0.0f); // 0x004b1ed3
    float headingDiffResult;
    float headingDiff = g_pDisplay->HeadingDiff(g_pSelf->Heading, targetBearing, &headingDiffResult); // 0x004a2f3a

    int isLeftSide;
    if ((g_pSelf->Heading < targetBearing && headingDiffResult < 0.0f) ||   // 0x005e6f4c
        (targetBearing < g_pSelf->Heading && headingDiffResult > 0.0f)) {   // 0x005e6f4c
        isLeftSide = 1;
    } else {
        isLeftSide = 0;
    }

    int directionMessageId;
    if (headingDiff >= 0.0f && headingDiff <= 32.0f) { directionMessageId = 0x326b; goto emit; }   // 0x005e6f4c, 0x005e86f0
    if (headingDiff > 224.0f && headingDiff <= 256.0f) { directionMessageId = 0x326c; goto emit; }   // 0x005e84dc, 0x005e86e4
    if (isLeftSide) {
        if (headingDiff > 32.0f) {   // 0x005e86f0
            if (headingDiff > 96.0f) goto lab1942;   // 0x005e86ec
            directionMessageId = 0x326d; goto emit;
        } else {
            if (headingDiff > 96.0f) {} else goto lab1956;   // 0x005e86ec
        }
lab1942:
        if (headingDiff <= 160.0f) { directionMessageId = 0x326e; goto emit; }   // 0x005e86e8
        goto chk224a;
lab1956:
        if (headingDiff <= 160.0f) goto ret_fstp;   // 0x005e86e8
chk224a:
        if (headingDiff > 224.0f) return;   // 0x005e86e4
        directionMessageId = 0x326f;
    } else {
        if (headingDiff > 32.0f) {   // 0x005e86f0
            if (headingDiff > 96.0f) goto lab1995;   // 0x005e86ec
            directionMessageId = 0x3270; goto emit;
        } else {
            if (headingDiff > 96.0f) {} else goto lab19a9;   // 0x005e86ec
        }
lab1995:
        if (headingDiff <= 160.0f) { directionMessageId = 0x3271; goto emit; }   // 0x005e86e8
        goto chk224b;
lab19a9:
        if (headingDiff <= 160.0f) goto ret_fstp;   // 0x005e86e8
chk224b:
        if (headingDiff > 224.0f) return;   // 0x005e86e4
        directionMessageId = 0x3272;
    }
emit:
    {
        char messageBuffer[256];
        build_token_string_PARAM((char*)(messageBuffer), directionMessageId, (char*)(g_pEverQuest->trimName(entityPtr->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)); // 0x00537d39
        g_pEverQuest->dsp_chat(messageBuffer, 0x11a, 1); // 0x00537f99
    }
    return;
ret_fstp:
    return;
}
#pragma optimize("", on)
