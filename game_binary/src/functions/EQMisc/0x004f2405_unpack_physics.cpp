#include "EQPlayer.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPMInfo.h"
#include "EQMisc.h"   // physicsinfo, netphysicsinfo
extern const float g_0x005e5ba0;   // 0.1f at 0x005e5ba0 (data placement: eqgame reads this one; the literal is 0x005e6204)
// 0x004f2405 unpack_physics __cdecl (Mac: unpack_physics(_physicsinfo*, netphysicsinfo*, EQPlayer*)): unpacks a position message's
// netphysicsinfo into a spawn's position and motion


int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10


void __cdecl unpack_physics(physicsinfo* pi, netphysicsinfo* np, EQPlayer* entityPtr)   // 0x004f2405
   // pi: every caller passes entityPtr's Y, the first of its physicsinfo fields (EQPlayer +0x48 .. +0x77)
{
    float originalZPosition = pi->z;
    pi->rate_h = (float)(int)(signed char)np->rate_h;
    pi->h = (float)np->h
                    + (float)np->h;

    if (entityPtr->Type == 0 && entityPtr->ActorInfo != 0
        && (int)entityPtr->ActorInfo->AttachedEntity != 0 && np->accel == 0) {
        pi->accel = 0.0f;
        return;
    }

    float newZPosition;
    if (entityPtr->LevitationState != 2) {
        newZPosition = (float)(int)np->z * g_0x005e5ba0;
    } else {
        newZPosition = (float)(int)np->z * g_0x005e5ba0;
        float zPositionDelta = newZPosition - pi->z;
        float absDelta = (zPositionDelta < 0.0f) ? -zPositionDelta : zPositionDelta;
        if (absDelta <= 5.0f) goto LAB_24ad;
    }
    pi->z = newZPosition;
LAB_24ad:
    pi->x = (float)(int)np->x;
    pi->y = (float)(int)np->y;
    pi->accel = (float)(int)np->accel * g_0x005e5ba0;

    unsigned int packed = np->velocities;
    int a = packed & 0x7ff;
    int c = (packed >> 0xb) & 0x7ff;
    int b = packed >> 0x16;
    if ((a & 0x400) != 0)   a |= 0xfffff800;
    if ((b & 0x200) != 0)   b |= 0xfffffc00;
    if ((c & 0x400) != 0)   c |= 0xfffff800;

    pi->vx = (float)a * 0.0625f;
    pi->vy = (float)b * 0.0625f;
    float vz = (float)c * 0.0625f;
    pi->vz = vz;

    if (g_InUnPackNetPlayer == 0) {
        short entityType = (short)entityPtr->Race;
        if (entityType != RACE_SHIP && entityType != RACE_LAUNCH) return;
        if (vz != 0.0f) {
            fdebug("%s's player_phys->vz = %f!\n",entityPtr->Name, vz);   // 0x00564b10; 0x0060c6d8
        }
        pi->z = originalZPosition;
    } else {
        short race = (short)entityPtr->Race;
        if (race != RACE_SHIP && race != RACE_LAUNCH) return;
    }
    pi->vz = 0.0f;
}
