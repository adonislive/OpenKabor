// 0x1005f060 t3dDestroyRenderContext: frees a render context and all it holds; the first argument is not used. Gives 1.
// COMPILE_FLAGS: /O2
/* One return at the end, with the result in a variable that the two checks set: only so the DLL's code comes out (the
   last 1 is kept in a register through the last frees). */
#include "Render.h"

int t3dDestroyRenderContext(void* unused, T3D_RENDERCONTEXT* context)
{
    int result = 1;

    if (context) {
        if (context->field_16C)
            t3dFreeMemory(context->field_16C);
        if (context->shadeTable)
            t3dFreeMemory(context->shadeTable);
        if (context->drawItems)
            t3dFreeMemory(context->drawItems);
        if (context->field_428)
            t3dFreeMemory(context->field_428);
        if (context->field_42C)
            t3dFreeMemory(context->field_42C);
        context->maxPolygonPoints = 0;
        if (context->polygonPoints) {
            t3dFreeMemory(context->polygonPoints);
            context->polygonPoints = NULL;
        }
        result = _t3dDestroyClippingLists(context);
        if (result >= 0) {
            if (context->field_284)
                t3dFreeMemory(context->field_284);
            result = _t3dDestroyDagStack(context);
            if (result >= 0) {
                context->numUserDefinedRenderMethods = 0;
                if (context->userDefinedRenderMethods) {
                    t3dFreeMemory(context->userDefinedRenderMethods);
                    context->userDefinedRenderMethods = NULL;
                }
                result = 1;
                if (context->faceSides)
                    t3dFreeMemory(context->faceSides);
                if (context->pointsInView)
                    t3dFreeMemory(context->pointsInView);
                if (context->pointClipFlags)
                    t3dFreeMemory(context->pointClipFlags);
                if (context->points)
                    t3dFreeMemory(context->points);
                if (context->colors)
                    t3dFreeMemory(context->colors);
                if (context->specularColors)
                    t3dFreeMemory(context->specularColors);
                if (context->pointVertexIndexes)
                    t3dFreeMemory(context->pointVertexIndexes);
                t3dFreeMemory(context->memory);
            }
        }
    }
    return result;
}
