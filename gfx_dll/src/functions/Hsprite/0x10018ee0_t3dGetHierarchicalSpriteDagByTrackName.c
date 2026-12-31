/* 0x10018ee0 t3dGetHierarchicalSpriteDagByTrackName: the first part of a hierarchical sprite that plays the track with this tag (large
   and small letters differ), or 0 when there is none or the sprite is of another type. The parts of a sprite that is on one of its parts
   are not looked at. */
#include "Hsprite.h"

T3D_DAG* __cdecl t3dGetHierarchicalSpriteDagByTrackName(T3D_HIERARCHICALSPRITEINSTANCE* sprite, const char* name)   /* 0x10018ee0 */
{
    T3D_DAG* dag;
    unsigned int i;

    if (sprite->type == 0x14) {
        dag = sprite->dags;
        for (i = 0; i < sprite->numDags; dag++, i++) {
            if (dag->track->tag && !strcmp(dag->track->tag, name))
                return dag;
        }
    }
    return 0;
}
