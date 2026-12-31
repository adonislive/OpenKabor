/* 0x1000a810 copy3DSpriteRenderInfo (our name; initialize3DSpritePolygonData here before): gives a 3D sprite its own copy of how each polygon
   is drawn (renderInfo), made from its definition's default instance, with u and v lists of its own, so that a change doesn't show in other
   sprites of the definition. The setters for one polygon call it when the sprite has no copy yet. Gives 0, or -49858 without memory. If a u
   and v list could not be made, only the one before it would be freed, and for the first one the copy would go on without memory;
   t3dAllocateMemory 0x10081140 never gives 0 for such sizes, so that doesn't happen. */
#include "3dsprite.h"

int __cdecl copy3DSpriteRenderInfo(Sprite3D* sprite)   /* 0x1000a810 */
{
    Sprite3DDefinition* definition;
    T3D_RENDERINFO* infos;
    T3D_RENDERINFO* info;
    T3D_POLYGON* face;
    unsigned int size;
    T3D_RENDERINFO* end;
    float* uvs;

    definition = sprite->definition;
    size = definition->numPolygons * sizeof(T3D_RENDERINFO);
    infos = (T3D_RENDERINFO*)t3dAllocateMemory(size);
    if (!infos)
        return -49858;
    memcpy(infos, definition->defaultInstance->renderInfo, size);
    face = definition->polygons;
    for (info = infos, end = infos + definition->numPolygons; info < end; info++, face++) {
        if (info->uvList) {
            size = face->numVertices * 2 * sizeof(float);
            uvs = (float*)t3dAllocateMemory(size);
            if (!uvs) {
                while (--info >= infos) {
                    if (info->uvList)
                        t3dFreeMemory(info->uvList);
                    t3dFreeMemory(infos);
                    return -49858;
                }
            }
            memcpy(uvs, info->uvList, size);
            info->uvList = uvs;
        }
    }
    sprite->renderInfo = infos;
    return 0;
}
