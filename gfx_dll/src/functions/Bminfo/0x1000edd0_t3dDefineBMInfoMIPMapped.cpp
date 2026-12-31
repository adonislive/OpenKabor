/* 0x1000edd0 t3dDefineBMInfoMIPMapped: a bitmap of the file names[0], in the world and its dictionary; a bitmap of that tag that is
   there already is given back. Gives its place in the world's list, NULL when something else has the tag or the file can't be found or
   loaded. The names after the first are no smaller levels, as the function's name would have it, but what lies over the picture:
   a second name with _LAYER or _DETAIL gives the bitmap a detail texture (the number after _DETAIL_: how often it repeats). With _LAYER
   the tag is not the one given, but that name and names[0] together, both without their endings; when the two are the same, it is that
   name, and there is no detail texture. Another second name makes a detail palette of the names after it: "number, repeat, number, name"
   each, the first number not used, the character after the last comma left out. bMipMapped goes on to _t3dLoadBMInfo 0x1000f9d0; the
   detail textures are loaded with 1. With memory the tag and the file name are put after the record. The first call reads TextureQuality
   from eqclient.ini and empties the list of textures on the card; 1 to 3 are meant, but the test for another value is never true: the
   DLL's own mistake. There is room for 16 detail palettes, for 63 characters of a name (also of the one put together for _LAYER) and for
   127 of a palette's line, and none of that is tested; a palette whose file cannot be loaded is read through a NULL pointer; and when the
   bitmap itself cannot be loaded then, its palette stays in the list and points to a record that is gone: the DLL's own mistakes too.
   Four forms here stand for something of the original that is not known:
   - _CreateAndLoadBMInfo is declared with `...`: the direct call to a variadic function flushes the pending `add esp, 4` of atoi
     before it, as in the DLL.
   - the dead `if (!info) goto done;` after the last free gives the success return a second edge, so that it is placed after the
     final `return 0`, as in the DLL.
   - the _LAYER branch reaches its call by `goto layer` into an `else if (0)` after the _DETAIL part. The DLL's registers for that
     call (names[1], pack, world in eax, ecx, edx) are those of a copy standing after the _DETAIL call in the source; the block is
     still placed in the _LAYER branch (picks follow the source's blocks; a target is pulled up behind a jump).
   - `unused` is never used and makes no code. Its 22 field reads raise the numbers c2 gives the later values by 0x40 (that count
     moves in steps of 0x20), so the palette entry's g_iDetailPaletteInfo * 0x514 is numbered 0x41c instead of 0x3dc and the second palette
     loop's address comes out as the DLL's `lea ecx, [esi + ecx + ...]`. With one step it is
     0x3fc and base and index stay swapped. */
#include "Bminfo.h"
#include <stdlib.h>

extern "C" {
extern int g_iTextureQuality;                                                                               /* 0x100da1a8 */
T3D_tagBMINFO* __cdecl _CreateAndLoadBMInfo(T3D_WORLD* world, FastFilePack* pack, const char* name, ...);   /* 0x1000ebb0; why `...`: above */
int __cdecl _t3dLoadBMInfo(T3D_WORLD* world, T3D_tagBMINFO* info, int bMipMapped, int bDataOnly);           /* 0x1000f9d0 */
int __cdecl _t3dVerifyBMInfoFileList(T3D_WORLD* world, T3D_tagBMINFO* info);                                /* 0x10010b90 */
}

