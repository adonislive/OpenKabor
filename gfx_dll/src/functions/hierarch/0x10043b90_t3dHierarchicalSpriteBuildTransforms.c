/* 0x10043b90 _t3dHierarchicalSpriteBuildTransforms (named as in the Mac and PPC clients, updateHierarchicalSpriteTransformations here
   before): puts each part (DAG) of a hierarchical sprite drawn for an actor into the world. Adds the number of parts to *count; for each
   part clears field_F0 / field_F4 and sets next to the part that comes after it (the next one, or `next` after the last), going down
   first into a hierarchical sprite hung on the part (its center offset then moves the part). Then it joins the part's place in the sprite
   with the actor's place in the world. The part gets: objectToWorld and position, which take a point of the part into the world;
   worldToObject and worldToObjectOffset, which take a point of the world into the part's space; and axes, which turn a direction. Gives
   the sprite's first part.
   objectToWorld and position hold the part's place in the sprite before, so _t3dHierarchicalSpriteUpdate 0x10016690 has to run before
   each call; both callers do that. A part may carry nothing (0), a DM sprite (0x48), a particle cloud (0x4d), a string sprite (0x51) or a
   hierarchical sprite (0x14); any other type stops at DebugBreak, also a 3D sprite (0x0c), which _t3dDefineHierarchicalSprite 0x10017440
   accepts. Nothing uses `unused` and `now`: they are only handed on to the sprite below. */
// COMPILE_FLAGS: /O2
#include <windows.h>
#include "Hsprite.h"
#include "Zoneapi.h"

typedef struct DagTransform {     /* the part of Hsprite.h's T3D_DAG from 0x58 to 0xDC, with its fields' names; ours */
    float objectToWorld[3][3];
    T3D_XYZ position;
    float worldToObject[3][3];
    T3D_XYZ worldToObjectOffset;
    float axes[3][3];
} DagTransform;

