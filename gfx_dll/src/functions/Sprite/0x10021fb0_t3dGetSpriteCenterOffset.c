/* 0x10021fb0 t3dGetSpriteCenterOffset: puts the center offset of a sprite of any kind into *offset: how far its middle is from the place
   of its actor. It is 0, 0, 0 for a kind that has none: no sprite (0), a blit sprite, a particle cloud definition or a string sprite.
   Gives 0, or -49858 and an offset of 0, 0, 0 for any other type, such as a simple sprite (6) or a particle cloud (0x4d).
   Each kind leaves the switch through a label of its own; with a common one the compiler merges their copies, which the DLL has not. */
#include "Sprite.h"

int __cdecl t3dGetSpriteCenterOffset(T3D_OBJECT* sprite, T3D_XYZ* offset)   /* 0x10021fb0 */
{
    int result = 0;

    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        offset->x = 0.0f;
        offset->y = 0.0f;
        offset->z = 0.0f;
        goto leave2D;
    case 0x0a:
        *offset = ((Sprite2D*)sprite)->centerOffset;
        goto leave2D;
    case 0x0c:
        *offset = ((Sprite3D*)sprite)->centerOffset;
        goto leave3D;
    case 0x48:
        *offset = ((S3D_DMSPRITEINSTANCE*)sprite)->centerOffset;
        goto leaveDM;
    case 0x12:
        *offset = ((CompositeSprite*)sprite)->centerOffset;
        goto leaveComposite;
    case 0x14:
        *offset = ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset;
        goto leaveHierarchical;
    default:
        offset->x = 0.0f;
        offset->y = 0.0f;
        offset->z = 0.0f;
        result = -49858;
        break;
    }
leaveHierarchical:
leaveComposite:
leaveDM:
leave3D:
leave2D:
    return result;
}
