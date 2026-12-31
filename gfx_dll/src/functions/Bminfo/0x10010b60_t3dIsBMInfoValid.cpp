/* 0x10010b60 t3dIsBMInfoValid: 0 for a bitmap (type 0x1b), else -49858. */
#include "Bminfo.h"

extern "C" int __cdecl t3dIsBMInfoValid(T3D_tagBMINFO** info)   /* 0x10010b60 */
{
    int result = 0;

    if ((*info)->type != 0x1b)
        result = -49858;
    return result;
}