T3D_DAG* __cdecl _t3dHierarchicalSpriteBuildTransforms(T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite,
        unsigned long* unused, unsigned long* count, T3D_DAG* next, unsigned long now)
{
    HierarchicalSpriteDefinition* definition = sprite->definition;
    float ax = actor->location.position.x;
    float ay = actor->location.position.y;
    float az = actor->location.position.z;
    T3D_DAG* dag;
    T3D_DAG* end;
    T3D_HIERARCHICALSPRITEINSTANCE* child;
    float scale;
    float x, y, z;
    float tx, ty, tz;
    float rowX, rowY, rowZ;             /* a row of objectToWorld, or position; further down, for worldToObject, a column */
    float inverseScale;
    DagTransform* xf;
    float t;

    *count += definition->numDags;
    dag = sprite->dags;
    end = dag + definition->numDags;
    for (; dag < end; dag++) {
        dag->field_F0 = 0;
        dag->field_F4 = 0;
        if (dag == end - 1)
            dag->next = next;
        else
            dag->next = dag + 1;
        xf = (DagTransform*)dag->objectToWorld;
        scale = dag->inverseScaleSquared;
        switch (dag->sprite->type) {
        case 0x00:
        case 0x48:
        case 0x4d:
        case 0x51:
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
            break;
        case 0x14:
            child = (T3D_HIERARCHICALSPRITEINSTANCE*)dag->sprite;
            x = child->centerOffset.x;
            y = child->centerOffset.y;
            z = child->centerOffset.z;
            dag->next = _t3dHierarchicalSpriteBuildTransforms(actor, child, unused, count, dag->next, now);
            break;
        default:
            DebugBreak();
        }
        dag->worldToObject[0][0] = scale * xf->objectToWorld[0][0];
        dag->worldToObject[0][1] = scale * xf->objectToWorld[1][0];
        dag->worldToObject[0][2] = scale * xf->objectToWorld[2][0];
        dag->worldToObject[1][0] = scale * xf->objectToWorld[0][1];
        dag->worldToObject[1][1] = scale * xf->objectToWorld[1][1];
        dag->worldToObject[1][2] = scale * xf->objectToWorld[2][1];
        dag->worldToObject[2][0] = scale * xf->objectToWorld[0][2];
        dag->worldToObject[2][1] = scale * xf->objectToWorld[1][2];
        dag->worldToObject[2][2] = scale * xf->objectToWorld[2][2];
        xf->worldToObjectOffset.x = -x;
        xf->worldToObjectOffset.y = -y;
        xf->worldToObjectOffset.z = -z;
        tx = -sprite->centerOffset.x - xf->position.x;
        ty = -sprite->centerOffset.y - xf->position.y;
        tz = -sprite->centerOffset.z - xf->position.z;
        t = ty * xf->worldToObject[1][0];
        t += tx * xf->worldToObject[0][0];
        t += tz * xf->worldToObject[2][0];
        t += xf->worldToObjectOffset.x;
        xf->worldToObjectOffset.x = t;
        t = ty * xf->worldToObject[1][1];
        t += tz * xf->worldToObject[2][1];
        t += tx * xf->worldToObject[0][1];
        t += xf->worldToObjectOffset.y;
        xf->worldToObjectOffset.y = t;
        t = ty * xf->worldToObject[1][2];
        t += tz * xf->worldToObject[2][2];
        t += tx * xf->worldToObject[0][2];
        t += xf->worldToObjectOffset.z;
        xf->worldToObjectOffset.z = t;
        t = z * xf->objectToWorld[2][0];
        t += y * xf->objectToWorld[1][0];
        t += x * xf->objectToWorld[0][0];
        t += xf->position.x;
        t += sprite->centerOffset.x;
        xf->position.x = t;
        t = z * xf->objectToWorld[2][1];
        t += y * xf->objectToWorld[1][1];
        t += x * xf->objectToWorld[0][1];
        t += xf->position.y;
        t += sprite->centerOffset.y;
        xf->position.y = t;
        t = z * xf->objectToWorld[2][2];
        t += y * xf->objectToWorld[1][2];
        t += x * xf->objectToWorld[0][2];
        t += xf->position.z;
        t += sprite->centerOffset.z;
        xf->position.z = t;
        inverseScale = dag->inverseScale;
        rowX = xf->objectToWorld[0][0];
        rowY = xf->objectToWorld[0][1];
        rowZ = xf->objectToWorld[0][2];
        t = rowY * actor->objectToWorld[1][0];
        t += rowZ * actor->objectToWorld[2][0];
        t += rowX * actor->objectToWorld[0][0];
        xf->objectToWorld[0][0] = t;
        t = rowY * actor->objectToWorld[1][1];
        t += rowZ * actor->objectToWorld[2][1];
        t += rowX * actor->objectToWorld[0][1];
        xf->objectToWorld[0][1] = t;
        t = rowZ * actor->objectToWorld[2][2];
        t += rowX * actor->objectToWorld[0][2];
        t += rowY * actor->objectToWorld[1][2];
        xf->objectToWorld[0][2] = t;
        t = rowY * actor->axes[1][0];
        t += rowX * actor->axes[0][0];
        t += rowZ * actor->axes[2][0];
        xf->axes[0][0] = t * inverseScale;
        t = rowZ * actor->axes[2][1];
        t += rowX * actor->axes[0][1];
        t += rowY * actor->axes[1][1];
        xf->axes[0][1] = t * inverseScale;
        t = rowX * actor->axes[0][2];
        t += rowY * actor->axes[1][2];
        t += rowZ * actor->axes[2][2];
        xf->axes[0][2] = t * inverseScale;
        rowX = xf->objectToWorld[1][0];
        rowY = xf->objectToWorld[1][1];
        rowZ = xf->objectToWorld[1][2];
        t = rowY * actor->objectToWorld[1][0];
        t += rowZ * actor->objectToWorld[2][0];
        t += rowX * actor->objectToWorld[0][0];
        xf->objectToWorld[1][0] = t;
        t = rowY * actor->objectToWorld[1][1];
        t += rowZ * actor->objectToWorld[2][1];
        t += rowX * actor->objectToWorld[0][1];
        xf->objectToWorld[1][1] = t;
        t = rowZ * actor->objectToWorld[2][2];
        t += rowX * actor->objectToWorld[0][2];
        t += rowY * actor->objectToWorld[1][2];
        xf->objectToWorld[1][2] = t;
        t = rowY * actor->axes[1][0];
        t += rowX * actor->axes[0][0];
        t += rowZ * actor->axes[2][0];
        xf->axes[1][0] = t * inverseScale;
        t = rowZ * actor->axes[2][1];
        t += rowX * actor->axes[0][1];
        t += rowY * actor->axes[1][1];
        xf->axes[1][1] = t * inverseScale;
        t = rowX * actor->axes[0][2];
        t += rowY * actor->axes[1][2];
        t += rowZ * actor->axes[2][2];
        xf->axes[1][2] = t * inverseScale;
        rowX = xf->objectToWorld[2][0];
        rowY = xf->objectToWorld[2][1];
        rowZ = xf->objectToWorld[2][2];
        t = rowY * actor->objectToWorld[1][0];
        t += rowZ * actor->objectToWorld[2][0];
        t += rowX * actor->objectToWorld[0][0];
        xf->objectToWorld[2][0] = t;
        t = rowY * actor->objectToWorld[1][1];
        t += rowZ * actor->objectToWorld[2][1];
        t += rowX * actor->objectToWorld[0][1];
        xf->objectToWorld[2][1] = t;
        t = rowZ * actor->objectToWorld[2][2];
        t += rowX * actor->objectToWorld[0][2];
        t += rowY * actor->objectToWorld[1][2];
        xf->objectToWorld[2][2] = t;
        t = rowY * actor->axes[1][0];
        t += rowX * actor->axes[0][0];
        t += rowZ * actor->axes[2][0];
        xf->axes[2][0] = t * inverseScale;
        t = rowZ * actor->axes[2][1];
        t += rowX * actor->axes[0][1];
        t += rowY * actor->axes[1][1];
        xf->axes[2][1] = t * inverseScale;
        t = rowX * actor->axes[0][2];
        t += rowY * actor->axes[1][2];
        t += rowZ * actor->axes[2][2];
        xf->axes[2][2] = t * inverseScale;
        rowX = xf->position.x;
        rowY = xf->position.y;
        rowZ = xf->position.z;
        t = rowY * actor->objectToWorld[1][0];
        t += rowZ * actor->objectToWorld[2][0];
        t += rowX * actor->objectToWorld[0][0];
        t += ax;
        xf->position.x = t;
        t = rowY * actor->objectToWorld[1][1];
        t += rowZ * actor->objectToWorld[2][1];
        t += rowX * actor->objectToWorld[0][1];
        t += ay;
        xf->position.y = t;
        t = rowZ * actor->objectToWorld[2][2];
        t += rowX * actor->objectToWorld[0][2];
        t += rowY * actor->objectToWorld[1][2];
        t += az;
        xf->position.z = t;
        rowX = xf->worldToObject[0][0];
        rowY = xf->worldToObject[1][0];
        rowZ = xf->worldToObject[2][0];
        t = rowY * actor->worldToObject[0][1];
        t += rowX * actor->worldToObject[0][0];
        t += rowZ * actor->worldToObject[0][2];
        xf->worldToObject[0][0] = t;
        t = rowX * actor->worldToObject[1][0];
        t += rowY * actor->worldToObject[1][1];
        t += rowZ * actor->worldToObject[1][2];
        xf->worldToObject[1][0] = t;
        t = rowY * actor->worldToObject[2][1];
        t += rowZ * actor->worldToObject[2][2];
        t += rowX * actor->worldToObject[2][0];
        xf->worldToObject[2][0] = t;
        t = ay * xf->worldToObject[1][0];
        t += ax * xf->worldToObject[0][0];
        t += xf->worldToObject[2][0] * az;
        xf->worldToObjectOffset.x -= t;
        rowX = xf->worldToObject[0][1];
        rowY = xf->worldToObject[1][1];
        rowZ = xf->worldToObject[2][1];
        t = rowY * actor->worldToObject[0][1];
        t += rowX * actor->worldToObject[0][0];
        t += rowZ * actor->worldToObject[0][2];
        xf->worldToObject[0][1] = t;
        t = rowX * actor->worldToObject[1][0];
        t += rowY * actor->worldToObject[1][1];
        t += rowZ * actor->worldToObject[1][2];
        xf->worldToObject[1][1] = t;
        t = rowY * actor->worldToObject[2][1];
        t += rowZ * actor->worldToObject[2][2];
        t += rowX * actor->worldToObject[2][0];
        xf->worldToObject[2][1] = t;
        t = ay * xf->worldToObject[1][1];
        t += xf->worldToObject[2][1] * az;
        t += ax * xf->worldToObject[0][1];
        xf->worldToObjectOffset.y -= t;
        rowX = xf->worldToObject[0][2];
        rowY = xf->worldToObject[1][2];
        rowZ = xf->worldToObject[2][2];
        t = rowY * actor->worldToObject[0][1];
        t += rowX * actor->worldToObject[0][0];
        t += rowZ * actor->worldToObject[0][2];
        xf->worldToObject[0][2] = t;
        t = rowX * actor->worldToObject[1][0];
        t += rowY * actor->worldToObject[1][1];
        t += rowZ * actor->worldToObject[1][2];
        xf->worldToObject[1][2] = t;
        t = rowY * actor->worldToObject[2][1];
        t += rowZ * actor->worldToObject[2][2];
        t += rowX * actor->worldToObject[2][0];
        xf->worldToObject[2][2] = t;
        xf->worldToObjectOffset.z -= ay * xf->worldToObject[1][2] + xf->worldToObject[2][2] * az + ax * xf->worldToObject[0][2];
    }
    return sprite->dags;
}
