/* 0x1000f820 t3dDefineBMInfoWithTextureSurface: a bitmap of no file, with an empty texture of that size (16 bits, one level) to draw
   into. A bitmap of the tag that is already there is given back. Gives its place in the world's list, NULL when something else has the
   tag or Direct3D can't make the texture. There is one return, and every failure sets result itself: with a second return the compiler no
   longer copies the end into each path, and the registers change. */
#include "Bminfo.h"

extern "C" T3D_tagBMINFO** __cdecl t3dDefineBMInfoWithTextureSurface(T3D_WORLD* world, const char* tag, unsigned int width,
    unsigned int height)   /* 0x1000f820 */
{
    T3D_tagBMINFO* info = (T3D_tagBMINFO*)t3dGetPointerFromDictionary(world, tag);
    T3D_tagBMINFO** result;

    if (!info) {
        info = (T3D_tagBMINFO*)t3dAllocateMemory(sizeof(T3D_tagBMINFO));
        if (info) {
            info->width = width;
            info->height = height;
            info->type = 0x1b;
            info->flags = 0;
            info->shareCount = 0;
            info->packFile = 0;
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
            info->imageDataSize = 0;
            info->imageData = 0;
            info->tag = 0;
            info->fileName = 0;
            info->extraLevels = 0;
            info->depth = 16;
            info->detail = 0;
            info->detailType = 0;
            info->detailScale = 0;
            info->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
            if (!info->tag) {
                t3dFreeMemory(info);
                result = 0;
            } else {
                strcpy(info->tag, tag);
                if (D3DXCreateTexture(_t3dgGlobals.device.pD3DDevice8, info->width, info->height, 1, 0, D3DFMT_A1R5G5B5,
                        D3DPOOL_MANAGED, &info->texture) < 0) {
                    t3dFreeMemory(info->tag);
                    t3dFreeMemory(info);
                    result = 0;
                } else if (_t3dAddItemToList(world, info)) {
                    info->texture->Release();
                    info->texture = 0;
                    t3dFreeMemory(info->tag);
                    t3dFreeMemory(info);
                    result = 0;
                } else if (t3dAddEntryToDictionary(world, info)) {
                    _t3dRemoveItemFromList(world, info);
                    info->texture->Release();
                    info->texture = 0;
                    t3dFreeMemory(info->tag);
                    t3dFreeMemory(info);
                    result = 0;
                } else
                    result = (T3D_tagBMINFO**)&world->bmInfoList[info->number];
            }
        } else
            result = 0;
    } else if (info->type == 0x1b)
        result = (T3D_tagBMINFO**)&world->bmInfoList[info->number];
    else
        result = 0;
    return result;
}
