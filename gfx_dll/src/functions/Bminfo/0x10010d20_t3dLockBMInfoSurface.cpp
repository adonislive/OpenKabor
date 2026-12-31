/* 0x10010d20 t3dLockBMInfoSurface: the first level of the bitmap's texture, to write to; gives 0, or -49858 when Direct3D can't lock it. */
#include "Bminfo.h"

extern "C" int __cdecl t3dLockBMInfoSurface(T3D_tagBMINFO* info, D3DLOCKED_RECT* locked)   /* 0x10010d20 */
{
    return info->texture->LockRect(0, locked, NULL, 0) < 0 ? -49858 : 0;
}
