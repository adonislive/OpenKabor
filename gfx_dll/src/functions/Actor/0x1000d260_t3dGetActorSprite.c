/* 0x1000d260 t3dGetActorSprite: gives the sprite the actor has for one level of detail of one action, both counted from 0, or 0 when there is no
   such action or level. */
#include "Actor.h"

T3D_OBJECT* __cdecl t3dGetActorSprite(T3D_ACTORINSTANCE* actor, unsigned int action, unsigned int level)   /* 0x1000d260 */
{
    T3D_OBJECT* sprite = 0;

    if (actor->type == 0x18 && action < actor->definition->numActions && level < actor->definition->actions[action].numLevelsOfDetail)
        sprite = actor->sprites[actor->definition->actions[action].levelsOfDetail[level].spriteIndex];
    return sprite;
}
