#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
extern "C" unsigned char g_0x0079856c[];   // container of the data around 0x0079856c
// 0x00507b08 EQPlayer_FollowPlayerAI
#pragma optimize("y", off)

extern int g_0x00798600;


int __cdecl CastRay(EQPlayer* sourceEntity, float targetY, float targetX, float targetZ);   // definer's C++ declaration; 0x004f20db

#include "CEverQuest.h"


#include "CDisplay.h"
#include "EQMisc.h"   // get_bearing 0x004f3777
#include "EQPMInfo.h"
void EQPlayer::FollowPlayerAI()   // 0x00507b08
{
    int zero = 0;
    EQPMInfo* actor = ActorInfo;
    if (actor == (EQPMInfo*)zero)
        return;
    EQPlayer* target = actor->Following;
    if (target == (EQPlayer*)zero)
        return;

    char buffer[256];

    if (target->StandingState == 0x78) {
        build_token_string_PARAM((char*)(buffer), (int)(STR_IS_DEAD_CANCELLING_AUTO_FOLLOW), target->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        TurnOffAutoFollow(); // 0x00507e0a
        return;
    }

    float dist = g_pDisplay->TrueDistance(Y, X, Z, // 0x004b1ed3
        target->Y, target->X, target->Z, 0.0f);

    ActorInfo->FollowDistance = dist;

    EQPMInfo* actorReload = ActorInfo;
    if (actorReload->FollowDistance > 200.0f) {   // 0x005e8538
        EQPlayer* self = g_pControlledPlayer;
        int selfActor;
        int followEnt;
        char* namePtr;
        if (g_pSelf != self && (selfActor = (int)(self)->ActorInfo) != zero
            && (followEnt = (int)((EQPMInfo*)selfActor)->Following) != zero) {
            namePtr = ((EQPlayer*)followEnt)->Name;
            build_token_string_PARAM((char*)(buffer), (int)(STR_IS_TOO_FAR_AWAY_CANCELLING_AUTO), (char*)(g_pEverQuest->stripName(namePtr)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537e4b */;
        } else {
            build_token_string_PARAM((char*)(buffer), (int)(STR_IS_TOO_FAR_AWAY_CANCELLING_AUTO), (char*)(g_pEverQuest->stripName((char*)(int)(actorReload)->Following + 1)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537e4b */;
        }
        g_pEverQuest->dsp_chat(buffer); // 0x005380fd
        TurnOffAutoFollow(); // 0x00507e0a
        return;
    }

    EQPlayer* followEnt2 = actorReload->Following;
    float targetHeight = followEnt2->ModelHeightOffset + ModelHeightOffset;
    float bearing = get_bearing(Y, X, followEnt2->Y, followEnt2->X);
    ActorInfo->FollowHeading = bearing;

    int rayResult = CastRay(ActorInfo->Following, Y, X, Z);   // 0x004f20db
    if (rayResult != zero) {
        EQPMInfo* act2 = ActorInfo;
        if (act2->FollowDistance < 20.0f) {   // 0x005e3840
            Heading = act2->FollowHeading;
        } else {
            struct { float turnRate; float dir; } hd;
            hd.turnRate = 4.0f;
            float headDiff = g_pDisplay->HeadingDiff(Heading, act2->FollowHeading, &hd.dir); // 0x004a2f3a
            float headDiffDir = hd.dir;

            if (headDiff < 1.0f) {   // 0x005e780c
                Heading = ActorInfo->FollowHeading;
            } else {
                if (headDiff >= 4.0f) {   // 0x005e44d8
                    if (headDiff > 128.0f) {   // 0x005e8500
                        headDiff = 9.0f;   // 0x005e8580
                    } else {
                        headDiff = hd.turnRate;
                    }
                }

                actor = ActorInfo;
                if ((Heading < actor->FollowHeading && headDiffDir < 0.0f)   // 0x005e6f4c
                    || (actor->FollowHeading < Heading && headDiffDir > 0.0f)) {   // 0x005e6f4c
                    Heading = Heading - headDiff;
                } else {
                    Heading = headDiff + Heading;
                }

                Heading = g_pDisplay->FixHeading(Heading); // 0x004a2eed
            }
        }
    }
    actor = ActorInfo;

    float lim1 = targetHeight + 15.0f;
    if (actor->FollowDistance < lim1) {
        g_0x00798600 = zero;
        MovementSpeed = 0.0f;
        return;
    }

    float lim2 = targetHeight + 30.0f;
    if (actor->FollowDistance < lim2) {
        EQPlayer* followEnt3 = actor->Following;
        if (MovementSpeed > followEnt3->MovementSpeed || MovementSpeed == 0.0f) {   // 0x005e6f4c
            g_0x00798600 = 1;
            g_RunMode = 0;   // 0x0079856d
            return;
        }
    }

    g_0x00798600 = 1;
    g_RunMode = 1;   // 0x0079856d
}

#pragma optimize("y", on)
