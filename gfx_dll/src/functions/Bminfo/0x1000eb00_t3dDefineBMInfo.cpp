/* 0x1000eb00 t3dDefineBMInfo: a bitmap of one file, without smaller levels, as t3dDefineBMInfoMIPMapped 0x1000edd0 makes it. Gives its
   place in the world's list, NULL when something else has the tag or the file can't be found or loaded. */
#include "Bminfo.h"

extern "C" T3D_tagBMINFO** __cdecl t3dDefineBMInfoMIPMapped(T3D_WORLD* world, T3D_tagBMINFO* memory, const char* tag,
    unsigned int count, char** names, FastFilePack* pack, int bMipMapped);   /* 0x1000edd0 */

extern "C" T3D_tagBMINFO** __cdecl t3dDefineBMInfo(T3D_WORLD* world, const char* tag, char* name, FastFilePack* pack)   /* 0x1000eb00 */
{
    return t3dDefineBMInfoMIPMapped(world, 0, tag, 1, &name, pack, 0);
}
