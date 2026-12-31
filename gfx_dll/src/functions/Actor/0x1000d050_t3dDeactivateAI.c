/* 0x1000d050 t3dDeactivateAI: takes the AI of an actor, a region, a zone or the world out of the active AIs, when it is there. Gives 0. */
#include "Actor.h"

int __cdecl t3dDeactivateAI(T3D_WORLD* world, T3D_OBJECT* object)   /* 0x1000d050 */
{
    int result = 0;

    switch (object->type) {
    case 0x18:
        if (((T3D_ACTORINSTANCE*)object)->activeAI)
            result = _t3dRemoveActiveAI(world, object);
        break;
    case 0x19:
        if (((T3D_REGION*)object)->activeAI)
            result = _t3dRemoveActiveAI(world, object);
        break;
    case 0x44:
        if (((Zone*)object)->activeAI)
            result = _t3dRemoveActiveAI(world, object);
        break;
    case 0x3a:
        if (((T3D_WORLD*)object)->activeAI)
            result = _t3dRemoveActiveAI(world, object);
        break;
    }
    return result;
}
