/* 0x10022a10 t3dGetSimpleSpriteDefinitionBMInfoList: copies the frames of a simple sprite definition to bmInfoList, which must have room
   for all of them (t3dGetSimpleSpriteDefinitionNumFrames 0x1000af50). Each is the place of a bitmap in the world's bmInfoList. Gives 0. */
#include "Ssprite.h"

int __cdecl t3dGetSimpleSpriteDefinitionBMInfoList(SimpleSpriteDefinition* definition, struct T3D_tagBMINFO*** bmInfoList)   /* 0x10022a10 */
{
    memcpy(bmInfoList, definition->bmInfoList, definition->numFrames * sizeof(struct T3D_tagBMINFO**));
    return 0;
}
