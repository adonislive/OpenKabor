/* 0x10010b00 t3dGetBMInfoTagLength: the length of a bitmap's tag; 0 without one. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl t3dGetBMInfoTagLength(T3D_tagBMINFO** info)   /* 0x10010b00 */
{
    if (!(*info)->tag)
        return 0;
    return strlen((*info)->tag);
}
