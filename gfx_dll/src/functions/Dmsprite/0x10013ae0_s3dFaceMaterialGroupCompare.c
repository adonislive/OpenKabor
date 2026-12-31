/* 0x10013ae0 s3dFaceMaterialGroupCompare (named as in the Mac and PPC clients): the order qsort gives both of s3dDefineDMSprite's
   material group lists, by material, then by first index. The clients have two compares with the same code, s3dFaceMaterialGroupCompare
   and s3dVertexMaterialGroupCompare; this DLL has one, used for both lists. */
#include "Dmsprite.h"

int __cdecl s3dFaceMaterialGroupCompare(const void* first, const void* second)   /* 0x10013ae0 */
{
    const DMMaterialGroup* a = (const DMMaterialGroup*)first;
    const DMMaterialGroup* b = (const DMMaterialGroup*)second;

    if (a->material < b->material)
        return -1;
    if (a->material > b->material)
        return 1;
    if (a->first < b->first)
        return -1;
    return b->first < a->first;
}
