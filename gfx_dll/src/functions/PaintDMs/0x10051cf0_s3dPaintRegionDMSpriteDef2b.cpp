/* 0x10051cf0 s3dPaintRegionDMSpriteDef2b (named as in the Mac and PPC clients, renderStaticMesh_10051cf0 here before): draws what is
   seen of a region of the zone (its renderInfo's sprite, a DM sprite definition made by s3dDefineDMSprite2); _t3dRenderArrays
   0x1007dea0 calls it in place of s3dPaintRegionDMSpriteDef2 0x1004a2b0 when g_bUseTnL 0x100f9238 is 1. Lights the points and defers
   the faces material group by material group (_t3dDeferPolys: kind 0 opaque, 1 with an alpha test, 2 transparent); under a texture
   with one finer texture (detailType 3) each face whose three points are in view is deferred once more (kind 4), and under a texture with
   a detail palette each such face once for each finer texture its corners choose from the palette's map (kind 3). Without point normals
   nothing is drawn. Returns 1, 0 for a definition not made by s3dDefineDMSprite2. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Ssprite.h"
#include "RenderFunctions.h"
}

extern "C" {
void s3dUpdateRegionLightSourceAnimations(T3D_RENDERCONTEXT* context);                          /* 0x1004e9c0 */
int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh);   /* 0x10050c80 */
int s3dBackFaceCullWorldDMSprite2(S3D_DMSPRITEDEFINITION* mesh, S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x10050580 */
void s3dPickDominantLightSources(T3D_RENDERCONTEXT* context, T3D_XYZ* center, unsigned int flags, unsigned int max);   /* 0x10050b50 */
void s3dLightWorldDMSpriteDef2(S3D_DMSPRITEDEFINITION* mesh, T3D_RENDERCONTEXT* context, T3D_WORLD* world);   /* 0x1004cca0 */
void s3dUpdateMaterialPaletteAnimations(S3D_MATERIALPALETTE* palette, T3D_RENDERCONTEXT* context);   /* 0x100508d0 */
void _t3dDeferPolys(int kind, T3D_RENDERCONTEXT* context, T3D_tagBMINFO* texture, S3D_DMSPRITEDEFINITION* sprite, int first, int count,
        int bNoOffset, int bAdditive, int alpha, unsigned int flags, D3DCOLOR color, T3D_XYZ* corners);   /* 0x1006c7f0 */
}

