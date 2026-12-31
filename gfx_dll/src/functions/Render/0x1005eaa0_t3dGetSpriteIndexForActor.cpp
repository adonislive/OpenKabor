// 0x1005eaa0 _t3dGetSpriteIndexForActor: which of its sprites an actor is drawn with, seen from a point: that of the level of detail for
// its distance, in the action it is doing (name as in the Mac symbols)
// The distances are squared, and those of two levels overlap: an actor last drawn at the farther one keeps it until it is nearer than that
// level's startDistance.
// COMPILE_FLAGS: /O2
extern "C" {
#include "World.h"
#include "Zoneapi.h"
}

extern "C" unsigned int _t3dGetSpriteIndexForActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, float* from)
{
    ActorAction* levels;
    LevelOfDetail* level;
    float dx, dy, dz, distance;

    levels = actor->action;
    if (levels->numLevelsOfDetail == 1)
        return levels->levelsOfDetail->spriteIndex;
    dx = actor->location.position.x - from[0];
    dy = actor->location.position.y - from[1];
    dz = actor->location.position.z - from[2];
    distance = dx * dx + dy * dy + dz * dz;
    if (distance > 1e30f)
        distance = 1e30f;
    level = levels->levelsOfDetail;
    while (distance > level->endDistance)
        level++;
    if (level->endDistance < 1e30f && level[1].spriteIndex == (actor->drawnLevelOfDetail & 0x7fffffff) && distance >= level[1].startDistance)
        return level[1].spriteIndex;
    return level->spriteIndex;
}
