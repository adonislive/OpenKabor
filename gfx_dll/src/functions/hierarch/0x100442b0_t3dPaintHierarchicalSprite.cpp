/* 0x100442b0 _t3dPaintHierarchicalSprite: draws an actor with a hierarchical sprite, unless this frame has drawn it already
   (lastRenderNumber), it is out of the view or it is too far away (s3dDynamicLODClipActor): works out its matrix and those of
   the sprite's parts and then draws the sprite (_t3dPaintHSprite 0x10044510). An actor that goes by its sprite's bounding box (flag
   0x10000000) is also tested with that box, when the sprite's definition has one (flag 0x400000): _t3dClipHSpriteAxial
   0x100443d0. Gives 1, or for an actor whose box is out of the view what _t3dComputeObjectToWorldCoefficients gave. The name is as in
   the Mac client. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Geom.h"
#include "Hsprite.h"
}

extern "C" {
extern int bSetSpriteClipFlags;                    /* 0x100f63ec: 1: the view's planes are in use */
int _t3dClipWorldSpaceSpherical(Frustum* frustum, T3D_XYZ* center, float radius);    /* 0x10043480 */
int s3dDynamicLODClipActor(T3D_ACTORINSTANCE* actor, T3D_RENDERCONTEXT* context);     /* 0x10047c70 */
int _t3dComputeObjectToWorldCoefficients(T3D_ACTORINSTANCE* actor, float scale, T3D_LOCATION* location);      /* 0x10047820 */
int _t3dClipHSpriteAxial(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_HIERARCHICALSPRITEINSTANCE* sprite,
    T3D_ACTORINSTANCE* actor);                                                                /* 0x100443d0 */
void _t3dHierarchicalSpriteUpdate(T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned int now);    /* 0x10016690 */
T3D_DAG* _t3dHierarchicalSpriteBuildTransforms(T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite, unsigned long* unused,
    unsigned long* count, T3D_DAG* next, unsigned long now);                                 /* 0x10043b90 */
}
int _t3dPaintHSprite(T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_RENDERCONTEXT* context, T3D_WORLD* world);   /* 0x10044510 */

extern "C" int _t3dPaintHierarchicalSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_ACTORINSTANCE* actor)
{
    T3D_HIERARCHICALSPRITEINSTANCE* sprite;

    if (actor->lastRenderNumber == _t3dgGlobals.device.renderNumber)
        return 1;
    actor->lastRenderNumber = _t3dgGlobals.device.renderNumber;
    sprite = (T3D_HIERARCHICALSPRITEINSTANCE*)context->sprite;
    if (bSetSpriteClipFlags == 1) {   /* 0x100f63ec */
        if (_t3dClipWorldSpaceSpherical(&context->frustum, &actor->location.position, actor->boundingRadius * actor->scaleFactor) == -1)
            return 1;
    }
    if (s3dDynamicLODClipActor(actor, context) == 1)
        return 1;
    if (actor->flags & 0x10000000 && sprite->definition->flags & 0x400000) {
        int result = _t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location);

        if (_t3dClipHSpriteAxial(world, context, sprite, actor))
            return result;
    }
    actor->drawnLevelOfDetail = context->levelOfDetail;
    if (_t3dComputeObjectToWorldCoefficients(actor, actor->scaleFactor, &actor->location) >= 0) {
        unsigned long unused = 0, count = 0;

        _t3dHierarchicalSpriteUpdate(sprite, world->time);
        _t3dHierarchicalSpriteBuildTransforms(actor, sprite, &unused, &count, NULL, world->time);
        sprite->updateTime = world->time;
    }
    _t3dPaintHSprite(actor, sprite, context, world);
    return 1;
}
