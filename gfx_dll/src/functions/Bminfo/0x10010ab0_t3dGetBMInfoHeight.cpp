/* 0x10010ab0 t3dGetBMInfoHeight: the height of a bitmap's picture. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl t3dGetBMInfoHeight(T3D_tagBMINFO** info)   /* 0x10010ab0 */
{
    return (*info)->height;
}