extern "C" int s3dPaintRegionDMSpriteDef2b(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_REGION* region)
{
    MaterialDefinition** materials;
    DMMaterialRun* group;
    DMMaterialRun* groupEnd;
    unsigned int first;
    S3D_DMSPRITEDEFINITION* mesh;

    mesh = (S3D_DMSPRITEDEFINITION*)region->renderInfo->sprite;
    if (!mesh->data2)
        return 0;
    if (mesh->data2->numVertexNormals > 0) {
        s3dUpdateRegionLightSourceAnimations(context);
        s3dReallocateDMSpriteRenderContextPools(context, mesh);
        s3dBackFaceCullWorldDMSprite2(mesh, mesh->data2->materialPalette, context);
        if (mesh->data2->numRGBColors)
            s3dPickDominantLightSources(context, &mesh->data2->centerOffset, 0x20000000, 0x40);
        else
            s3dPickDominantLightSources(context, &mesh->data2->centerOffset, 0x30000000, 0x40);
        s3dLightWorldDMSpriteDef2(mesh, context, world);
        s3dCulledColorConvert(context->colors, mesh->data2->numVertices, context->pointsInView);
        s3dUpdateMaterialPaletteAnimations(mesh->data2->materialPalette, context);
        first = 0;
        group = mesh->data2->faceMaterialGroups;
        groupEnd = group + mesh->data2->numFaceMaterialGroups;
        materials = mesh->data2->materialPalette->entries;
        while (group < groupEnd) {
            T3D_tagBMINFO* texture = NULL;
            MaterialDefinition* material = materials[group->material];
            unsigned int count = group->count;
            unsigned int method = material->renderMethod;
            int bTransparent, bAlphaTest, bAdditive;

            if (method & 0x80000000)
                method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
            if (!method) {
                first += count;
                group++;
                continue;
            }
            bTransparent = method & 0x1000000;
            bAlphaTest = method & 0x80;
            bAdditive = (method >> 20) & 1;
            texture = material->simpleSprite ? *((SimpleSprite*)material->simpleSprite)->currentBMInfo : NULL;
            if (texture) {
                if (texture->detailType == 3 && texture->detail) {
                    unsigned int j;

                    for (j = first; j < first + count; j++) {
                        if (context->pointsInView[mesh->data2->faces[j].vertices[0]] && context->pointsInView[mesh->data2->faces[j].vertices[1]]
                            && context->pointsInView[mesh->data2->faces[j].vertices[2]])
                            _t3dDeferPolys(4, context, texture, mesh, j, 1, 0, bAdditive, 0xFF000000, 0, 0, NULL);
                    }
                }
                if (texture->bDetailPalette == 1) {
                    unsigned int palette = texture->detailPalette;

                    if (texture == g_DetailPaletteInfo[palette].texture && g_DetailPaletteInfo[palette].texture) {
                        S3D_PVERTEX2* points = mesh->data2->vertices;
                        unsigned int j;

                        for (j = first; j < first + count; j++) {
                            S3D_DMFACE2* face = &mesh->data2->faces[j];
                            unsigned int p0 = face->vertices[0];        /* the three points of the face */
                            unsigned int p1 = face->vertices[1];
                            unsigned int p2 = face->vertices[2];

                            if (context->pointsInView[p0] && context->pointsInView[p1] && context->pointsInView[p2]) {
                                int height = g_DetailPaletteInfo[palette].height;
                                int width = g_DetailPaletteInfo[palette].width;
                                unsigned char a, b, c;

                                a = g_DetailPaletteInfo[palette].map[(unsigned int)(int)((float)height * points[p0].v) % height * width
                                    + (unsigned int)(int)((float)width * points[p0].u) % width];
                                b = g_DetailPaletteInfo[palette].map[(unsigned int)(int)((float)height * points[p1].v) % height * width
                                    + (unsigned int)(int)((float)width * points[p1].u) % width];
                                c = g_DetailPaletteInfo[palette].map[(unsigned int)(int)((float)height * points[p2].v) % height * width
                                    + (unsigned int)(int)((float)width * points[p2].u) % width];
                                if (a < g_DetailPaletteInfo[palette].count) {
                                    int detail1, detail2;

                                    if (b == a)
                                        detail1 = 0x80;
                                    else
                                        detail1 = 0;
                                    if (c == a)
                                        detail2 = 0x80;
                                    else
                                        detail2 = 0;

                                    _t3dDeferPolys(3, context, g_DetailPaletteInfo[palette].details[a].texture, mesh, j,
                                        1, 0, bAdditive, 0xFF000000, (g_DetailPaletteInfo[palette].details[a].scale << 24) | (0x80 << 16)
                                        | (detail1 << 8) | detail2, 0, NULL);
                                }
                                if (b != a && b < g_DetailPaletteInfo[palette].count) {
                                    int detail2;

                                    if (b == c)
                                        detail2 = 0x80;
                                    else
                                        detail2 = 0;

                                    _t3dDeferPolys(3, context, g_DetailPaletteInfo[palette].details[b].texture, mesh, j,
                                        1, 0, bAdditive, 0xFF000000, (g_DetailPaletteInfo[palette].details[b].scale << 24) | (0x80 << 8)
                                        | detail2, 0, NULL);
                                }
                                if (c != a && c != b && c < g_DetailPaletteInfo[palette].count)
                                    _t3dDeferPolys(3, context, g_DetailPaletteInfo[palette].details[c].texture, mesh, j,
                                        1, 0, bAdditive, 0xFF000000, (g_DetailPaletteInfo[palette].details[c].scale << 24) | 0x80, 0, NULL);
                            }
                        }
                    }
                }
            }
            if (bAlphaTest)
                _t3dDeferPolys(1, context, texture, mesh, first, count, 0, bAdditive, 0xFF000000, 0, 0, NULL);
            else if (bTransparent) {
                int alpha = 0xFF;

                if ((method & 0x10C0000) == 0x10C0000)
                    alpha = 0xC0;
                else if ((method & 0x1080000) == 0x1080000)
                    alpha = 0x80;
                else if ((method & 0x1040000) == 0x1040000)
                    alpha = 0x40;
                if (bAdditive)
                    alpha += 0x10;
                _t3dDeferPolys(2, context, texture, mesh, first, count, 0, bAdditive, alpha, 0, 0, NULL);
            } else
                _t3dDeferPolys(0, context, texture, mesh, first, count, 0, 0, 0xFF000000, 0, 0, NULL);
            first += count;
            group++;
        }
    }
    return 1;
}
