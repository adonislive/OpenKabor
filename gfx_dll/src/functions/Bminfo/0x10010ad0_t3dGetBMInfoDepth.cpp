/* 0x10010ad0 t3dGetBMInfoDepth: the bits of each pixel, or a number for the kind of picture (T3dbminfo.h). */
#include "Bminfo.h"

extern "C" int __cdecl t3dGetBMInfoDepth(T3D_tagBMINFO** info)   /* 0x10010ad0 */
{
    return (*info)->depth;
}
