/* 0x10010a90 t3dGetBMInfoNumShares: how many users a bitmap has. */
#include "Bminfo.h"

extern "C" int __cdecl t3dGetBMInfoNumShares(T3D_tagBMINFO** info)   /* 0x10010a90 */
{
    return (*info)->shareCount;
}
