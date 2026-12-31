/* 0x10022700 s3dCalcSimpleSpriteDefAllocSize: how many bytes t3dDefineSimpleSprite 0x10022730 needs for a definition with so many
   frames, its default instance and its tag. */
#include "Ssprite.h"

unsigned int __cdecl s3dCalcSimpleSpriteDefAllocSize(const char* tag, unsigned int numFrames)   /* 0x10022700 */
{
    unsigned int size;

    size = sizeof(SimpleSpriteDefinition) + numFrames * sizeof(struct T3D_tagBMINFO**) + sizeof(SimpleSprite);
    if (tag)
        size += strlen(tag) + 1;
    return size;
}
