/* 0x10010b20 t3dGetBMInfoTag: copies a bitmap's tag to `tag`, which must have room for it, or an empty text without one; always 0. */
#include "Bminfo.h"

extern "C" int __cdecl t3dGetBMInfoTag(T3D_tagBMINFO** info, char* tag)   /* 0x10010b20 */
{
    if (!(*info)->tag) {
        *tag = 0;
        return 0;
    }
    strcpy(tag, (*info)->tag);
    return 0;
}
