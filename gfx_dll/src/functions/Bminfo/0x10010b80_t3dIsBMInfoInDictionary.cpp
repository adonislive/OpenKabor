/* 0x10010b80 t3dIsBMInfoInDictionary: 1 when a bitmap's tag is in the dictionary, else 0. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl t3dIsBMInfoInDictionary(T3D_tagBMINFO** info)   /* 0x10010b80 */
{
    return (*info)->flags & 1;
}
