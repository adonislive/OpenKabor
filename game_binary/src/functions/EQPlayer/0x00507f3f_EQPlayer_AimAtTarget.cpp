extern const float g_0x005e8d4c;   // 0x005e8d4c .rdata 1e-05f (const: the binary holds it in .rdata; defined in EQPlayer_data.cpp)
extern const float g_0x005e8d50;   // 0x005e8d50 .rdata 64.0f (const; defined in EQPlayer_data.cpp)
#include "EQGfx_Dx8.h"   // t3dAngleArcTangentFloat

// 0x00507f3f EQPlayer_AimAtTarget

#include "CDisplay.h"


#include "EQPlayer.h"
#include "EQMissile.h"
#include "EQMisc.h"   // get_bearing 0x004f3777

#pragma optimize("y", off)
// On purpose, the void* parameter (a missile to aim as well, or 0; Mac and MMOBUGS EQMissile*): EQPlayer.h declares it so;
// naming EQMissile there (struct EQMissile* in the declaration) moved 6350 bytes across 740 recompiled objects (0 of 4),
// and a forward declaration struct EQMissile; did the same (MainThread 0x005589d1's
// pinned scope table renumbered, .rdata 0x10 lower).
int EQPlayer::AimAtTarget(EQPlayer* targetEntity, void* missile)   // 0x00507f3f
{
    float targetHeading = 0.0f;
    int aimCount = 0;
    float pitchResult = 0.0f;
    float sourceHeight;
    float targetHeight;

    if (Type == 0 && targetEntity != 0 && targetEntity != this)
    {
        { float mh = ModelHeightOffset; sourceHeight = mh * 0.5f + Z; }   // 0x005e60ec
        { float mh = targetEntity->ModelHeightOffset; targetHeight = mh * 0.5f + targetEntity->Z; }   // 0x005e60ec

        float adjY = targetEntity->MovementSpeedY;
        adjY += adjY;
        { float t = targetEntity->Y; adjY += t; }
        float adjX = targetEntity->MovementSpeedX;
        adjX += adjX;
        { float t = targetEntity->X; adjX += t; }
        float calcBearing = get_bearing(Y, X, adjY, adjX);

        float savedHeading = Heading;
        float diff;

        if (calcBearing == savedHeading) {
            goto heading_match;
        }

        if (calcBearing > savedHeading) {
            diff = calcBearing - savedHeading;
            if (diff > 256.0f) {   // 0x005e84dc
                diff = 512.0f - calcBearing + savedHeading;   // 0x005e84f8
            }
        } else {
            if (savedHeading <= calcBearing) {
                goto heading_match;
            }
            diff = savedHeading - calcBearing;
            if (diff > 256.0f) {   // 0x005e84dc
                diff = 512.0f - savedHeading + calcBearing;   // 0x005e84f8
            }
        }

        if (diff < g_0x005e8d50) {
            goto heading_close;
        }
        goto heading_done;

    heading_match:
    heading_close:
        targetHeading = calcBearing;
        aimCount = 1;

    heading_done:
        {
            int temp = (int)&pitchResult - (int)&pitchResult;

            float dist = g_pDisplay->PlayerDistance(targetEntity, this, 0.0f);

            if (dist < g_0x005e8d4c) {
                dist = g_0x005e8d4c;
            }

            float heightDiff = sourceHeight - targetHeight;
            float absHeightDiff;
            if (heightDiff < 0.0f) {   // 0x005e6f4c
                absHeightDiff = -heightDiff;
            } else {
                absHeightDiff = heightDiff;
            }

            float angle = t3dAngleArcTangentFloat(dist, absHeightDiff, (float*)&temp);   // 0x007f9890
            angle = 128.0f - angle;   // 0x005e8500

            if (angle < 0.0f) {   // 0x005e6f4c
                angle = -angle;
            }
            if (sourceHeight > targetHeight) {
                angle = -angle;
            }

            float pp[2];
            pp[0] = angle;
            pp[0] += 128.0f;   // 0x005e8500
            pp[1] = Pitch;
            pp[1] += 128.0f;   // 0x005e8500
            float pitchDiff = pp[0] - pp[1];
            float absPitchDiff;

            if (pitchDiff < 0.0f) {   // 0x005e6f4c
                absPitchDiff = -pitchDiff;
            } else {
                absPitchDiff = pitchDiff;
            }
            if (absPitchDiff < g_0x005e8d50) {
                aimCount++;
            } else {
                angle = pitchResult;
            }

            if (aimCount == 2) {
                if (missile != 0) {
                    ((EQMissile*)missile)->Pitch = angle;
                    ((EQMissile*)missile)->ViewActorPitch = angle;
                    ((EQMissile*)missile)->Heading = targetHeading;
                }
                Pitch = angle;
                Heading = targetHeading;
            }
        }
        return aimCount;
    }

    return 0;
}
#pragma optimize("y", on)
