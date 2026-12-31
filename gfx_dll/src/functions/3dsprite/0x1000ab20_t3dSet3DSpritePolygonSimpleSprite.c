/* 0x1000ab20 t3dSet3DSpritePolygonSimpleSprite: gives one polygon (from 0) of a 3D sprite another simple sprite as its texture, or none (0). The
   new one has one user more, the old one has one less but is not freed when that was the last. Gives 0, or -49858 when there is no such
   polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonSimpleSprite(Sprite3D* sprite, unsigned int index, T3D_OBJECT* simple)   /* 0x1000ab20 */
{
    int result = 0;
    T3D_RENDERINFO* info;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else {
        info = &sprite->renderInfo[index];
        if (info->simpleSprite && info->simpleSprite->type)
            t3dUnshareObject(info->simpleSprite);
        info->simpleSprite = simple;
        if (simple && simple->type)
            t3dShareObject(simple);
    }
    return result;
}
