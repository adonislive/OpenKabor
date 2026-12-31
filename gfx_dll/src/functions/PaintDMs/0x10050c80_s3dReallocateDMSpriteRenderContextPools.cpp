/* 0x10050c80 s3dReallocateDMSpriteRenderContextPools (named as in the Mac and PPC clients, allocateMeshRenderBuffers here before):
   makes the render context's buffers for the points and faces of a DM sprite definition big enough for it (made by s3dDefineDMSprite:
   its data, else by s3dDefineDMSprite2: its data2). The buffers only grow; maxPoints and maxFaces keep how many points and faces they
   hold. Gives 0, -49858 when the memory for one of them can't be had. */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
}

extern "C" {
void* t3dReallocateMemory(void* old, unsigned int size);     /* 0x10081280 */
}

extern "C" int s3dReallocateDMSpriteRenderContextPools(T3D_RENDERCONTEXT* context, S3D_DMSPRITEDEFINITION* mesh)
{
    int result = 0;
    unsigned int pointCount;
    unsigned int faceCount;

    if (mesh->data) {
        pointCount = mesh->data->numVertices;
        faceCount = mesh->data->numFaces;
    } else {
        pointCount = mesh->data2->numVertices;
        faceCount = mesh->data2->numFaces;
    }
    if ((unsigned int)context->maxPoints < pointCount) {
        context->pointsInView = (unsigned char*)t3dReallocateMemory(context->pointsInView, pointCount);
        if (!context->pointsInView) {
            result = -49858;
            goto done;
        }
        context->pointClipFlags = t3dReallocateMemory(context->pointClipFlags, pointCount);
        if (!context->pointClipFlags) {
            result = -49858;
            goto done;
        }
        context->points = (T3D_XYZ*)t3dReallocateMemory(context->points, pointCount * 12);
        if (!context->points) {
            result = -49858;
            goto done;
        }
        context->colors = (T3D_RGBUNION*)t3dReallocateMemory(context->colors, pointCount * 12);
        if (!context->colors) {
            result = -49858;
            goto done;
        }
        context->specularColors = (T3D_RGBUNION*)t3dReallocateMemory(context->specularColors, pointCount * 12);
        if (!context->specularColors) {
            result = -49858;
            goto done;
        }
        context->pointVertexIndexes = t3dReallocateMemory(context->pointVertexIndexes, pointCount * 4);
        if (!context->pointVertexIndexes) {
            result = -49858;
            goto done;
        }
        context->maxPoints = pointCount;
    }
    if ((unsigned int)context->maxFaces < faceCount) {
        context->faceSides = (unsigned char*)t3dReallocateMemory(context->faceSides, faceCount);
        if (!context->faceSides) {
            result = -49858;
            goto done;
        }
        context->maxFaces = faceCount;
    }
done:
    return result;
}
