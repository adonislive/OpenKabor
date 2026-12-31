/* 0x10009b10 _t3dDefine3DSprite: defines a 3D sprite: makes a definition (type 0x0b), with its own copies of the tag and the vertices, and
   its default instance (type 0x0c). With `withNormals` it also gets a normal for each vertex: that of the polygon the vertex is in or, with
   several, their sum made one long. `polygons`, `infos` (how each polygon is drawn) and `volume` are not copied: they become the
   definition's and the default instance's own and are freed with them. Each polygon's simple sprite, its texture, has one user more.
   When a 3D sprite definition has the tag already, that one is given back as it is, and what was given stays the caller's. Gives 0 only
   when something else has the tag. Both readers of world files call it (_t3dParseBinary3DSpriteDef 0x1002c490 and _t3dParseTokenStream
   0x100371e0). */
#include "3dsprite.h"

Sprite3DDefinition* __cdecl _t3dDefine3DSprite(T3D_WORLD* world, const char* tag, unsigned int vertexCount,
    T3D_XYZ* vertices, unsigned int polygonCount, T3D_POLYGON* polygons, int withNormals,
    T3D_XYZ* center, T3D_RENDERINFO* infos, Volume* volume, float radius)   /* 0x10009b10 */
{
    Sprite3DDefinition* definition;
    Sprite3D* sprite;
    T3D_XYZ* copy;
    T3D_XYZ* normal;
    T3D_POLYGON* face;
    T3D_POLYGON* end;
    T3D_RENDERINFO* info;
    unsigned int* number;
    unsigned int* last;
    unsigned int i;
    unsigned int count;
    unsigned int size;
    T3D_XYZ sum;
    float scale;

    definition = (Sprite3DDefinition*)t3dGetPointerFromDictionary(world, tag);
    if (definition) {
        if (definition->type != 0xb)
            definition = 0;
    } else {
        definition = (Sprite3DDefinition*)t3dAllocateMemory(sizeof(Sprite3DDefinition));
        if (definition) {
            definition->numPolygons = polygonCount;
            definition->type = 0xb;
            definition->flags = 0;
            definition->shareCount = 1;
            definition->numVertices = vertexCount;
            definition->boundingRadius = radius;
            definition->tag = (char*)t3dAllocateMemory(strlen(tag) + 1);
            if (!definition->tag) {
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            strcpy(definition->tag, tag);
            size = vertexCount * sizeof(T3D_XYZ);
            copy = (T3D_XYZ*)t3dAllocateMemory(size);
            if (!copy) {
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            definition->vertices = copy;
            memcpy(copy, vertices, size);
            if (withNormals) {
                definition->normals = (T3D_XYZ*)t3dAllocateMemory(size);
                if (!definition->normals) {
                    t3dFreeMemory(copy);
                    t3dFreeMemory(definition->tag);
                    t3dFreeMemory(definition);
                    definition = 0;
                    goto done;
                }
                normal = definition->normals;
                end = polygons + polygonCount;
                for (i = 0; i < vertexCount; i++) {
                    sum.x = 0.0f;
                    sum.y = 0.0f;
                    sum.z = 0.0f;
                    count = 0;
                    for (face = polygons; face < end; face++) {
                        for (number = face->vertexIndexList, last = number + face->numVertices; number < last; number++) {
                            if (*number == i) {
                                count++;
                                sum.x += face->plane.normal.x;
                                sum.y += face->plane.normal.y;
                                sum.z += face->plane.normal.z;
                                break;
                            }
                        }
                    }
                    if (count <= 1) {
                        normal->x = sum.x;
                        normal->y = sum.y;
                        normal->z = sum.z;
                    } else {
                        scale = t3dFloatInvSqrt(sum.x * sum.x + sum.y * sum.y + sum.z * sum.z);
                        normal->x = sum.x * scale;
                        normal->y = sum.y * scale;
                        normal->z = sum.z * scale;
                    }
                    normal++;
                }
            } else
                definition->normals = 0;
            for (face = polygons; face < polygons + polygonCount; face++)
                face->vertexList = copy;
            if (_t3dAddItemToList(world, definition)) {
                if (definition->normals)
                    t3dFreeMemory(definition->normals);
                t3dFreeMemory(copy);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            if (t3dAddEntryToDictionary(world, definition) < 0) {
                _t3dRemoveItemFromList(world, definition);
                if (definition->normals)
                    t3dFreeMemory(definition->normals);
                t3dFreeMemory(copy);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            definition->polygons = polygons;
            sprite = (Sprite3D*)t3dAllocateMemory(sizeof(Sprite3D));
            if (!sprite) {
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                if (definition->normals)
                    t3dFreeMemory(definition->normals);
                t3dFreeMemory(copy);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            definition->defaultInstance = sprite;
            sprite->type = 0xc;
            sprite->tag = 0;
            sprite->flags = 0;
            sprite->shareCount = 1;
            sprite->centerOffset = *center;
            sprite->palette = 0;
            sprite->definition = definition;
            sprite->collisionVolume = volume;
            sprite->renderInfo = infos;
            if (_t3dAddItemToList(world, sprite)) {
                t3dFreeMemory(sprite);
                t3dRemoveEntryFromDictionary(world, tag);
                _t3dRemoveItemFromList(world, definition);
                if (definition->normals)
                    t3dFreeMemory(definition->normals);
                t3dFreeMemory(copy);
                t3dFreeMemory(definition->tag);
                t3dFreeMemory(definition);
                definition = 0;
                goto done;
            }
            for (info = infos + polygonCount; info-- > infos; ) {
                info->type = 0x37;
                if (info->simpleSprite && info->simpleSprite->type)
                    t3dShareObject(info->simpleSprite);
            }
        }
    }
done:
    return definition;
}
