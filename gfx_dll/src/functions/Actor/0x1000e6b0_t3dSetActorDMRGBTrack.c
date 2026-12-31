/* 0x1000e6b0 t3dSetActorDMRGBTrack: gives the actor a track of colors for the points of its DM sprite, or none (0); the old one loses a user and
   the new one gains one. Gives 0. */
#include "Actor.h"

int __cdecl t3dSetActorDMRGBTrack(T3D_ACTORINSTANCE* actor, T3D_OBJECT* track)   /* 0x1000e6b0 */
{
    if (actor->dmrgbTrack)
        t3dUnshareObject(actor->dmrgbTrack);
    actor->dmrgbTrack = track;
    if (track)
        t3dShareObject(track);
    return 0;
}
