/* 0x1002c380 _t3dParseBinaryBlitSpriteDef (our name, after _t3dParseBinaryLightDef and its like; the Mac client has this code inside
   _t3dReadBinaryWorldObject): fragment type 0x26, a blit sprite's definition. Gives the definition from t3dDefineBlitSprite 0x10010e70, 0 when that
   gives none. */
#include "WorldFile.h"
#include "BSprite.h"

typedef struct BinaryBlitSpriteDef {
    int tag;
    unsigned int flags;                 /* 0x04: by its place, as in the other fragments; not used here, and 0 in all of the game's files */
    int simpleSprite;                   /* 0x08 */
    int renderMethod;                   /* 0x0C */
} BinaryBlitSpriteDef;

BlitSpriteDefinition* __cdecl t3dDefineBlitSprite(T3D_WORLD* world, const char* tag, unsigned int method, void* simpleSprite);   /* 0x10010e70 */

BlitSpriteDefinition* __cdecl _t3dParseBinaryBlitSpriteDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002c380 */
{
    BinaryBlitSpriteDef* fragment = (BinaryBlitSpriteDef*)file->fragment;
    void* sprite = getReference(file, fragment->simpleSprite);
    BlitSpriteDefinition* definition = t3dDefineBlitSprite(file->world, getFragmentTag(file, fragment->tag), fragment->renderMethod, sprite);

    if (definition && file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
    }
    return definition;
}
