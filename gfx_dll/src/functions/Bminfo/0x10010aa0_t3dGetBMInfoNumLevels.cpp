/* 0x10010aa0 t3dGetBMInfoNumLevels: how many levels a bitmap has, the picture itself among them: always 1, as nothing sets extraLevels to
   anything but 0. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl t3dGetBMInfoNumLevels(T3D_tagBMINFO** info)   /* 0x10010aa0 */
{
    return (*info)->extraLevels + 1;
}
