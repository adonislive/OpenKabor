/* 0x1002c2f0 _t3dParseBinary2DSpriteInst (our name, after _t3dParseBinaryLightInst and its like; the Mac client has this code inside
   _t3dReadBinaryWorldObject): fragment type 7, a 2D sprite. Gives the sprite from t3dCreate2DSprite 0x10009750, 0 when that gives none. */
#include "WorldFile.h"

typedef struct Binary2DSpriteInst {
    int tag;
    int definition;                     /* 0x04 */
} Binary2DSpriteInst;

T3D_OBJECT* __cdecl t3dCreate2DSprite(T3D_WORLD* world, void* definition, void* volume);   /* 0x10009750 */

T3D_OBJECT* __cdecl _t3dParseBinary2DSpriteInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002c2f0 */
{
    Binary2DSpriteInst* fragment = (Binary2DSpriteInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* sprite = t3dCreate2DSprite(file->world, definition, 0);

    if (sprite) {
        setFragmentTag(file, sprite, fragment->tag);
        if (file->loadFlags)
            sprite->flags |= 0x10;
    }
    return sprite;
}
