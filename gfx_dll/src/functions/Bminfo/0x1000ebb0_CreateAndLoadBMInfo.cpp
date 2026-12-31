/* 0x1000ebb0 _CreateAndLoadBMInfo: a bitmap of one file, loaded by _t3dLoadBMInfo 0x1000f9d0, which gets bMipMapped and bDataOnly. With
   inWorld 1 it is put in the world and its dictionary, unless something has that tag there already: that is given back, without a test
   that it is a bitmap. NULL when the picture can't be loaded (named as in the Mac and PPC clients, createTextureResource here before). */
#include "Bminfo.h"

extern "C" int __cdecl _t3dLoadBMInfo(T3D_WORLD* world, T3D_tagBMINFO* info, int bMipMapped, int bDataOnly);   /* 0x1000f9d0 */

extern "C" T3D_tagBMINFO* __cdecl _CreateAndLoadBMInfo(T3D_WORLD* world, FastFilePack* pack, const char* name,
    int bMipMapped, int bDataOnly, int inWorld)   /* 0x1000ebb0 */
{
    T3D_tagBMINFO* info;

    if (inWorld != 1 || (info = (T3D_tagBMINFO*)t3dGetPointerFromDictionary(world, name)) == 0) {
        info = (T3D_tagBMINFO*)t3dAllocateMemory(sizeof(T3D_tagBMINFO));
        if (!info)
            goto fail;
        info->type = 0x1b;
        info->packFile = pack;
        info->flags = 0;
        info->shareCount = 0;
        info->extraLevels = 0;
        info->palette = 0;
        info->texture = 0;
        info->textures = 0;
        info->field_40 = 0;
        info->polygons = 0;
        info->transPolygons = 0;
        info->translPolygons = 0;
        info->bUsed = 0;
        info->nextUsed = 0;
        info->bCached = 0;
        info->previous = 0;
        info->next = 0;
        info->opaquePolys = 0;
        info->chromaPolys = 0;
        info->alphaPolys = 0;
        info->field_64 = 0;
        info->imageDataSize = 0;
        info->imageData = 0;
        info->tag = 0;
        info->fileName = 0;
        info->detail = 0;
        info->detailType = 0;
        info->bTintDetail = 0;
        info->bDetailPalette = 0;
        info->detailPalette = -1;
        info->fileName = (char*)t3dAllocateMemory(strlen(name) + 1);
        if (!info->fileName) {
            t3dFreeMemory(info);
            return 0;
        }
        strcpy(info->fileName, name);
        if (inWorld == 1) {
            info->tag = (char*)t3dAllocateMemory(strlen(name) + 1);
            if (!info->tag) {
                t3dFreeMemory(info->fileName);
                t3dFreeMemory(info);
                return 0;
            }
            strcpy(info->tag, name);
        }
        if (_t3dLoadBMInfo(world, info, bMipMapped, bDataOnly)) {
            if (inWorld == 1)
                t3dFreeMemory(info->tag);
            t3dFreeMemory(info->fileName);
            t3dFreeMemory(info);
            return 0;
        }
        if (inWorld == 1) {
            if (_t3dAddItemToList(world, info)) {
                t3dFreeMemory(info->tag);
                t3dFreeMemory(info->fileName);
                t3dFreeMemory(info);
                return 0;
            }
            if (t3dAddEntryToDictionary(world, info)) {
                _t3dRemoveItemFromList(world, info);
                t3dFreeMemory(info->tag);
                t3dFreeMemory(info->fileName);
                t3dFreeMemory(info);
                goto fail;
            }
        }
    }
    return info;
fail:
    return 0;
}
