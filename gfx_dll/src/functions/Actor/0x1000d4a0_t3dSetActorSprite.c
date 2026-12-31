/* 0x1000d4a0 t3dSetActorSprite: puts a sprite in an actor's place for one level of detail of one action; the old sprite there loses a
   user (a particle cloud does not, and nothing frees it here), the new one gains one, and a hierarchical sprite learns its actor. 0 for
   the sprite stands for the empty object. Gives 0; -49858 when there is no such action or level; -49832 for a sprite of a type that
   cannot be put there: when it is the old one, nothing changes, when it is the new one, it is in its place already but not counted. */
#include "Actor.h"
#include "Hsprite.h"

int __cdecl t3dSetActorSprite(T3D_ACTORINSTANCE* actor, unsigned int action, unsigned int level, T3D_OBJECT* sprite)   /* 0x1000d4a0 */
{
    int result;
    ActorAction* levels;
    LevelOfDetail* entry;
    T3D_OBJECT* old;

    result = -49858;
    if (actor->type == 0x18 && action < actor->definition->numActions) {
        levels = &actor->definition->actions[action];
        if (level < levels->numLevelsOfDetail) {
            entry = &levels->levelsOfDetail[level];
            old = actor->sprites[entry->spriteIndex];
            switch (old->type) {
            case 6:
            case 8:
            case 0xa:
            case 0xc:
            case 0x12:
            case 0x14:
            case 0x48:
            case 0x51:
                t3dUnshareObject(old);
            case 0:
            case 0x4d:
                break;
            default:
                return -49832;
            }
            if (!sprite)
                sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
            actor->sprites[entry->spriteIndex] = sprite;
            switch (sprite->type) {
            case 6:
            case 8:
            case 0xa:
            case 0xc:
            case 0x12:
            case 0x48:
            case 0x51:
                t3dShareObject(sprite);
                break;
            case 0x14:
                t3dShareObject(sprite);
                ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->actor = actor;
                break;
            case 0:
                break;
            default:
                return -49832;
            }
            actor->drawnLevelOfDetail = -1;
            result = 0;
        }
    }
    return result;
}
