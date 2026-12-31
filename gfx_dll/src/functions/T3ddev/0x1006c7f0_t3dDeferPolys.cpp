/* 0x1006c7f0 _t3dDeferPolys: puts triangles into the buffers of those that the card turns itself, to be drawn by _t3dRenderBuffer 0x1006d820.
   kind: 0 solid ones, 1 with holes, 2 see-through, 3 and 4 a second texture on the first that fades with the distance, 5 a
   rectangle (a plant), 6 nothing. They are count faces of the mesh, from first on, those that are seen; for 3 and 4 always one, for 5 the
   four corners in one color. Kinds 0 to 2 leave out a face with a point out of view; for 3 and 4 the caller has tested that. bNoOffset is
   for kinds 0 to 2: the mesh's centerOffset is not added. bAdditive: those of kind 2 are added to the picture. alpha, 0 to 255, is
   for kind 2 only. flags is for kind 3 only: how often the finer texture repeats, in steps of 18, in the top byte, and at which points it
   shows (0x800000, 0x8000, 0x80). The second texture is gone at a distance (along x plus along y) of 400 for kind 3 and 600 for kind 4, or 10
   before the fog's end when that is nearer. Full buffers are drawn first; without a texture nothing is done.
   Two mistakes of the DLL's own: on a face seen from behind, points 0 and 2 change places but their bits in flags don't, so a finer
   texture that isn't at both of them shows at the wrong one. And the room is tested only once, before the first face: more than 5000 faces
   to draw in one call (10000 for kind 2) would be written past the end of the tables. */
// COMPILE_FLAGS: /O2
#include <math.h>
#include "T3ddev.h"
extern "C" {
#include "Dmsprite.h"
}

