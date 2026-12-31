/* 0x100225d0 t3dSetSpriteCenterOffset: sets the center offset of a sprite of any kind. Gives 0, also for a kind that has none, where
   nothing happens (no sprite (0), a blit sprite, a particle cloud definition or a string sprite); -49858 for any other type, such as a
   simple sprite (6) or a particle cloud (0x4d).
   Each kind leaves the switch through a label of its own; with a common one the compiler merges their copies, which the DLL has not. */
#include "Sprite.h"

int __cdecl t3dSetSpriteCenterOffset(T3D_OBJECT* sprite, T3D_XYZ* offset)   /* 0x100225d0 */
{
    int result = 0;

    switch (sprite->type) {
    case 0:
    case 0x08:
    case 0x4c:
    case 0x51:
        goto leave2D;
    case 0x0a:
        ((Sprite2D*)sprite)->centerOffset = *offset;
        goto leave2D;
    case 0x0c:
        ((Sprite3D*)sprite)->centerOffset = *offset;
        goto leave3D;
    case 0x48:
        ((S3D_DMSPRITEINSTANCE*)sprite)->centerOffset = *offset;
        goto leaveDM;
    case 0x12:
        ((CompositeSprite*)sprite)->centerOffset = *offset;
        goto leaveComposite;
    case 0x14:
        ((T3D_HIERARCHICALSPRITEINSTANCE*)sprite)->centerOffset = *offset;
        goto leaveHierarchical;
    default:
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
