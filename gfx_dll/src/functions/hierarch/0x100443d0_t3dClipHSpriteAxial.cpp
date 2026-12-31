/* 0x100443d0 _t3dClipHSpriteAxial (named as in the PPC client, checkSpriteVisibilityInFrustum here before): whether a hierarchical
   sprite is out of the view: moves the view's frustum into the sprite's own space and tests the definition's bounding box against it.
   Gives 1 when the box is outside; otherwise 0, and the context's clipFlags says which of the view's planes the box crosses. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Geom.h"
#include "Hsprite.h"
}

extern "C" {
void s3dTransformFrustumPlanesToObjectSpace(Frustum* from, float worldToSprite[4][3], float axes[3][3], Frustum* to);     /* 0x10049d80 */
int _t3dClipWorldSpaceAxial(Frustum* frustum, T3D_XYZ* least, T3D_XYZ* greatest);   /* 0x10043540 */
}

extern "C" int _t3dClipHSpriteAxial(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_HIERARCHICALSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor)
{
    int planes;
    float x, y, z;
    float worldToSprite[4][3];
    Frustum frustum;

    worldToSprite[0][0] = actor->worldToObject[0][0];
    worldToSprite[0][1] = actor->worldToObject[0][1];
    worldToSprite[0][2] = actor->worldToObject[0][2];
    worldToSprite[1][0] = actor->worldToObject[1][0];
    worldToSprite[1][1] = actor->worldToObject[1][1];
    worldToSprite[1][2] = actor->worldToObject[1][2];
    worldToSprite[2][0] = actor->worldToObject[2][0];
    worldToSprite[2][1] = actor->worldToObject[2][1];
    worldToSprite[2][2] = actor->worldToObject[2][2];
    x = -actor->location.position.x;
    y = -actor->location.position.y;
    z = -actor->location.position.z;
    worldToSprite[3][0] = worldToSprite[2][0] * z + worldToSprite[1][0] * y + worldToSprite[0][0] * x - sprite->centerOffset.x;
    worldToSprite[3][1] = worldToSprite[2][1] * z + worldToSprite[1][1] * y + worldToSprite[0][1] * x - sprite->centerOffset.y;
    worldToSprite[3][2] = worldToSprite[2][2] * z + worldToSprite[1][2] * y + worldToSprite[0][2] * x - sprite->centerOffset.z;
    s3dTransformFrustumPlanesToObjectSpace(&context->frustum, worldToSprite, actor->axes, &frustum);
    planes = _t3dClipWorldSpaceAxial(&frustum, &sprite->definition->boundingBox[0], &sprite->definition->boundingBox[1]);
    if (planes == -1)
        return 1;
    context->clipFlags = planes;
    return 0;
}
