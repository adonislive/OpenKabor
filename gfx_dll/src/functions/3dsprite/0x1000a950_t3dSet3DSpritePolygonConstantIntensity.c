/* 0x1000a950 t3dSet3DSpritePolygonConstantIntensity: sets the constant intensity of one polygon (from 0) of a 3D sprite: how bright it is,
   from 0 to 1, when its render method lights it evenly. Gives 0, or -49858 when there is no such polygon. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonConstantIntensity(Sprite3D* sprite, unsigned int index, float intensity)   /* 0x1000a950 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].constantIntensity = intensity;
    return result;
}
