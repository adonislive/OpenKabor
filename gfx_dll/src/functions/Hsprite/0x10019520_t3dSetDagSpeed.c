/* 0x10019520 t3dSetDagSpeed: sets how fast a part plays its track, as a multiple of the speed the track starts with
   (t3dGetTrackDefaultSpeed 0x10009ad0); below 0 turns the direction round. Gives 0. */
#include "Hsprite.h"

int __cdecl t3dSetDagSpeed(T3D_DAG* dag, float speed)   /* 0x10019520 */
{
    dag->timing.speed = speed;
    if (dag->track)
        dag->timing.speed = speed * dag->track->timing.speed;
    return 0;
}
