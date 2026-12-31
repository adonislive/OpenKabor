/* 0x1002caf0 _t3dParseBinaryCompositeSpriteInst (our name, after _t3dParseBinaryLightInst and its like; the Mac client has this code
   inside _t3dReadBinaryWorldObject): fragment type 0x0F, a composite sprite. Gives the sprite from t3dCreateCompositeSprite 0x10011730, 0 when that
   gives none. */
#include "WorldFile.h"

typedef struct BinaryCompositeSpriteInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryCompositeSpriteInst;

T3D_OBJECT* __cdecl t3dCreateCompositeSprite(T3D_WORLD* world, void* definition, void* volume);   /* 0x10011730 */

T3D_OBJECT* __cdecl _t3dParseBinaryCompositeSpriteInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002caf0 */
{
    BinaryCompositeSpriteInst* fragment = (BinaryCompositeSpriteInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* sprite = t3dCreateCompositeSprite(file->world, definition, 0);

    if (sprite) {
        setFragmentTag(file, sprite, fragment->tag);
        if (file->loadFlags)
            sprite->flags |= 0x10;
    }
    return sprite;
}
