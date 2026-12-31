/* 0x10018db0 _t3dInitDag: fills in a part: its own copy of `tag` (0: none), its sprite, its track, which it plays from where the track
   itself starts, and the `count` parts that hang on it; the list `children` is not copied. It is not dynamic and hangs on nothing yet. */
#include "Hsprite.h"

void __cdecl _t3dInitDag(T3D_DAG* dag, const char* tag, T3D_OBJECT* sprite, T3D_TRACKINSTANCE* track, unsigned int count,
                                  T3D_DAG** children)   /* 0x10018db0 */
{
    dag->numSubDags = count;
    if (count > 0)
        dag->subDagList = children;
    else
        dag->subDagList = 0;
    dag->sprite = sprite;
    dag->track = track;
    dag->timing = track->timing;
    dag->pendingTrack = 0;
    dag->type = 0x3b;
    if (tag) {
        dag->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
        strcpy(dag->tag, tag);
    } else
        dag->tag = 0;
    dag->parent = 0;
    dag->dynamic = 0;
    dag->frameTransform.rotation.w = 1.0f;
    dag->frameTransform.rotation.x = 0.0f;
    dag->frameTransform.rotation.y = 0.0f;
    dag->frameTransform.rotation.z = 0.0f;
    dag->frameTransform.position.x = 0.0f;
    dag->frameTransform.position.y = 0.0f;
    dag->frameTransform.position.z = 0.0f;
    dag->frameTransform.scale = 1.0f;
}
