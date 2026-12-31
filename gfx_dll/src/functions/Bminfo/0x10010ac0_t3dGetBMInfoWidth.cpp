/* 0x10010ac0 t3dGetBMInfoWidth: the width of a bitmap's picture. */
#include "Bminfo.h"

extern "C" unsigned int __cdecl t3dGetBMInfoWidth(T3D_tagBMINFO** info)   /* 0x10010ac0 */
{
    return (*info)->width;
}
