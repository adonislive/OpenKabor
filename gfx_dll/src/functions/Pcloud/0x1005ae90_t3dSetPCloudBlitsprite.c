// COMPILE_FLAGS: /O2
/* 0x1005ae90 t3dSetPCloudBlitsprite: gives a cloud a new blit sprite, made of `definition`, to draw its particles with, and destroys the one it
   had. New particles go through the new one's pictures, from the one its default instance shows on. Gives 0; -49858 would be for no new
   sprite, but t3dCreateBlitSprite 0x100110e0 never fails.
   The DLL's own mistake: particles it has already keep the number of their picture. When the new sprite has fewer pictures,
   t3dPaintParticleCloud 0x1005b160 reads past the end of its list of them. */
#include "Pcloud.h"

int __cdecl t3dSetPCloudBlitsprite(T3D_WORLD* world, T3D_PARTICLECLOUDINSTANCE* cloud, BlitSpriteDefinition* definition)
{
    int result = 0;
    SimpleSprite* sprite;

    if (cloud->blitSprite != NULL)
        t3dDestroyBlitSprite(world, cloud->blitSprite);
    cloud->blitSprite = t3dCreateBlitSprite(world, definition);
    if (cloud->blitSprite == NULL) {
        result = -49858;
    } else {
        sprite = (SimpleSprite*)cloud->blitSprite->simpleSprite;
        cloud->base.frameCount = sprite->definition->numFrames;
        cloud->base.frameStep = sprite->definition->defaultInstance->updateInterval;
        cloud->base.firstFrame = sprite->definition->defaultInstance->currentFrame;
    }
    return result;
}
