/* 0x1002f780 _t3dParseBinaryDMSpriteInst: fragment type 0x2D, a deformable mesh. Gives the sprite from s3dCreateDMSprite 0x100146a0, 0 when that
   gives none. */
#include "WorldFile.h"

typedef struct BinaryDMSpriteInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryDMSpriteInst;

T3D_OBJECT* __cdecl s3dCreateDMSprite(T3D_WORLD* world, void* definition, void* volume);   /* 0x100146a0 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMSpriteInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f780 */
{
    BinaryDMSpriteInst* fragment = (BinaryDMSpriteInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* sprite = s3dCreateDMSprite(file->world, definition, 0);

    if (sprite) {
        setFragmentTag(file, sprite, fragment->tag);
        if (file->loadFlags)
            sprite->flags |= 0x10;
    }
    return sprite;
}
