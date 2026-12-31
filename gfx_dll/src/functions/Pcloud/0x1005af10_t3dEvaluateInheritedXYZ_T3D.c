// COMPILE_FLAGS: /O2
/* 0x1005af10 t3dEvaluateInheritedXYZ_T3D: brings a place that follows an object up to date: it becomes the place of the actor, or of the part of
   a hierarchical sprite, whose parts are first moved to where they are now. A part that is on no actor and has no place yet (0, 0, 0)
   gives y 1000000, far out of sight. Without an object the place stays. Always gives 0.
   t3dEvaluateInheritedXYZ 0x100f6a04 points here from the start. */
#include "Hsprite.h"
#include "Zoneapi.h"
#include "Pcloudbase.h"

int __cdecl t3dHierarchicalSpriteUpdateAllTransformations(void* sprite, T3D_WORLD* world, T3D_ACTORINSTANCE* actor);   /* 0x10044790 */

int __cdecl t3dEvaluateInheritedXYZ_T3D(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_INHERITED_XYZ* inherited)
{
    T3D_WORLD* world = cloud->worldInfo->world;
    T3D_OBJECT* object = inherited->object;
    T3D_DAG* dag;
    T3D_HIERARCHICALSPRITEINSTANCE* sprite;

    if (object != NULL) {
        switch (object->type) {
        case 0x18:
            inherited->xyz = *(T3D_XYZ*)&((T3D_ACTORINSTANCE*)object)->location.position;
            break;
        case 0x3b:
            dag = (T3D_DAG*)object;
            sprite = dag->hierarchicalSprite;
            while (sprite->parentDag != NULL)
                sprite = sprite->parentDag->hierarchicalSprite;
            if (sprite->actor != 0 && world != NULL) {
                t3dHierarchicalSpriteUpdateAllTransformations(sprite, world, (T3D_ACTORINSTANCE*)sprite->actor);
                inherited->xyz.x = dag->position.x;
                inherited->xyz.y = dag->position.y;
                inherited->xyz.z = dag->position.z;
                return 0;
            }
            inherited->xyz.x = dag->position.x;
            inherited->xyz.y = dag->position.y;
            inherited->xyz.z = dag->position.z;
            if (inherited->xyz.x == 0.0f && inherited->xyz.y == 0.0f && inherited->xyz.z == 0.0f)
                inherited->xyz.y = 1000000.0f;
            break;
        }
    }
    return 0;
}
