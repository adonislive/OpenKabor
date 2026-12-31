#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004fc259 /follow


#include "StringTable.h"



#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"


#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_follow
// 0x004fc259
void do_follow(EQPlayer*, char*)
{
    int zero = 0;
    char messageBuffer[256];

    if (g_pTarget != (EQPlayer*)zero && (char)g_pTarget->Type == (char)zero) {
        if (g_pTarget == g_pSelf) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_CANT_AUTO_FOLLOW_YOURSELF, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
            return;
        }
        if (g_pCharInfo->IsAGroupMember(g_pTarget->Name) != zero) { // 0x004ce9d6
            float spd = g_pSelf->ActorInfo->MovementSpeedModifier;
            if (spd < -1000.0f) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_CANNOT_MOVE_RIGHT_NOW_HOW, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
                return;
            }
            char standState = (char)g_pSelf->StandingState;
            if (standState == 0x66 || (char)g_pSelf->IsLinkDead != (char)zero) {
                g_pEverQuest->dsp_chat( // 0x005380fd
                    g_pStringTable->getString(STR_YOU_ARE_NOT_YOURSELF_RIGHT_NOW, (bool*)(zero))); // 0x007f9490; 0x00550efe
                return;
            }
            if (standState != 0x64) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_STAND_UP_FIRST, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
                return;
            }
            build_token_string_PARAM((char*)(messageBuffer), (int)(STR_YOU_WILL_NOW_AUTO_FOLLOW), (char*)(g_pEverQuest->stripName(g_pTarget->Name)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x00537e4b */;
            g_pEverQuest->dsp_chat(messageBuffer, 0x111, 1); // 0x00537f99
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_WARNING_DO_NOT_USE_AROUND_LAVA, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_ALSO_AUTO_FOLLOW_WORKS_BEST_IN, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe
            EQPMInfo* tactor = g_pTarget->ActorInfo;
            if (tactor != (EQPMInfo*)zero) {
                EQPlayer* mount = tactor->Mount;
                if (mount != (EQPlayer*)zero) {
                    g_pControlledPlayer->ActorInfo->Following = (EQPlayer*)((int)mount);
                    g_pSelf->ActorInfo->Following = (EQPlayer*)((int)g_pTarget);
                    return;
                }
            }
            g_pSelf->ActorInfo->Following = (EQPlayer*)((int)g_pTarget);
            return;
        }
    }
    g_pEverQuest->dsp_chat( // 0x00537f99
        g_pStringTable->getString(STR_YOU_MUST_FIRST_TARGET_A_GROUP, (bool*)(zero)), 0x111, 1); // 0x007f9490; 0x00550efe
}
#pragma optimize("", on)
