/* 0x10010af0 t3dGetBMInfoImageData: a bitmap's picture in memory; NULL once it is on the card. */
#include "Bminfo.h"

extern "C" void* __cdecl t3dGetBMInfoImageData(T3D_tagBMINFO** info)   /* 0x10010af0 */
{
    return (*info)->imageData;
}
