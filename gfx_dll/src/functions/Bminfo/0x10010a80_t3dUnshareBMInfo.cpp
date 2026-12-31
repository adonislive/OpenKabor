/* 0x10010a80 t3dUnshareBMInfo: one user fewer; the bitmap stays, also without any. Always 0. */
#include "Bminfo.h"

extern "C" int __cdecl t3dUnshareBMInfo(T3D_tagBMINFO** info)   /* 0x10010a80 */
{
    (*info)->shareCount--;
    return 0;
}
