/* 0x1000d8e0 t3dSetActorScaleFactor: sets an actor's scale. Unless told to keep them (keepBounds), a collision volume that is a sphere, an
   XYZ sphere, a sphere list or a polyhedron is scaled by the old scale over the new one, so that it keeps its size in the world; one of
   another kind, a sphylinder for one, stays as it is. And the bounding radius is worked out again: the larger one of the volume's and that of
   the first sprite of the current action, plus how far that sprite is from the actor's middle. An XYZ sphere and the volumes that stay as
   they are count as 0 there. Gives 0, or -49858 for a scale that is not above 0. The DLL's own mistake: when the current action has no level
   of detail there is no sprite, and its type is read through a null pointer. */
#include "Actor.h"
#include "Polyhdrn.h"
#include "Sprite.h"
#include <string.h>

float __cdecl t3dGet2DSpriteDefinitionBoundingRadius(Sprite2DDefinition* definition);                 /* 0x10009ad0 */
float __cdecl t3dGet3DSpriteDefinitionBoundingRadius(Sprite3DDefinition* definition);                 /* 0x1000afa0 */
float __cdecl s3dGetDMSpriteDefinitionBoundingRadius(S3D_DMSPRITEDEFINITION* definition);                 /* 0x10014630 */
float __cdecl t3dGetCompositeSpriteDefinitionBoundingRadius(CompositeSpriteDefinition* definition);   /* 0x10011e50 */
float __cdecl t3dGetHierarchicalSpriteDefinitionBoundingRadius(HierarchicalSpriteDefinition* definition);   /* 0x1000d210 */

int __cdecl t3dSetActorScaleFactor(T3D_ACTORINSTANCE* actor, float scale, int keepBounds)   /* 0x1000d8e0 */
{
    float factor;
    Volume* volume;
    T3D_OBJECT* sprite;
    ActorAction* levels;
    float radius;
    T3D_XYZ* offset;
    T3D_XYZ zero;
    unsigned int action;

    if (scale <= 0.0f)
        return -49858;
    if (!keepBounds) {
        factor = actor->scaleFactor / scale;
        volume = actor->collisionVolume;
        switch (volume->type) {
        case 0x2a:
            factor = ((Sphere*)volume)->radius = factor * ((Sphere*)volume)->radius;
            break;
        case 4:
            ((T3D_SPHERELISTINSTANCE*)volume)->scaleFactor = factor * ((T3D_SPHERELISTINSTANCE*)volume)->scaleFactor;
            factor = ((T3D_SPHERELISTINSTANCE*)volume)->scaleFactor * ((T3D_SPHERELISTINSTANCE*)volume)->definition->boundingRadius;
            break;
        case 2:
            ((T3D_POLYHEDRONINSTANCE*)volume)->scaleFactor = factor * ((T3D_POLYHEDRONINSTANCE*)volume)->scaleFactor;
            factor = ((T3D_POLYHEDRONINSTANCE*)volume)->scaleFactor * ((T3D_POLYHEDRONINSTANCE*)volume)->definition->boundingRadius;
            break;
        case 0x2b:
            ((T3D_XYZSPHERE*)volume)->radius = factor * ((T3D_XYZSPHERE*)volume)->radius;
            ((T3D_XYZSPHERE*)volume)->center.x = factor * ((T3D_XYZSPHERE*)volume)->center.x;
            ((T3D_XYZSPHERE*)volume)->center.y = factor * ((T3D_XYZSPHERE*)volume)->center.y;
            ((T3D_XYZSPHERE*)volume)->center.z = factor * ((T3D_XYZSPHERE*)volume)->center.z;
        default:
            factor = 0.0f;
        }
        action = actor->currentAction;
        sprite = 0;
        if (actor->type == 0x18 && action < actor->definition->numActions) {
            levels = &actor->definition->actions[action];
            if (levels->numLevelsOfDetail > 0)
                sprite = actor->sprites[levels->levelsOfDetail->spriteIndex];
        }
        switch (sprite->type) {
        case 8:
            radius = 0.0f;
            offset = &zero;
            memset(&zero, 0, sizeof(zero));
            goto blit;
        case 0xa:
            radius = t3dGet2DSpriteDefinitionBoundingRadius(((Sprite2D*)sprite)->definition);
            offset = &((Sprite2D*)sprite)->centerOffset;
            break;
        case 0xc:
            radius = t3dGet3DSpriteDefinitionBoundingRadius(((Sprite3D*)sprite)->definition);
            offset = &((Sprite3D*)sprite)->centerOffset;
            break;
        case 0x48:
            radius = s3dGetDMSpriteDefinitionBoundingRadius(((S3D_DMSPRITEINSTANCE*)sprite)->definition);
            offset = &((S3D_DMSPRITEINSTANCE*)sprite)->centerOffset;
            break;
        case 0x51:
            radius = 0.0f;
            offset = &zero;
            memset(&zero, 0, sizeof(zero));
            goto string;
        case 0x12:
            radius = t3dGetCompositeSpriteDefinitionBoundingRadius(((CompositeSprite*)sprite)->definition);
            offset = &((CompositeSprite*)sprite)->centerOffset;
            break;
        case 0x14:
            radius = t3dGetHierarchicalSpriteDefinitionBoundingRadius(((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->definition);
            offset = &((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset;
            break;
        default:
            radius = 0.0f;
            break;
        }
string:
blit:
        actor->boundingRadius = radius > factor ? radius : factor;
        if (radius > 0.0f)
            actor->boundingRadius += t3dFloatSqrt(offset->x * offset->x + offset->y * offset->y
                + offset->z * offset->z);
    }
    actor->scaleFactor = scale;
    t3dDPVSUpdateActor(actor);
    actor->flags |= 0x20000000;
    return 0;
}
