/* 0x100191a0 t3dDagFadeIsComplete: 1 when a part is not fading to another track or the time for that is over, else 0. The new track
   takes the old one's place only when the sprite is next updated (_t3dHierarchicalSpriteUpdate 0x10016690). */
#include "Hsprite.h"

int __cdecl t3dDagFadeIsComplete(T3D_WORLD* world, T3D_DAG* dag)   /* 0x100191a0 */
{
    if (!dag->pendingTrack)
        return 1;
    return dag->fadeStartTime + dag->fadeDuration < world->time;
}
