/* 0x10041780 _t3dPaintBlitSprite: draws an actor whose sprite, the one the render context has at the moment, is a blit sprite: at the
   actor's position, turned by its roll, in the size of its scale. *number is the actor's place in the world's list. Gives 0. The name is
   as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "BlitSpr.h"

extern "C" int _t3dPaintBlitSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number)
{
    T3D_ACTORINSTANCE* actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*number];
    BlitSprite* sprite = (BlitSprite*)context->sprite;

    return _t3dRenderBlitSprite(sprite, world, context, &sprite->renderInfo, &actor->location.position, actor->location.roll, actor->scaleFactor);
}
