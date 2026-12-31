/* 0x1002ce40 _t3dParseBinaryHierarchicalSpriteInst (our name, after _t3dParseBinaryLightInst and its like; the Mac client has this
   code inside _t3dReadBinaryWorldObject): fragment type 0x11, a hierarchical sprite. Gives the sprite from t3dCreateHierarchicalSprite 0x10017cd0, 0
   when that gives none. */
#include "WorldFile.h"

typedef struct BinaryHierarchicalSpriteInst {
    int tag;
    int definition;                     /* 0x04 */
} BinaryHierarchicalSpriteInst;

T3D_OBJECT* __cdecl t3dCreateHierarchicalSprite(T3D_WORLD* world, void* definition, void* volume);   /* 0x10017cd0 */

T3D_OBJECT* __cdecl _t3dParseBinaryHierarchicalSpriteInst(T3D_BINARYLOADCONTEXT* file)   /* 0x1002ce40 */
{
    BinaryHierarchicalSpriteInst* fragment = (BinaryHierarchicalSpriteInst*)file->fragment;
    void* definition = getReference(file, fragment->definition);
    /* 2 or 3 in the place of a volume: it gets a copy of the default instance's, and its clouds are not drawn; with 3 they also stay when the
       world's objects are flushed */
    T3D_OBJECT* sprite = t3dCreateHierarchicalSprite(file->world, definition, (void*)((file->loadFlags != 0) | 2));

    if (sprite) {
        setFragmentTag(file, sprite, fragment->tag);
        if (file->loadFlags)
            sprite->flags |= 0x10;
    }
    return sprite;
}
