
// 0x004f224e pack_physics (Mac: pack_physics(_physicsinfo*, netphysicsinfo*, EQPlayer*)): packs a spawn's
// position and motion into the netphysicsinfo a position message carries

#include "EQMisc.h"   // physicsinfo, netphysicsinfo
class EQPlayer;

void __cdecl pack_physics(physicsinfo* pi, netphysicsinfo* np, EQPlayer*)   // 0x004f224e
   // pi: every caller (DoMainLoop) passes the spawn's Y, the first of its physicsinfo fields (EQPlayer +0x48 .. +0x77); the unused
   // EQPlayer*: the same spawn (cdecl, caller cleans up)
{
    np->x = (short)(int)(pi->x + 0.5f);
    np->y = (short)(int)(pi->y + 0.5f);
    np->z = (short)(int)(pi->z * 10.0f);

    int i = 0;
    while (pi->h < 0.0f && i < 2) {
        pi->h = pi->h + 512.0f;
        i++;
    }
    if (pi->h < 0.0f) pi->h = 0.0f;

    int j = 0;
    while (pi->h >= 512.0f && j < 2) {
        pi->h = pi->h - 512.0f;
        j++;
    }
    if (pi->h >= 512.0f) pi->h = 0.0f;

    np->h = (char)(int)(pi->h * 0.5f);

    if (pi->accel > 12.7f) pi->accel = 12.7f;
    if (pi->accel < -12.8f) pi->accel = -12.8f;
    np->accel = (char)(int)(pi->accel * 10.0f);

    if (pi->vx < -64.0f) pi->vx = -64.0f;
    if (pi->vx > 63.0f) pi->vx = 63.0f;
    if (pi->vz < -64.0f) pi->vz = -64.0f;
    if (pi->vz > 63.0f) pi->vz = 63.0f;
    if (pi->vy < -32.0f) pi->vy = -32.0f;
    if (pi->vy > 31.0f) pi->vy = 31.0f;

    int velY = (int)(pi->vy * 16.0f);
    int velZ = (int)(pi->vz * 16.0f);
    int velX = (int)(pi->vx * 16.0f);
    np->velocities = (velY << 11 | (velZ & 0x7ff)) << 11 | (velX & 0x7ff);

    np->rate_h = (char)(int)pi->rate_h;
}
