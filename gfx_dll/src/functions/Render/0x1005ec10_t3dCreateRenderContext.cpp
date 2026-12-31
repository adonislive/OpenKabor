// 0x1005ec10 t3dCreateRenderContext: makes a render context, with room for the given number of render methods that the game sets itself.
// COMPILE_FLAGS: /O2
/* When the first t3dAllocateMemory fails, the context is given back without having been set, as in the Mac client. Each
   later failure frees what there is, sets the context to 0 and goes to the one return at the end; a return of its own
   there gives xor eax, eax where the DLL has xor esi, esi / mov eax, esi. None of these failures happens: t3dAllocateMemory
   0x10081140 never gives 0 for less than 100 MB (it ends the program when memory runs out). */
#include "Render.h"

T3D_RENDERCONTEXT* t3dCreateRenderContext(unsigned int numUserDefinedRenderMethods)
{
    T3D_RENDERCONTEXT* context;
    void* memory;
    unsigned int* method;
    unsigned int* end;

    memory = t3dAllocateMemory(sizeof(T3D_RENDERCONTEXT) + 0x1f);
    if (memory) {
        context = (T3D_RENDERCONTEXT*)(((unsigned int)memory + 0x1f) & ~0x1f);
        context->memory = memory;
        context->type = 0x37;
        context->transparentPen = 0xfd;
        context->bClearRenderBuffer = 0;
        context->backgroundPen = 0;
        context->backgroundRGB.r = 0;
        context->backgroundRGB.g = 0;
        context->backgroundRGB.b = 0;
        context->field_288 = 0;
        context->polygonCount = 0;
        context->regionCount = 0;
        context->field_4E8 = 0;
        context->rgbModel = 0;
        context->hybridColorModel = 0;
        context->maxPoints = 0;
        context->maxFaces = 0;
        context->faceSides = NULL;
        context->pointsInView = NULL;
        context->pointClipFlags = NULL;
        context->points = NULL;
        context->colors = NULL;
        context->specularColors = NULL;
        context->pointVertexIndexes = NULL;
        context->field_49C = 0;
        context->field_4B4 = 0;
        context->field_4C4 = 0;
        context->field_4C8 = 0;
        context->field_130 = 0;
        context->field_134 = 0;
        context->field_4CC = 0;
        context->shadeTable = NULL;
        context->field_168 = 0;
        context->field_16C = NULL;
        context->field_4D8 = 0;
        context->bTessellation = 0;
        context->tessellationIntensityThreshold = 0.1f;
        context->tessellationAngleThreshold = -1.0f;
        context->bTessellationMultiPolygon = 0;
        if (isMMXSupported())
            context->bMMXEnabled = 1;
        else
            context->bMMXEnabled = 0;
        context->field_3C4 = 1;
        context->field_504 = 0;
        context->field_284 = NULL;
        context->field_280 = 0;
        context->maxPolygonPoints = 0x400;
        context->polygonPoints = (T3D_XYZ*)t3dAllocateMemory(0x400 * sizeof(T3D_XYZ));
        if (!context->polygonPoints) {
            context->maxPolygonPoints = 0;
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        if (_t3dCreateClippingLists(context, 0x20) < 0) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        if (_t3dCreateDagStack(context, 0x40) < 0) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->numUserDefinedRenderMethods = numUserDefinedRenderMethods;
        if (numUserDefinedRenderMethods > 0) {
            g_pRenderMethodAssignment = context->userDefinedRenderMethods =
                (unsigned int*)t3dAllocateMemory(numUserDefinedRenderMethods * sizeof(unsigned int));
            if (!context->userDefinedRenderMethods) {
                context->numUserDefinedRenderMethods = 0;
                t3dDestroyRenderContext(NULL, context);
                context = NULL;
                goto done;
            }
            for (method = context->userDefinedRenderMethods, end = method + numUserDefinedRenderMethods; method < end; method++)
                *method = 7;
        } else
            context->userDefinedRenderMethods = NULL;
        context->drawItems = t3dAllocateMemory(0x20 * 0x14);        /* 0x20 T3DDrawItems (t3dRenderPartialScene 0x1005fa20) */
        if (!context->drawItems) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->maxDrawItems = 0x20;
        context->field_428 = t3dAllocateMemory(0xC);
        if (!context->field_428) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->field_42C = t3dAllocateMemory(4);
        if (!context->field_42C) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->field_424 = 1;
        context->fogControl = 0;
        context->fogStartDistance = 0;
        context->noFogDistance = 0.0f;
        context->maxFogDistance = 1.0f;
        context->inverseMaxFogDistance = 1.0f;
        context->texture2TexturedProportion = 1.0f;
        context->texture2Texture4Proportion = 0.0f;
        context->bTexture2Proportions = 0;
        context->field_288 = 0;
        context->bZBuffering = 0;
        context->field_43C = 0;
        context->ditherTable = _t3dgGlobals.ditherTable;
        context->faceSides = (unsigned char*)t3dAllocateMemory(1000);
        if (!context->faceSides) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->maxFaces = 1000;
        context->pointsInView = (unsigned char*)t3dAllocateMemory(1000);
        if (!context->pointsInView) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->pointClipFlags = t3dAllocateMemory(1000);
        if (!context->pointClipFlags) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->points = (T3D_XYZ*)t3dAllocateMemory(1000 * sizeof(T3D_XYZ));
        if (!context->points) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->colors = (T3D_RGBUNION*)t3dAllocateMemory(1000 * sizeof(T3D_RGBUNION));
        if (!context->colors) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->specularColors = (T3D_RGBUNION*)t3dAllocateMemory(1000 * sizeof(T3D_RGBUNION));
        if (!context->specularColors) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
        context->pointVertexIndexes = t3dAllocateMemory(1000 * 4);
        if (!context->pointVertexIndexes) {
            t3dDestroyRenderContext(NULL, context);
            context = NULL;
            goto done;
        }
    }
done:
    return context;
}
