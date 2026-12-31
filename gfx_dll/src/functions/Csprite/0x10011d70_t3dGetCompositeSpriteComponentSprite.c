/* 0x10011d70 t3dGetCompositeSpriteComponentSprite: the 3D sprite of one component (from 0) of a composite sprite. For a component
   without one, or when there is no such component, it is the object that stands for no sprite (type 0). */
#include "Csprite.h"

T3D_OBJECT* __cdecl t3dGetCompositeSpriteComponentSprite(CompositeSprite* sprite, unsigned int index)   /* 0x10011d70 */
{
    if (index >= sprite->definition->numComponents)
        return (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
    return sprite->components[index].sprite;
}
