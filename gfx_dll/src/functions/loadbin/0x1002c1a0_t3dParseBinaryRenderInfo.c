/* 0x1002c1a0 _t3dParseBinaryRenderInfo: reads how a surface is drawn, at *at, and moves *at behind it. Gives 0, or -49858 for
   texture coordinates of more than 100 MB. */
#include <string.h>
#include "t3dParseBinaryRenderInfo.h"

typedef struct BinaryRenderInfo {
    int renderMethod;
    unsigned int flags;                 /* 0x04: 1, 2, 4, 8, 0x10, 0x20: what is in data; 0x40: two-sided */
    char data[1];                       /* 0x08: 1: the pen, 2: the constant intensity, 4: the ambient scaler, 8: the simple sprite, 0x10: where the
                                           texture begins and its two axes, 0x20: how many texture coordinates, and the coordinates */
} BinaryRenderInfo;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */

int __cdecl _t3dParseBinaryRenderInfo(T3D_BINARYLOADCONTEXT* file, char** at, T3D_RENDERINFO* to)   /* 0x1002c1a0 */
{
    BinaryRenderInfo* from = (BinaryRenderInfo*)*at;
    char* data = from->data;
    unsigned int count, size;
    int error = 0;

    memset(to, 0, sizeof(*to));
    to->type = 0x37;
    to->kind = 0;
    to->renderMethod = from->renderMethod;
    if (from->flags & 1) {
        to->pen = *data;
        data += 4;
    }
    if (from->flags & 2) {
        to->constantIntensity = *(float*)data;
        data += 4;
    }
    if (from->flags & 4) {
        to->ambientScaler = *(float*)data;
        data += 4;
    }
    if (from->flags & 8) {
        to->simpleSprite = getReference(file, *(int*)data);
        data += 4;
    }
    if (from->flags & 0x10) {
        to->uvOrigin = *(T3D_XYZ*)data;
        data += 12;
        to->uAxis = *(T3D_XYZ*)data;
        data += 12;
        to->vAxis = *(T3D_XYZ*)data;
        data += 12;
    }
    if (from->flags & 0x20) {
        count = *(unsigned int*)data;
        data += 4;
        size = count * 8;
        to->uvList = (float*)t3dAllocateMemory(size);
        if (!to->uvList) {
            error = -49858;
            goto done;
        }
        memcpy(to->uvList, data, size);
        data += size;
    }
    to->twoSided = (from->flags >> 6) & 1;
done:
    *at = data;
    return error;
}
