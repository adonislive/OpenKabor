/* 0x10010d50 t3dUnlockBMInfoSurface: after the writing; always 0. */
#include "Bminfo.h"

extern "C" int __cdecl t3dUnlockBMInfoSurface(T3D_tagBMINFO* info)   /* 0x10010d50 */
{
    info->texture->UnlockRect(0);
    return 0;
}