extern "C" T3D_tagBMINFO** __cdecl t3dDefineBMInfoMIPMapped(T3D_WORLD* world, T3D_tagBMINFO* memory, const char* tag,
    unsigned int count, char** names, FastFilePack* pack, int bMipMapped)   /* 0x1000edd0 */
{
    static int bFirstTime = 1;              /* 0x100da1ac */
    int isLayer;
    T3D_tagBMINFO* info;
    T3D_tagBMINFO* map;
    char* end;
    char* p;
    char* number;
    unsigned int k;
    int repeatAt, numberAt, numberEnd;      /* places of the parts of a line between its commas */
    int repeat;
    int unused;
    char layer[64];
    char quality[32];
    char line[128];

    if (bFirstTime == 1) {
        bFirstTime = 0;
        GetPrivateProfileStringA("Defaults", "TextureQuality", "*NULL*", quality, 32, ".\\eqclient.ini");
        if (quality[0] == '*') {
            g_iTextureQuality = 1;
            WritePrivateProfileStringA("Defaults", "TextureQuality", "1", ".\\eqclient.ini");
        } else {
            g_iTextureQuality = atoi(quality);
            if (g_iTextureQuality < 1 && g_iTextureQuality > 3)
                g_iTextureQuality = 1;
        }
        s_iMaxLoadedD3DT8s = 0;
        memset(s_aLoadedD3DT8, 0, sizeof(s_aLoadedD3DT8));
    }
    isLayer = 0;
    if (count > 1 && (p = strstr(names[1], "_LAYER")) != 0) {
        strncpy(layer, names[1], p - names[1]);
        layer[p - names[1]] = 0;
        if (strcmp(layer, names[0]) == 0) {
            isLayer = 1;
            tag = layer;
        } else {
            if (layer[strlen(layer) - 4] == '.')
                layer[strlen(layer) - 4] = 0;
            strcat(layer, names[0]);
            if (layer[strlen(layer) - 4] == '.')
                layer[strlen(layer) - 4] = 0;
            tag = layer;
        }
    }
    info = (T3D_tagBMINFO*)t3dGetPointerFromDictionary(world, tag);
    if (!info) {
    if (count) {
        if (memory)
            info = memory;
        else {
            info = (T3D_tagBMINFO*)t3dAllocateMemory(sizeof(T3D_tagBMINFO));
            if (!info)
                return 0;
        }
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
        info->detailScale = 0;
        info->bTintDetail = 0;
        info->bDetailPalette = 0;
        info->detailPalette = -1;
        if (memory)
            info->flags |= 0x20;
        end = (char*)(info + 1);
        if (memory) {
            if (tag) {
                info->tag = end;
                end += strlen(tag) + 1;
                strcpy(info->tag, tag);
            } else
                info->tag = 0;
        } else {
            info->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
            if (!info->tag) {
                t3dFreeMemory(info);
                return 0;
            }
            strcpy(info->tag, tag);
        }
        if (count > 1) {
            p = strstr(names[1], "_LAYER");
            if (p) {
                *p = 0;
                if (!isLayer) {
                    if ((names[0][5] == 's' || names[0][5] == 'S') && (names[0][6] == 'k' || names[0][6] == 'K'))
                        info->bTintDetail = 1;
                    goto layer;
                }
            } else {
                p = strstr(names[1], "_DETAIL");
                if (p) {
                    *p = 0;
                    repeat = atoi(p + 8);
                    info->detail = _CreateAndLoadBMInfo(world, pack, names[1], 1, 0, 1);
                    info->detailType = 3;
                    info->detailScale = repeat;
                } else if (0) {
layer:
                    info->detail = _CreateAndLoadBMInfo(world, pack, names[1], 1, 0, 1);
                    info->detailType = 2;
                } else if (!isLayer) {
                    unused = (int)info->flags + (int)info->shareCount + (int)info->extraLevels + (int)info->palette +
                        (int)info->texture + (int)info->field_40 + (int)info->polygons + (int)info->transPolygons +
                        (int)info->translPolygons + (int)info->bUsed + (int)info->nextUsed;
                    unused += (int)info->type + (int)info->imageData + (int)info->imageDataSize + (int)info->opaquePolys +
                        (int)info->chromaPolys + (int)info->alphaPolys + (int)info->field_64 + (int)info->bCached +
                        (int)info->previous + (int)info->next + (int)info->detailScale;
                    info->bDetailPalette = 1;
                    info->detailPalette = g_iDetailPaletteInfo;
                    strcpy(g_DetailPaletteInfo[g_iDetailPaletteInfo].name, names[1]);
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].count = count - 2;
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].width = -1;
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].height = -1;
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].map = 0;
                    for (k = 2; k < count; k++) {
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].field_44 = 0;
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].scale = 1;
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].name[0] = 0;
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].texture = 0;
                        strcpy(line, names[k]);
                        repeatAt = strcspn(line, ",");
                        line[repeatAt] = 0;
                        repeatAt++;
                        numberAt = strcspn(line + repeatAt, ",") + repeatAt;
                        line[numberAt] = 0;
                        numberAt++;
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].scale = atoi(line + repeatAt);
                        number = line + numberAt;
                        numberEnd = strcspn(number, ",") + numberAt;
                        line[numberEnd] = 0;
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].field_44 = atoi(number);
                        strcpy(g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k - 2].name, line + numberEnd + 2);
                    }
                    map = _CreateAndLoadBMInfo(world, pack, g_DetailPaletteInfo[g_iDetailPaletteInfo].name, 0, 1, 0);
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].width = map->width;
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].height = map->height;
                    g_DetailPaletteInfo[g_iDetailPaletteInfo].map = (unsigned char*)map->imageData;
                    for (k = 0; k < g_DetailPaletteInfo[g_iDetailPaletteInfo].count; k++) {
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k].texture = _CreateAndLoadBMInfo(world, pack,
                            g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k].name, 1, 0, 0);
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k].texture->detail = info;
                        g_DetailPaletteInfo[g_iDetailPaletteInfo].details[k].texture->detailType = 1;
                    }
                    g_DetailPaletteInfo[g_iDetailPaletteInfo++].texture = info;
                }
            }
        }
        if (memory) {
            info->fileName = end;
            strcpy(info->fileName, names[0]);
        } else {
            info->fileName = (char*)t3dAllocateMemory(strlen(names[0]) + 1);
            if (!info->fileName)
                goto fail;
            strcpy(info->fileName, names[0]);
        }
        if ((pack || !_t3dVerifyBMInfoFileList(world, info))
            && (!_t3dgGlobals.device.type || !_t3dLoadBMInfo(world, info, bMipMapped, 0))
            && !_t3dAddItemToList(world, info)) {
            if (!t3dAddEntryToDictionary(world, info))
                goto done;
            _t3dRemoveItemFromList(world, info);
        }
    }
    if (memory) {
        if (!info)
            return 0;
        if (info->palette)
            t3dFreeMemory(info->palette);
        if (info->imageData)
            t3dFreeMemory(info->imageData);
        if (info->texture) {
            info->texture->Release();
            info->texture = 0;
        }
        if (!info->textures)
            return 0;
        if (info->textures[5])
            info->textures[5]->Release();
        if (info->textures[4])
            info->textures[4]->Release();
        if (info->textures[3])
            info->textures[3]->Release();
        if (info->textures[2])
            info->textures[2]->Release();
        if (info->textures[1])
            info->textures[1]->Release();
        if (info->textures[0])
            info->textures[0]->Release();
        info->textures[5] = 0;
        info->textures[4] = 0;
        info->textures[3] = 0;
        info->textures[2] = 0;
        info->textures[1] = 0;
        info->textures[0] = 0;
        t3dFreeMemory(info->textures);
        info->textures = 0;
        return 0;
    }
