#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock

// 0x00507e0a EQPlayer_TurnOffAutoFollow
#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"

void EQPlayer::TurnOffAutoFollow()   // 0x00507e0a
{
    char buffer[256];
    EQPMInfo* actor = ActorInfo;
    if (!actor)
        return;
    EQPlayer* controlled = g_pControlledPlayer;   // ControlledPlayer
    if (!controlled)
        return;
    EQPMInfo* ctrlActor = controlled->ActorInfo;
    if (!ctrlActor || !(int)(ctrlActor)->Following) {
        if (!(int)(actor)->Following)
            return;
    }
    g_0x00798600 = 0;
    g_RunMode = 1;   // 0x0079856d
    MovementSpeed = 0.0f;

    controlled = g_pControlledPlayer;
    if (g_pSelf != controlled) {   // LocalPlayer
        ctrlActor = controlled->ActorInfo;
        if (ctrlActor) {
            if ((int)(ctrlActor)->Rider) {
                EQPlayer* follow = (ctrlActor)->Following;
                if (follow) {
                    build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_ARE_NO_LONGER_AUTO_FOLLOWING), (char*)(g_pEverQuest->stripName(follow->Name)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00537e4b
                    g_pEverQuest->dsp_chat(buffer); // 0x005380fd
                    g_pControlledPlayer->ActorInfo->Following = (EQPlayer*)(0);
                    g_pSelf->ActorInfo->Following = (EQPlayer*)(0);
                    return;
                }
            }
        }
    }
    {
        EQPlayer* follow = ActorInfo->Following;
        build_token_string_PARAM((char*)(buffer), (int)(STR_YOU_ARE_NO_LONGER_AUTO_FOLLOWING), (char*)(g_pEverQuest->stripName(follow->Name)), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00537e4b
        g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        ActorInfo->Following = (EQPlayer*)(0);
    }
}
