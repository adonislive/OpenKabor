/* 0x1000aae0 t3dGet3DSpritePolygonSimpleSprite: the simple sprite of one polygon (from 0) of a 3D sprite, its texture; 0 when it has none or
   there is no such polygon. */
#include "3dsprite.h"

T3D_OBJECT* __cdecl t3dGet3DSpritePolygonSimpleSprite(Sprite3D* sprite, unsigned int index)   /* 0x1000aae0 */
{
    T3D_RENDERINFO* infos;
    T3D_OBJECT* simple;

    if (index < sprite->definition->numPolygons) {
        infos = sprite->renderInfo;
        if (!infos)
            infos = sprite->definition->defaultInstance->renderInfo;
        simple = infos[index].simpleSprite;
        if (simple && simple->type)
            return simple;
    }
    return 0;
}
