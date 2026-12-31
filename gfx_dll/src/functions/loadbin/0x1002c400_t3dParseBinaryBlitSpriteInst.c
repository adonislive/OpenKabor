/* 0x1002c400 _t3dParseBinaryBlitSpriteInst (our name, after _t3dParseBinaryLightInst and its like; the Mac client has this code inside
   _t3dReadBinaryWorldObject): fragment type 0x27, a blit sprite. Gives the sprite from t3dCreateBlitSprite 0x100110e0, 0 when that gives none. */
#include "WorldFile.h"

typedef struct BinaryBlitSpriteInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryBlitSpriteInst;

T3D_OBJECT* __cdecl t3dCreateBlitSprite(T3D_WORLD* world, void* definition);   /* 0x100110e0 */

T3D_OBJECT* __cdecl _t3dParseBinaryBlitSpriteInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002c400 */
{
    BinaryBlitSpriteInst* fragment = (BinaryBlitSpriteInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* sprite = t3dCreateBlitSprite(file->world, definition);

    if (sprite) {
        setFragmentTag(file, sprite, fragment->tag);
        if (file->loadFlags)
            sprite->flags |= 0x10;
    }
    return sprite;
}