extern "C" void _t3dDeferPolys(int kind, T3D_RENDERCONTEXT* context, T3D_tagBMINFO* texture, S3D_DMSPRITEDEFINITION* sprite, int first, int count,
    int bNoOffset, int bAdditive, int alpha, unsigned int flags, D3DCOLOR color, T3D_XYZ* corners)
{
    IDirect3DVertexBuffer8* buffer;
    int* pCount;
    int* pTriangleCount;
    bool* pLocked;
    T3DTnLVertex** pData;
    T3DTnLVertex* vertex;
    _deferredTnLPoly_tag* triangles;
    _deferredTnLPoly_tag** list;
    _deferredTnLPoly_tag* next;
    int triangleKind;
    int fade;
    float scale, limit;
    int i;

    if (!texture)
        return;
    switch (kind) {
    case 0:
        triangleKind = 0;
        alpha = 0xFF000000;
        pCount = &g_iNumOpaqueVertices;
        pTriangleCount = &g_iNumDeferredOpaquePolys;
        buffer = g_pOpaqueVertexBuffer;
        pLocked = &g_bOpaqueVertexBufferLocked;
        pData = &g_pOpaqueVertexBufferData;
        triangles = g_aOpaqueTnLPolys;
        list = &texture->opaquePolys;
        if (*pCount + count * 3 > 15000 || *pTriangleCount + count > 5000) {
            _RenderD3DXMeshes(0);
            _t3dRenderBuffer(0);
        }
        break;
    case 1:
        triangleKind = bAdditive;
        alpha = 0xFF000000;
        pCount = &g_iNumChromaVertices;
        pTriangleCount = &g_iNumDeferredChromaPolys;
        buffer = g_pChromaVertexBuffer;
        pLocked = &g_bChromaVertexBufferLocked;
        pData = &g_pChromaVertexBufferData;
        triangles = g_aChromaTnLPolys;
        list = &texture->chromaPolys;
        if (*pCount + count * 3 > 15000 || *pTriangleCount + count > 5000) {
            _RenderD3DXMeshes(0);
            _RenderD3DXMeshes(1);
            _t3dRenderBuffer(1);
        }
        break;
    case 2:
        triangleKind = bAdditive;
        alpha <<= 24;
        pCount = &g_iNumWorldAlphaVertices;
        pTriangleCount = &g_iNumDeferredWorldAlphaPolys;
        buffer = g_pWorldAlphaVertexBuffer;
        pLocked = &g_bWorldAlphaVertexBufferLocked;
        pData = &g_pWorldAlphaVertexBufferData;
        triangles = g_aWorldAlphaTnLPolys;
        list = &texture->alphaPolys;
        if (*pCount + count * 3 > 30000 || *pTriangleCount + count > 10000) {
            _RenderD3DXMeshes(0);
            _RenderD3DXMeshes(1);
            _RenderD3DXMeshes(2);
            _t3dRenderBuffer(2);
        }
        break;
    case 3:
        count = 1;
        bNoOffset = 0;
        triangleKind = -1;
        scale = (float)(flags >> 24) * 18.0f;
        limit = 400.0f;
        if (limit > _t3dgGlobals.device.fogEndDistance - 10.0f)
            limit = _t3dgGlobals.device.fogEndDistance - 10.0f;
        pCount = &g_iNumWorldAlphaVertices;
        pTriangleCount = &g_iNumDeferredWorldAlphaPolys;
        buffer = g_pWorldAlphaVertexBuffer;
        pLocked = &g_bWorldAlphaVertexBufferLocked;
        pData = &g_pWorldAlphaVertexBufferData;
        triangles = g_aWorldAlphaTnLPolys;
        list = &texture->alphaPolys;
        if (*pCount + count * 3 > 30000 || *pTriangleCount + count > 10000) {
            _RenderD3DXMeshes(0);
            _RenderD3DXMeshes(1);
            _RenderD3DXMeshes(2);
            _t3dRenderBuffer(2);
        }
        break;
    case 4:
        if (!texture->detail)
            return;
        count = 1;
        bNoOffset = 0;
        triangleKind = -1;
        scale = (float)texture->detailScale;
        limit = 600.0f;
        if (limit > _t3dgGlobals.device.fogEndDistance - 10.0f)
            limit = _t3dgGlobals.device.fogEndDistance - 10.0f;
        pCount = &g_iNumWorldAlphaVertices;
        pTriangleCount = &g_iNumDeferredWorldAlphaPolys;
        buffer = g_pWorldAlphaVertexBuffer;
        pLocked = &g_bWorldAlphaVertexBufferLocked;
        pData = &g_pWorldAlphaVertexBufferData;
        triangles = g_aWorldAlphaTnLPolys;
        list = &texture->detail->alphaPolys;
        if (*pCount + count * 3 > 30000 || *pTriangleCount + count > 10000) {
            _RenderD3DXMeshes(0);
            _RenderD3DXMeshes(1);
            _RenderD3DXMeshes(2);
            _t3dRenderBuffer(2);
        }
        break;
    case 5:
        count = 2;
        bNoOffset = 0;
        triangleKind = -2;
        pCount = &g_iNumWorldAlphaVertices;
        pTriangleCount = &g_iNumDeferredWorldAlphaPolys;
        buffer = g_pWorldAlphaVertexBuffer;
        pLocked = &g_bWorldAlphaVertexBufferLocked;
        pData = &g_pWorldAlphaVertexBufferData;
        triangles = g_aWorldAlphaTnLPolys;
        list = &texture->alphaPolys;
        if (*pCount + count * 3 > 30000 || *pTriangleCount + count > 10000) {
            _RenderD3DXMeshes(0);
            _RenderD3DXMeshes(1);
            _RenderD3DXMeshes(2);
            _t3dRenderBuffer(2);
        }
        break;
    case 6:
        return;
    }
    if (*pCount > 0) {
        if (!*pLocked) {
            buffer->Lock(0, 0, (BYTE**)pData, D3DLOCK_NOOVERWRITE | D3DLOCK_NOSYSLOCK);
            *pLocked = true;
        }
        vertex = *pData + *pCount;
    } else {
        if (!*pLocked) {
            if (!buffer)
                return;
            buffer->Lock(0, 0, (BYTE**)pData, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            *pLocked = true;
        }
        vertex = *pData;
    }
    if (kind != 5) {
        DMSpriteData2* data = sprite->data2;
        S3D_PVERTEX2* points = data->vertices;
        S3D_DMFACE2* faces = data->faces;
        unsigned char* pointsInView = context->pointsInView;
        unsigned char* faceSides = context->faceSides;
        float offsetX, offsetY, offsetZ, cameraX, cameraY;

        if (!bNoOffset) {
            offsetX = data->centerOffset.x;
            offsetY = data->centerOffset.y;
            offsetZ = data->centerOffset.z;
        } else {
            offsetX = 0.0f;
            offsetY = 0.0f;
            offsetZ = 0.0f;
        }
        cameraX = offsetX + context->minusCameraX;
        cameraY = offsetY + context->minusCameraY;
        for (i = first; i < first + count; i++) {
            int a, b, c;

            if (faces[i].flags & 1)
                goto next_face;
            if (faceSides[i] == 1) {
                a = faces[i].vertices[0];
                b = faces[i].vertices[1];
                c = faces[i].vertices[2];
            } else if (faceSides[i] == 2) {
                a = faces[i].vertices[2];
                b = faces[i].vertices[1];
                c = faces[i].vertices[0];
            } else {
                goto next_face;
            }
            if (kind == 3 || kind == 4 || (pointsInView[a] && pointsInView[b] && pointsInView[c])) {
                if (kind != 3 && kind != 4) {
                    int red, green, blue;

                    red = context->colors[a].red.i;
                    green = context->colors[a].green.i;
                    blue = context->colors[a].blue.i;
                    vertex->x = offsetX + points[a].position.x;
                    vertex->y = offsetY + points[a].position.y;
                    vertex->z = offsetZ + points[a].position.z;
                    vertex->diffuse = (red << 16) | (green << 8) | blue | alpha;
                    vertex->u = points[a].u;
                    vertex->v = points[a].v;
                    vertex++;
                    red = context->colors[b].red.i;
                    green = context->colors[b].green.i;
                    blue = context->colors[b].blue.i;
                    vertex->x = offsetX + points[b].position.x;
                    vertex->y = offsetY + points[b].position.y;
                    vertex->z = offsetZ + points[b].position.z;
                    vertex->diffuse = (red << 16) | (green << 8) | blue | alpha;
                    vertex->u = points[b].u;
                    vertex->v = points[b].v;
                    vertex++;
                    red = context->colors[c].red.i;
                    green = context->colors[c].green.i;
                    blue = context->colors[c].blue.i;
                    vertex->x = offsetX + points[c].position.x;
                    vertex->y = offsetY + points[c].position.y;
                    vertex->z = offsetZ + points[c].position.z;
                    vertex->diffuse = (red << 16) | (green << 8) | blue | alpha;
                    vertex->u = points[c].u;
                    vertex->v = points[c].v;
                    vertex++;
                } else {
                    int red, green, blue;
                    float u1, u2, u3, v1, v2, v3, lowest, x, y, distance;

                    u1 = scale * points[a].u;
                    u2 = scale * points[b].u;
                    u3 = scale * points[c].u;
                    v1 = scale * points[a].v;
                    v2 = scale * points[b].v;
                    v3 = scale * points[c].v;
                    lowest = u1;
                    if (u2 < lowest)
                        lowest = u2;
                    if (u3 < lowest)
                        lowest = u3;
                    lowest = (float)floor(lowest);
                    u1 -= lowest;
                    u2 -= lowest;
                    u3 -= lowest;
                    lowest = v1;
                    if (v2 < lowest)
                        lowest = v2;
                    if (v3 < lowest)
                        lowest = v3;
                    lowest = (float)floor(lowest);
                    v1 -= lowest;
                    v2 -= lowest;
                    v3 -= lowest;
                    x = points[a].position.x + cameraX;
                    y = points[a].position.y + cameraY;
                    if (x < 0.0f)
                        x = -x;
                    if (y < 0.0f)
                        y = -y;
                    distance = x + y;
                    fade = 0;
                    if ((kind != 3 || (flags & 0x800000)) && distance < limit) {
                        convertFloatToInt((1.0f - distance / limit) * 255.0f, &fade);
                        if (fade > 160)
                            fade = 160;
                        fade <<= 24;
                    }
                    red = context->colors[a].red.i;
                    green = context->colors[a].green.i;
                    blue = context->colors[a].blue.i;
                    vertex->x = offsetX + points[a].position.x;
                    vertex->y = offsetY + points[a].position.y;
                    vertex->z = offsetZ + points[a].position.z;
                    vertex->diffuse = (red << 16) | (green << 8) | blue | fade;
                    vertex->u = u1;
                    vertex->v = v1;
                    vertex++;
                    x = points[b].position.x + cameraX;
                    y = points[b].position.y + cameraY;
                    if (x < 0.0f)
                        x = -x;
                    if (y < 0.0f)
                        y = -y;
                    distance = x + y;
                    fade = 0;
                    if ((kind != 3 || (flags & 0x8000)) && distance < limit) {
                        convertFloatToInt((1.0f - distance / limit) * 255.0f, &fade);
                        if (fade > 160)
                            fade = 160;
                        fade <<= 24;
                    }
                    red = context->colors[b].red.i;
                    green = context->colors[b].green.i;
                    blue = context->colors[b].blue.i;
                    vertex->x = offsetX + points[b].position.x;
                    vertex->y = offsetY + points[b].position.y;
                    vertex->z = offsetZ + points[b].position.z;
                    vertex->diffuse = (red << 16) | (green << 8) | blue | fade;
                    vertex->u = u2;
                    vertex->v = v2;
                    vertex++;
                    x = points[c].position.x + cameraX;
                    y = points[c].position.y + cameraY;
                    if (x < 0.0f)
                        x = -x;
                    if (y < 0.0f)
                        y = -y;
                    distance = x + y;
                    fade = 0;
                    if ((kind != 3 || (flags & 0x80)) && distance < limit) {
                        convertFloatToInt((1.0f - distance / limit) * 255.0f, &fade);
                        if (fade > 160)
                            fade = 160;
                        fade <<= 24;
                    }
                    red = context->colors[c].red.i;
                    green = context->colors[c].green.i;
                    blue = context->colors[c].blue.i;
                    vertex->x = offsetX + points[c].position.x;
                    vertex->y = offsetY + points[c].position.y;
                    vertex->z = offsetZ + points[c].position.z;
                    vertex->diffuse = (red << 16) | (green << 8) | blue | fade;
                    vertex->u = u3;
                    vertex->v = v3;
                    vertex++;
                }
                triangles[*pTriangleCount].indices[0] = *pCount;
                triangles[*pTriangleCount].indices[1] = *pCount + 1;
                triangles[*pTriangleCount].indices[2] = *pCount + 2;
                triangles[*pTriangleCount].kind = triangleKind;
                *pCount += 3;
                next = *list;
                *list = &triangles[*pTriangleCount];
                triangles[*pTriangleCount].next = next;
                if (kind == 4)
                    mark_texture_as_used(texture->detail);
                else
                    mark_texture_as_used(texture);
                (*pTriangleCount)++;
            }
next_face:;
        }
    } else {
        vertex->x = corners[0].x;
        vertex->y = corners[0].y;
        vertex->z = corners[0].z;
        vertex->diffuse = color;
        vertex->u = 0.0f;
        vertex->v = 1.0f;
        vertex++;
        vertex->x = corners[1].x;
        vertex->y = corners[1].y;
        vertex->z = corners[1].z;
        vertex->diffuse = color;
        vertex->u = 1.0f;
        vertex->v = 1.0f;
        vertex++;
        vertex->x = corners[2].x;
        vertex->y = corners[2].y;
        vertex->z = corners[2].z;
        vertex->diffuse = color;
        vertex->u = 0.0f;
        vertex->v = 0.0f;
        vertex++;
        vertex->x = corners[3].x;
        vertex->y = corners[3].y;
        vertex->z = corners[3].z;
        vertex->diffuse = color;
        vertex->u = 1.0f;
        vertex->v = 0.0f;
        vertex++;
        triangles[*pTriangleCount].indices[0] = g_iNumWorldAlphaVertices;
        triangles[*pTriangleCount].indices[1] = g_iNumWorldAlphaVertices + 1;
        triangles[*pTriangleCount].indices[2] = g_iNumWorldAlphaVertices + 2;
        triangles[*pTriangleCount].kind = triangleKind;
        next = *list;
        *list = &triangles[*pTriangleCount];
        triangles[*pTriangleCount].next = next;
        mark_texture_as_used(texture);
        (*pTriangleCount)++;
        triangles[*pTriangleCount].indices[0] = g_iNumWorldAlphaVertices + 1;
        triangles[*pTriangleCount].indices[1] = g_iNumWorldAlphaVertices + 2;
        triangles[*pTriangleCount].indices[2] = g_iNumWorldAlphaVertices + 3;
        triangles[*pTriangleCount].kind = triangleKind;
        g_iNumWorldAlphaVertices += 4;
        next = *list;
        *list = &triangles[*pTriangleCount];
        triangles[*pTriangleCount].next = next;
        mark_texture_as_used(texture);
        (*pTriangleCount)++;
    }
}