fail:
    if (!info)
        return 0;
    if (info->extraLevels && !(info->flags & 0x80000000)) {
        t3dFreeMemory(*(char**)info->fileName);
        if (info->fileName)
            t3dFreeMemory(info->fileName);
    } else if (info->fileName)
        t3dFreeMemory(info->fileName);
    if (info->tag)
        t3dFreeMemory(info->tag);
    if (info->palette)
        t3dFreeMemory(info->palette);
    if (info->imageData)
        t3dFreeMemory(info->imageData);
    if (info->texture) {
        info->texture->Release();
        info->texture = 0;
    }
    if (info->textures) {
        if (info->textures[5])
            info->textures[5]->Release();
        if (info->textures[4])
            info->textures[4]->Release();
        if (info->textures[3])
            info->textures[3]->Release();
        if (info->textures[2])
            info->textures[2]->Release();
        if (info->textures[1])
            info->textures[1]->Release();
        if (info->textures[0])
            info->textures[0]->Release();
        info->textures[5] = 0;
        info->textures[4] = 0;
        info->textures[3] = 0;
        info->textures[2] = 0;
        info->textures[1] = 0;
        info->textures[0] = 0;
        t3dFreeMemory(info->textures);
        info->textures = 0;
    }
    t3dFreeMemory(info);
    if (!info)
        goto done;
    } else if (info->type == 0x1b)
        return (T3D_tagBMINFO**)&world->bmInfoList[info->number];
    return 0;
done:
    return (T3D_tagBMINFO**)&world->bmInfoList[info->number];
}
