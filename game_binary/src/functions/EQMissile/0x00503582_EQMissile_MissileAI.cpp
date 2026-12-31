#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMissile.h"
// 0x00503582 EQMissile::MissileAI

extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
// g_0x005e7974: read by its address (data placement: the literal at 0x005e7974)
extern "C" int  g_0x005e8d3c;   // 350.0f

#include "EQGfx_Dx8.h"   // t3dAngleArcTangentFloat

#include "CDisplay.h"
#include "EQMisc.h"   // get_bearing 0x004f3777
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).

void EQMissile::MissileAI()
{
    int v;
    float targetHeight, heightDiff, absHeightDiffSign, pitchDiffSign;
    float absHeightDiff;
    float step;

    if (passed_solo != 0) {
        ActorInfo->Following = g_pTarget;
    }

    EQPMInfo* actorInfo = ActorInfo;
    if (actorInfo != 0 && MovementSpeed != 0.0f &&   // 0x005e6f4c
        actorInfo->Following != 0 &&
        (char)actorInfo->Following->StandingState != 0x78) {

    if ((short)ActorInfo->Following->SpawnId == (short)ShooterId && passed_solo == 0) {
        actorInfo->Following = 0;
        return;
    }

    if (ActorInfo->FollowDistance < 60.0f) {   // 0x005e7810
        if (ActorInfo->FollowDistance < 2.0f &&   // 0x005e84e0
            ActorInfo->Following->ActorInfo != 0) {
            HitActor((T3D_tagACTORINSTANCE*)ActorInfo->Following->ActorInfo->ActorInstance, 0);
            ActorInfo->MissileFinished = 1;
            return;
        }
        v = 0;
    } else {
        if (ActorInfo->FollowDistance < 150.0f) {   // 0x005e8c80
            v = 0x7d;
        } else if (ActorInfo->FollowDistance < 250.0f) {   // 0x005e8cac
            v = 0xfa;
        } else {
            v = 500;
            if (ActorInfo->FollowDistance >= *(float*)&g_0x005e8d3c)
                v = 1000;
        }
    }

    int timer = g_pDisplay->GameTimeMs;
    if ((unsigned int)(timer - ActorInfo->LastAimTime) > (unsigned int)v) {
        { float mh = ActorInfo->Following->ModelHeightOffset;
          targetHeight = mh * 0.5f   // 0x005e60ec
                       + ActorInfo->Following->Z; }
        heightDiff = targetHeight - Z;
        absHeightDiff = heightDiff;
        if (heightDiff < 0.0f) absHeightDiff = -heightDiff;   // 0x005e6f4c
        ActorInfo->LastAimTime = timer;

        EQPlayer* ent = ActorInfo->Following;
        ActorInfo->FollowHeading =
            get_bearing(Y, X,
                         ent->Y, ent->X);

        ent = ActorInfo->Following;
        ActorInfo->FollowDistance =
            g_pDisplay->TrueDistance(Y, X, // 0x004b1ed3
                         Z, ent->Y,
                         ent->X, targetHeight, 0.0f);

        if (absHeightDiff > 0.5f) {   // 0x005e60ec
            *(int*)&targetHeight = 0;
            ActorInfo->FollowPitch = 128.0f -   // 0x005e8500
                t3dAngleArcTangentFloat(ActorInfo->FollowDistance,   // 0x007f9890
                             absHeightDiff, &targetHeight);
            if (heightDiff < 0.0f) {   // 0x005e6f4c
                float* p = &ActorInfo->FollowPitch;
                *p = -*p;
            }
        } else {
            ActorInfo->FollowPitch = 0.0f;
        }
    }

    if (ActorInfo->FollowDistance < 32.0f) {   // 0x005e86f0
        Heading = ActorInfo->FollowHeading;
        Pitch = ActorInfo->FollowPitch;
        return;
    } else {
        float step16;
        *(int*)&step16 = 0x41800000;
        absHeightDiff = g_pDisplay->HeadingDiff(Heading, // 0x004a2f3a
                            ActorInfo->FollowHeading, &absHeightDiffSign);
        targetHeight = g_pDisplay->HeadingDiff(Pitch, // 0x004a2f3a
                            ActorInfo->FollowPitch, &pitchDiffSign);

        if (absHeightDiff < 1.0f) {   // 0x005e780c
            Heading = ActorInfo->FollowHeading;
        } else {
            if (absHeightDiff < 16.0f) {   // 0x005e7974
                step = absHeightDiff;
            } else {
                step = step16;
            }
            if ((Heading < ActorInfo->FollowHeading &&
                 absHeightDiffSign < 0.0f) ||
                (ActorInfo->FollowHeading < Heading &&
                 absHeightDiffSign > 0.0f)) {
                Heading = Heading - step;
            } else {
                Heading = step + Heading;
            }
            Heading = g_pDisplay->FixHeading(Heading); // 0x004a2eed
        }

        if (targetHeight < 1.0f) {   // 0x005e780c
            Pitch = ActorInfo->FollowPitch;
        } else {
            float k16 = *(float*)0x005e7974;
            if (targetHeight < k16) return;
            if (pitchDiffSign < 0.0f ||
                ActorInfo->FollowPitch < Pitch) {
                Pitch = Pitch - k16;
            } else {
                Pitch = (float)(Pitch) + k16;   // on purpose, the (float): without it the function's size changes (0 of 4)
            }
            Pitch = g_pDisplay->FixHeading(Pitch); // 0x004a2eed
            return;
        }
    }
    }
}
