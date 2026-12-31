/* 0x10011da0 t3dSetCompositeSpriteComponentSprite: gives one component (from 0) of a composite sprite another 3D sprite, or none (0).
   The old one has one user less, but is not freed; the new one has one more. Gives 0, or -49858 when there is no such component. Any
   other kind of sprite is put in too, and then DebugBreak is called. */
#include "Csprite.h"

int __cdecl t3dSetCompositeSpriteComponentSprite(CompositeSprite* sprite, unsigned int index, T3D_OBJECT* object)   /* 0x10011da0 */
{
    int result = 0;

    if (index >= sprite->definition->numComponents)
        result = -49858;
    else {
        switch (sprite->components[index].sprite->type) {
        case 0x00:
            break;
        case 0x0c:
            t3dUnshareObject(sprite->components[index].sprite);
            break;
        default:
            DebugBreak();
        }
        if (!object)
            object = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
        sprite->components[index].sprite = object;
        switch (object->type) {
        case 0x00:
            break;
        case 0x0c:
            t3dShareObject(object);
            break;
        default:
            DebugBreak();
        }
    }
    return result;
}
