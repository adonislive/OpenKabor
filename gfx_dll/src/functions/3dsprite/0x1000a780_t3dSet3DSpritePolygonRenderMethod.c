/* 0x1000a780 t3dSet3DSpritePolygonRenderMethod: sets the render method of one polygon (from 0) of a 3D sprite. 0x80000000 and a number is a
   method of the user's own; the context must have more of them than that number. Any other number is taken as it is: the test for those
   is never true, the DLL's own mistake. Gives 0, or -49858 when there is no such polygon or no such method of the user's; nothing is changed
   then. */
#include "3dsprite.h"

int __cdecl t3dSet3DSpritePolygonRenderMethod(Sprite3DContext* context, Sprite3D* sprite, unsigned int index,
    unsigned int method)   /* 0x1000a780 */
{
    int result = 0;

    if (index >= sprite->definition->numPolygons)
        result = -49858;
    else if (((method & 0x80000000) && (method & 0x7fffffff) >= context->numUserDefinedRenderMethods) ||
             (!(method & 0x80000000) && (method & 0xfeefffff) > 0x7fffffff))
        result = -49858;
    else if (!sprite->renderInfo && copy3DSpriteRenderInfo(sprite))
        result = -49858;
    else
        sprite->renderInfo[index].renderMethod = method;
    return result;
}
