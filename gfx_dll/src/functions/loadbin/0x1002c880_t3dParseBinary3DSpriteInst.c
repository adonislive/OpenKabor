/* 0x1002c880 _t3dParseBinary3DSpriteInst (our name, after _t3dParseBinaryLightInst and its like; the Mac client has this code inside
   _t3dReadBinaryWorldObject): fragment type 9, a 3D sprite. Gives the sprite from t3dCreate3DSprite 0x1000a2b0, 0 when that gives none. */
#include "WorldFile.h"

typedef struct Binary3DSpriteInst {
    int tag;
    int definition;                     /* 0x04 */
} Binary3DSpriteInst;

T3D_OBJECT* __cdecl t3dCreate3DSprite(T3D_WORLD* world, void* definition, void* volume);   /* 0x1000a2b0 */

T3D_OBJECT* __cdecl _t3dParseBinary3DSpriteInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002c880 */
{
    Binary3DSpriteInst* fragment = (Binary3DSpriteInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    T3D_OBJECT* sprite = t3dCreate3DSprite(file->world, definition, 0);

    if (sprite) {
        setFragmentTag(file, sprite, fragment->tag);
        if (file->loadFlags)
            sprite->flags |= 0x10;
    }
    return sprite;
}
