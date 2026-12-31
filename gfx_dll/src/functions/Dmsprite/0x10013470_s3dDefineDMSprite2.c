/* 0x10013470 s3dDefineDMSprite2: makes a mesh definition in one piece of memory (the one given, or a new one of
   s3dCalcDMSpriteDef2AllocSize bytes) from packed lists; 0 only for a new one of more than 100 MB. A point is three shorts, multiplied by
   _t3dgGlobals.pointScale[scale]; a normal three signed bytes, of which the upper five bits are kept; a color four bytes: blue, green,
   red, alpha. The box given as `bounds` lasts only without points, as in s3dDefineDMSprite. The DLL's own mistake: the code provides for
   tag being 0, but reads its first letters without a test and crashes then. For a tag "IT<number>" with the number 200..300 or
   11000..11100 it adds to the y of the center: 0.15 for 200, 201, 216 and 221, 0.18 for 222..225, 0.1 for the rest.
   Which form the source needs: the planes in an "if" of their own behind the one for the two byte lists, and the UVs read
   through a stepped pointer of their own. */
#include <stdlib.h>
#include "Dmsprite.h"
#include "RenderFunctions.h"
#include "T3dglob.h"

S3D_DMSPRITEDEFINITION* __cdecl s3dDefineDMSprite2(T3D_WORLD* world, void* memory, const char* tag, unsigned short points,
                                                        unsigned short uvs, unsigned short normals, unsigned short colors,
                                                        unsigned short faces, unsigned short runs, unsigned short faceGroups,
                                                        unsigned short pointGroups, unsigned short steps, unsigned short scale,
                                                        short* pointList, struct T3D_UV* uvList, signed char* normalList,
                                                        unsigned char* colorList, S3D_DMFACE2* faceList, DMSkinRun* runList,
                                                        DMMaterialRun* faceGroupList, DMMaterialRun* pointGroupList, PackedDMSpriteOp* stepList,
                                                        struct S3D_MATERIALPALETTE* palette, DMTrack* track, DMRGBTrack* rgbTrack, T3D_XYZ* center,
                                                        T3D_XYZ* lightOffset, Volume* volume, float radius,
                                                        float* bounds)   /* 0x10013470 */
{
    S3D_DMSPRITEDEFINITION* definition;
    DMSpriteData2* data2;
    S3D_PVERTEX2* point;
    char* next;
    unsigned int i;
    int id;

    if (memory)
        definition = (S3D_DMSPRITEDEFINITION*)memory;
    else {
        definition = (S3D_DMSPRITEDEFINITION*)t3dAllocateMemory(s3dCalcDMSpriteDef2AllocSize(tag, points, uvs, normals, colors,
                                                                     faces, runs, faceGroups, pointGroups, steps, track != 0));
        if (!definition)
            return 0;
    }
    definition->type = 0x47;
    definition->number = 0;
    definition->tag = 0;
    definition->flags = 0;
    definition->shareCount = 0;
    if (memory)
        definition->flags |= 0x20;
    definition->data = 0;
    data2 = (DMSpriteData2*)(definition + 1);
    definition->data2 = data2;
    if (lightOffset)
        definition->flags |= 0x800000;
    if (bounds)
        definition->flags |= 0x400000;
    next = (char*)(data2 + 1);
    if (!points && !uvs && !normals && !colors)
        data2->vertices = 0;
    else {
        next += 16;
        data2->vertices = (S3D_PVERTEX2*)next;
        if ((unsigned int)next & 15)
            data2->vertices = (S3D_PVERTEX2*)((unsigned int)next & ~15);
        next += points * sizeof(S3D_PVERTEX2);
    }
    data2->numVertices = points;
    if (points) {
        float factor = _t3dgGlobals.pointScale[scale];

        point = data2->vertices;
        for (i = 0; i < points; i++, point++) {
            point->position.x = pointList[i * 3] * factor;
            point->position.y = pointList[i * 3 + 1] * factor;
            point->position.z = pointList[i * 3 + 2] * factor;
        }
    }
    data2->numUVs = uvs;
    if (uvs) {
        T3D_UV* uv = uvList;

        point = data2->vertices;
        for (i = 0; i < points; i++, point++) {
            point->u = uv->u;
            point->v = uv->v;
            uv++;
        }
    }
    data2->numVertexNormals = normals;
    if (normals) {
        point = data2->vertices;
        for (i = 0; i < normals; i++, point++) {
            point->normal = (normalList[i * 3] >> 3) & 0x1f;
            point->normal |= ((normalList[i * 3 + 1] >> 3) & 0x1f) << 5;
            point->normal |= ((normalList[i * 3 + 2] >> 3) & 0x1f) << 10;
        }
    }
    data2->numRGBColors = colors;
    if (colors) {
        point = data2->vertices;
        for (i = 0; i < points; i++, point++) {
            point->red = colorList[i * 4 + 2];
            point->green = colorList[i * 4 + 1];
            point->blue = colorList[i * 4];
            point->alpha = colorList[i * 4 + 3];
        }
    }
    data2->numFaces = faces;
    if (faces) {
        next += 8;
        data2->faces = (S3D_DMFACE2*)next;
        if ((unsigned int)next & 7)
            data2->faces = (S3D_DMFACE2*)((unsigned int)next & ~7);
        next += faces * sizeof(S3D_DMFACE2);
        memcpy(data2->faces, faceList, faces * sizeof(S3D_DMFACE2));
    } else
        data2->faces = 0;
    data2->numSkinRuns = runs;
    if (runs) {
        data2->skinRuns = (DMSkinRun*)next;
        next += runs * 4;
        memcpy(data2->skinRuns, runList, runs * 4);
    } else
        data2->skinRuns = 0;
    data2->numFaceMaterialGroups = faceGroups;
    if (faceGroups) {
        data2->faceMaterialGroups = (DMMaterialRun*)next;
        next += faceGroups * 4;
        memcpy(data2->faceMaterialGroups, faceGroupList, faceGroups * 4);
    } else
        data2->faceMaterialGroups = 0;
    data2->numVertexMaterialGroups = pointGroups;
    if (pointGroups) {
        data2->vertexMaterialGroups = (DMMaterialRun*)next;
        next += pointGroups * 4;
        memcpy(data2->vertexMaterialGroups, pointGroupList, pointGroups * 4);
    } else
        data2->vertexMaterialGroups = 0;
    data2->numMeshOps = steps;
    if (steps) {
        data2->meshOps = (PackedDMSpriteOp*)next;
        next += steps * sizeof(PackedDMSpriteOp);
        memcpy(data2->meshOps, stepList, steps * sizeof(PackedDMSpriteOp));
    } else
        data2->meshOps = 0;
    if (steps || runs) {
        data2->vertexUsed = (unsigned char*)next;
        data2->faceDrawn = (unsigned char*)next + points;
        next = (char*)data2->faceDrawn + faces;
    } else {
        data2->vertexUsed = 0;
        data2->faceDrawn = 0;
    }
    if (!runs) {
        data2->planes = (S3D_PLANE*)next;
        next += faces * sizeof(S3D_PLANE);
    } else
        data2->planes = 0;
    if (tag) {
        definition->tag = next;
        strcpy(next, tag);
    } else
        definition->tag = 0;
    data2->centerOffset = *center;
    data2->materialPalette = palette;
    data2->dmTrack = track;
    data2->dmRGBTrack = rgbTrack;
    data2->currentMeshOp = 0;
    data2->collisionVolume = volume;
    data2->boundingRadius = radius;
    data2->scale = scale;
    if (definition->tag[0] == 'I' && definition->tag[1] == 'T') {
        char number[6];

        strncpy(number, definition->tag + 2, 5);
        number[5] = 0;
        id = atoi(number);
        if ((id >= 200 && id <= 300) || (id >= 11000 && id <= 11100)) {
            switch (id) {
            case 200:
            case 201:
            case 216:
            case 221:
                data2->centerOffset.y += 0.15f;
                break;
            case 222:
            case 223:
            case 224:
            case 225:
                data2->centerOffset.y += 0.18f;
                break;
            default:
                data2->centerOffset.y += 0.1f;
                break;
            }
        }
    }
    if (lightOffset)
        data2->lightOffset = *lightOffset;
    else {
        data2->lightOffset.x = 0.0f;
        data2->lightOffset.y = 0.0f;
        data2->lightOffset.z = 0.0f;
    }
    if (bounds)
        memcpy(&data2->boundingBoxMin, bounds, 6 * sizeof(float));
    else {
        data2->boundingBoxMin.x = 0.0f;
        data2->boundingBoxMin.y = 0.0f;
        data2->boundingBoxMin.z = 0.0f;
        data2->boundingBoxMax.x = 0.0f;
        data2->boundingBoxMax.y = 0.0f;
        data2->boundingBoxMax.z = 0.0f;
    }
    if (points > 0)
        s3dComputeDMSpriteDefBoundingBox(definition);
    if (steps || runs) {
        if (s3dCreateDMSpriteVertexActiveArray(definition))
            goto failed;
        if (definition->data2)
            memset(definition->data2->faceDrawn, 1, definition->data2->numFaces);
    }
    if (!runs)
        s3dComputeDMSpriteDefPlanarEquations(definition, 1);
    if (_t3dAddItemToList(world, definition))
        goto failed;
    if (tag && t3dAddEntryToDictionary(world, definition) < 0) {
        _t3dRemoveItemFromList(world, definition);
        goto failed;
    }
    if (track)
        t3dShareObject(track);
    if (rgbTrack)
        t3dShareObject(rgbTrack);
    if (palette)
        t3dShareObject(palette);
    return definition;
failed:
    if (definition && !memory)
        t3dFreeMemory(definition);
    return 0;
}
