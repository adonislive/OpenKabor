/* 0x10010a70 t3dShareBMInfo: one user more; always 0. */
#include "Bminfo.h"

extern "C" int __cdecl t3dShareBMInfo(T3D_tagBMINFO** info)   /* 0x10010a70 */
{
    (*info)->shareCount++;
    return 0;
}
