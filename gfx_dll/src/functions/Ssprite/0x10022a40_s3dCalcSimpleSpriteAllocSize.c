/* 0x10022a40 s3dCalcSimpleSpriteAllocSize: how many bytes t3dCreateSimpleSprite 0x10022a60 needs for a simple sprite and its tag. */
#include "Ssprite.h"

unsigned int __cdecl s3dCalcSimpleSpriteAllocSize(const char* tag)   /* 0x10022a40 */
{
    unsigned int size;

    size = sizeof(SimpleSprite);
    if (tag)
        size += strlen(tag) + 1;
    return size;
}
