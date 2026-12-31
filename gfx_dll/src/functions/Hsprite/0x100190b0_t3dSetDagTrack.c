/* 0x100190b0 t3dSetDagTrack: gives a part another track at once, which it plays from where the track itself starts. 0 changes nothing. A
   fade that is under way goes on, and its track takes over at the end. */
#include "Hsprite.h"

void __cdecl t3dSetDagTrack(T3D_DAG* dag, T3D_TRACKINSTANCE* track)   /* 0x100190b0 */
{
    if (track) {
        dag->track = track;
        dag->timing = track->timing;
    }
}
