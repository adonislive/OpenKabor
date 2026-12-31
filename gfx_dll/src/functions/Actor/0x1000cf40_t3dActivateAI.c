/* 0x1000cf40 t3dActivateAI: puts the AI of an actor, a region, a zone or the world among the active AIs, whose callbacks
   t3dExecuteWorldActiveAIs 0x10025c90 calls at intervals (those of actors and of the world; for a region or a zone it calls nothing).
   where: 1 at the start, 2 before the AI of another object, 3 after it, 4 at the end. One that is active already stays where it is.
   Always gives 0, as the four functions for the places do. */
#include "Actor.h"

int __cdecl t3dActivateAI(T3D_WORLD* world, T3D_OBJECT* object, int where, T3D_OBJECT* other)   /* 0x1000cf40 */
{
    int result = 0;

    switch (object->type) {
    case 0x18:
        if (((T3D_ACTORINSTANCE*)object)->activeAI)
            goto done;
        break;
    case 0x19:
        if (((T3D_REGION*)object)->activeAI)
            goto done;
        break;
    case 0x44:
        if (((Zone*)object)->activeAI)
            goto done;
        break;
    case 0x3a:
        if (((T3D_WORLD*)object)->activeAI)
            goto done;
        break;
    default:
        goto done;
    }
    switch (where) {
    case 1:
        result = _t3dPrependItemToActiveAIList(world, object);
        break;
    case 2:
        result = _t3dInsertItemBeforeInActiveAIList(world, other, object);
        break;
    case 3:
        result = _t3dInsertItemAfterInActiveAIList(world, other, object);
        break;
    case 4:
        result = _t3dAppendItemToActiveAIList(world, object);
        break;
    }
done:
    return result;
}
