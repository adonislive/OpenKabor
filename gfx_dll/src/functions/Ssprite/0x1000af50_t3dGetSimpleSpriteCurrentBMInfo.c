/* 0x1000af50 t3dGetSimpleSpriteCurrentBMInfo: the frame that a simple sprite shows: the place of its bitmap in the world's bmInfoList.
   t3dGet3DSpriteCollisionVolume has the same code; the linker kept one copy. */
#include "Ssprite.h"

struct T3D_tagBMINFO** __cdecl t3dGetSimpleSpriteCurrentBMInfo(SimpleSprite* sprite)   /* 0x1000af50 */
{
    return sprite->currentBMInfo;
}
