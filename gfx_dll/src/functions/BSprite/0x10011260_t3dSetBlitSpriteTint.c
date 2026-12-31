/* 0x10011260 t3dSetBlitSpriteTint: gives a blit sprite a tint. The first time, the way it is drawn (solid, see-through or added to the
   picture) and its alpha are worked out from the render method; `context` is only for a method of the user's own. Gives 0. */
#include "BSprite.h"

/* The compiler copies a shared end into the branches of the first function of a file. This one was not the first in its file, so an empty
   function stands in front of it; the linker leaves it out. */
__inline void notFirst(void) { }
extern void notFirst(void);

int __cdecl t3dSetBlitSpriteTint(BlitSpriteContext* context, BlitSprite* sprite, const T3D_RGB* tint)   /* 0x10011260 */
{
    unsigned int method;

    if (!sprite->renderInfo.kind) {
        method = sprite->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7fffffff];
        if (method & 0x1000000) {       /* see-through; with 0x100000 added to the picture (render method: Renderinfo.h) */
            if (method & 0x100000) {
                sprite->renderInfo.kind = 3;
                sprite->renderInfo.alpha = (unsigned char)((((method >> 16) & 0xf) + 1) * 255 / 16);
            } else {
                sprite->renderInfo.kind = 2;
                sprite->renderInfo.alpha = (unsigned char)(((method >> 16) & 0xf) * 255 / 16);
            }
        } else {
            sprite->renderInfo.kind = 1;
            sprite->renderInfo.alpha = 0xff;
        }
    }
    sprite->renderInfo.flags |= 1;
    sprite->renderInfo.color = *tint;
    return 0;
}
