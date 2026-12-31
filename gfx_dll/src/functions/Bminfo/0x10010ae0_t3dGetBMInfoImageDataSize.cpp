/* 0x10010ae0 t3dGetBMInfoImageDataSize: how many bytes a bitmap's picture has; once it is on the card, those of its first level. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl t3dGetBMInfoImageDataSize(T3D_tagBMINFO** info)   /* 0x10010ae0 */
{
    return (*info)->imageDataSize;
}
