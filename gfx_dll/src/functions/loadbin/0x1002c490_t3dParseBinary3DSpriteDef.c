/* 0x1002c490 _t3dParseBinary3DSpriteDef: fragment type 8, a 3D sprite's definition: its vertices, polygons and BSP tree. Gives the definition from
   _t3dDefine3DSprite 0x10009b10, 0 when that gives none. */
#include <string.h>
#include "t3dParseBinaryRenderInfo.h"
#include "3dsprite.h"

typedef struct Binary3DSpriteDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1, 2: what data begins with; 0x20: each vertex gets a normal (_t3dDefine3DSprite); 0x40: each
                                           polygon comes with its plane */
    unsigned int numVertices;           /* 0x08 */
    unsigned int numPolygons;           /* 0x0C */
    int collisionVolume;                /* 0x10 */
    char data[1];                       /* 0x14: 1: the center, 2: the radius; then the vertices and the polygons */
} Binary3DSpriteDef;

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
int __cdecl t3dCalculateNormalToPolygon(T3D_POLYGON* polygon);   /* 0x10016550 */
/* 0x10009b10 */
Sprite3DDefinition* __cdecl _t3dDefine3DSprite(T3D_WORLD* world, const char* tag, unsigned int vertexCount, T3D_XYZ* vertices,
    unsigned int polygonCount, T3D_POLYGON* polygons, int withNormals, T3D_XYZ* center, T3D_RENDERINFO* infos, void* volume, float radius);

Sprite3DDefinition* __cdecl _t3dParseBinary3DSpriteDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002c490 */
{
    Binary3DSpriteDef* fragment = (Binary3DSpriteDef*)file->fragment;
    char* data = fragment->data;
    void* volume;
    T3D_XYZ center;
    float radius;
    T3D_XYZ* vertices;
    T3D_RENDERINFO* infos;
    T3D_RENDERINFO* info;
    T3D_POLYGON* polygons;
    T3D_POLYGON* polygon;
    T3D_POLYGON* end;
    Sprite3DDefinition* definition;
    unsigned int i, number, size;

    if (fragment->collisionVolume)
        volume = getReference(file, fragment->collisionVolume);
    else
        volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
    if (fragment->flags & 1) {
        center = *(T3D_XYZ*)data;
        data += 12;
    } else
        memset(&center, 0, sizeof(center));
    if (fragment->flags & 2) {
        radius = *(float*)data;
        data += 4;
    } else
        radius = 1.0f;
    vertices = (T3D_XYZ*)data;
    data += fragment->numVertices * sizeof(T3D_XYZ);
    infos = (T3D_RENDERINFO*)t3dAllocateMemory(fragment->numPolygons * sizeof(T3D_RENDERINFO));
    if (!infos)
        goto none;
    polygons = (T3D_POLYGON*)t3dAllocateMemory(fragment->numPolygons * sizeof(T3D_POLYGON));
    if (!polygons) {
        t3dFreeMemory(infos);
        return 0;
    }
    polygon = polygons;
    i = 0;
    end = polygons + fragment->numPolygons;
    info = infos;
    for (; polygon < end; polygon++, info++) {
        polygon->type = 0x34;
        number = *(unsigned int*)data;
        data += 4;
        polygon->numVertices = number;
        size = number * 4;
        polygon->vertexIndexList = (unsigned int*)t3dAllocateMemory(size);
        if (!polygon->vertexIndexList) {
            for (polygon--; polygon >= polygons; polygon--) {
                info--;
                if (info->uvList)
                    t3dFreeMemory(info->uvList);
                t3dFreeMemory(polygon->vertexIndexList);
            }
            t3dFreeMemory(polygons);
            t3dFreeMemory(infos);
            goto none;
        }
        polygon->vertexList = vertices;
        polygon->number = i++;
        number = *(unsigned int*)data;
        data += 4;
        if (number)
            polygon->frontTree = polygons + number - 1;
        else
            polygon->frontTree = 0;
        number = *(unsigned int*)data;
        data += 4;
        if (number)
            polygon->backTree = polygons + number - 1;
        else
            polygon->backTree = 0;
        memcpy(polygon->vertexIndexList, data, size);
        data += size;
        if (_t3dParseBinaryRenderInfo(file, &data, info)) {
            t3dFreeMemory(polygon->vertexIndexList);
            for (polygon--; polygon >= polygons; polygon--) {
                info--;
                if (info->uvList)
                    t3dFreeMemory(info->uvList);
                t3dFreeMemory(polygon->vertexIndexList);
            }
            t3dFreeMemory(polygons);
            t3dFreeMemory(infos);
            goto none;
        }
        if (fragment->flags & 0x40) {
            polygon->plane.normal = *(T3D_XYZ*)data;
            data += 12;
            polygon->plane.distance = *(float*)data;
            data += 4;
        } else
            t3dCalculateNormalToPolygon(polygon);
    }
    definition = _t3dDefine3DSprite(file->world, getFragmentTag(file, fragment->tag), fragment->numVertices, vertices, fragment->numPolygons,
                                      polygons, (fragment->flags >> 5) & 1, &center, infos, volume, radius);
    if (!definition) {
        t3dDestroyVolume(file->world, volume);
        for (polygon = polygons, info = infos, end = polygons + fragment->numPolygons; polygon < end; polygon++, info++) {
            if (info->uvList)
                t3dFreeMemory(info->uvList);
            t3dFreeMemory(polygon->vertexIndexList);
        }
        t3dFreeMemory(polygons);
        t3dFreeMemory(infos);
    } else if (file->loadFlags) {
        definition->flags |= 0x10;
        definition->defaultInstance->flags |= 0x10;
        return definition;
    }
    return definition;
none:
    return 0;
}
