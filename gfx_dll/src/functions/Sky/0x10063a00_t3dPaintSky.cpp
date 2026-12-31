/* 0x10063a00 t3dPaintSky: draws the sky of the kind that t3dSetSky chose, around the camera and 5000 times its own size: the first
   shell, over it the hierarchical sprite (the sun, the moon and so on), each part at the place of its track for sky->timeOfDay, and the
   second shell when bDualLayer is 1. The kinds 11 to 16 have no such sprite. Always gives 0.
   The DLL's own mistake: t3dInitSky 0x10060990 takes shells of either kind of mesh, but this one reads data2 of each, so a shell made by
   s3dDefineDMSprite (its data2 is 0) would end the program. */
// COMPILE_FLAGS: /O2
/* What the source has to keep for the same code:
   - At most one pair of brackets in the three sums of matrix[9..11]: each pair is one more step for the compiler, and with two the second
     memset of the shell loads its value and copies its count in another order.
   - The bracket round the product with z in matrix[9], and two pairs round products of the first matrix (any two behind matrix[0]; here
     the last two): they count, modulo 4, for the order z, x, y in the six sums. That is why the first matrix is written out here. */
#include "Sky.h"

extern "C" int t3dPaintSky(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_SKY* sky)
{
    S3D_DMSPRITEINSTANCE* first = NULL;
    S3D_DMSPRITEINSTANCE* second = NULL;
    T3D_HIERARCHICALSPRITEINSTANCE* sprite = NULL;
    T3D_ACTORINSTANCE* actor = NULL;
    unsigned int* firstColors = NULL;
    unsigned int* secondColors = NULL;
    float matrix[12];
    S3D_DMSPRITEDEFINITION* mesh;
    unsigned int pointCount, faceCount;

    context->lightCount = 0;
    matrix[0] = context->worldToClipX[0] * 5000.0f;
    matrix[1] = context->worldToClipY[0] * 5000.0f;
    matrix[2] = context->worldToEye[0][2] * 5000.0f;
    matrix[3] = context->worldToClipX[1] * 5000.0f;
    matrix[4] = context->worldToClipY[1] * 5000.0f;
    matrix[5] = context->worldToEye[1][2] * 5000.0f;
    matrix[6] = context->worldToClipX[2] * 5000.0f;
    matrix[7] = (context->worldToClipY[2] * 5000.0f);
    matrix[8] = (context->worldToEye[2][2] * 5000.0f);
    bPreSkyFogEnabled = _t3dgGlobals.device.bFogEnabled;
    if (sky->type == 0) {
        first = sky->layer11;
        sprite = sky->layer12;
        second = sky->layer13;
        actor = &sky->layer12Actor;
        firstColors = sky->vertexToColorMaps[0][0];
        secondColors = sky->vertexToColorMaps[0][1];
    } else if (sky->type == 1) {
        first = sky->layer21;
        sprite = sky->layer12;
        second = sky->layer23;
        actor = &sky->layer12Actor;
        firstColors = sky->vertexToColorMaps[1][0];
        secondColors = sky->vertexToColorMaps[1][1];
    } else if (sky->type == 2) {
        first = sky->layer31;
        sprite = sky->layer32;
        second = sky->layer33;
        actor = &sky->layer12Actor;
        firstColors = sky->vertexToColorMaps[2][0];
        secondColors = sky->vertexToColorMaps[2][1];
    } else if (sky->type == 3) {
        first = sky->layer41;
        sprite = sky->layer12;
        second = sky->layer43;
        actor = &sky->layer12Actor;
        firstColors = sky->vertexToColorMaps[3][0];
        secondColors = sky->vertexToColorMaps[3][1];
    } else if (sky->type == 4) {
        first = sky->layer51;
        sprite = sky->layer12;
        second = sky->layer53;
        actor = &sky->layer12Actor;
        firstColors = sky->vertexToColorMaps[4][0];
        secondColors = sky->vertexToColorMaps[4][1];
    } else if (sky->type == 5) {
        first = sky->layer61;
        sprite = sky->layer62;
        second = sky->layer63;
        actor = &sky->layer62Actor;
        firstColors = sky->vertexToColorMaps[5][0];
        secondColors = sky->vertexToColorMaps[5][1];
    } else if (sky->type == 6) {
        first = sky->layers[0][0];
        sprite = sky->layer62;
        second = sky->layers[0][1];
        actor = &sky->layer62Actor;
        firstColors = sky->vertexToColorMaps[6][0];
        secondColors = sky->vertexToColorMaps[6][1];
    } else if (sky->type == 7) {
        first = sky->layers[1][0];
        sprite = sky->layer62;
        second = sky->layers[1][1];
        actor = &sky->layer62Actor;
        firstColors = sky->vertexToColorMaps[7][0];
        secondColors = sky->vertexToColorMaps[7][1];
    } else if (sky->type == 8) {
        first = sky->layers[2][0];
        sprite = sky->layer62;
        second = sky->layers[2][1];
        actor = &sky->layer62Actor;
        firstColors = sky->vertexToColorMaps[8][0];
        secondColors = sky->vertexToColorMaps[8][1];
    } else if (sky->type == 9) {
        first = sky->layers[3][0];
        sprite = sky->layer62;
        second = sky->layers[3][1];
        actor = &sky->layer62Actor;
        firstColors = sky->vertexToColorMaps[9][0];
        secondColors = sky->vertexToColorMaps[9][1];
    } else if (sky->type == 10) {
        first = sky->layers[4][0];
        sprite = sky->layer62;
        second = sky->layers[4][1];
        actor = &sky->layer62Actor;
        firstColors = sky->vertexToColorMaps[10][0];
        secondColors = sky->vertexToColorMaps[10][1];
    } else if (sky->type == 11) {
        first = sky->layers[5][0];
        sprite = NULL;
        second = sky->layers[5][1];
        actor = NULL;
        firstColors = sky->vertexToColorMaps[11][0];
        secondColors = sky->vertexToColorMaps[11][1];
    } else if (sky->type == 12) {
        first = sky->layers[6][0];
        sprite = NULL;
        second = sky->layers[6][1];
        actor = NULL;
        firstColors = sky->vertexToColorMaps[12][0];
        secondColors = sky->vertexToColorMaps[12][1];
    } else if (sky->type == 13) {
        first = sky->layers[7][0];
        sprite = NULL;
        second = sky->layers[7][1];
        actor = NULL;
        firstColors = sky->vertexToColorMaps[13][0];
        secondColors = sky->vertexToColorMaps[13][1];
    } else if (sky->type == 14) {
        first = sky->layers[8][0];
        sprite = NULL;
        second = sky->layers[8][1];
        actor = NULL;
        firstColors = sky->vertexToColorMaps[14][0];
        secondColors = sky->vertexToColorMaps[14][1];
    } else if (sky->type == 15) {
        first = sky->layers[9][0];
        sprite = NULL;
        second = sky->layers[9][1];
        actor = NULL;
        firstColors = sky->vertexToColorMaps[15][0];
        secondColors = sky->vertexToColorMaps[15][1];
    } else if (sky->type == 16) {
        first = sky->layers[10][0];
        sprite = NULL;
        second = sky->layers[10][1];
        actor = NULL;
        firstColors = sky->vertexToColorMaps[16][0];
        secondColors = sky->vertexToColorMaps[16][1];
    }

    if (first) {
        turnOffFogAndDepthBuffer();
        context->regionClipFlags = ~0x20;   /* cut off at each side of the view but the far one */
        context->clipFlags = ~0x20;
        mesh = first->definition;
        s3dReallocateDMSpriteRenderContextPools(context, mesh);
        SKY_MATRIX(matrix, context);
        matrix[9] = matrix[0] * first->centerOffset.x + matrix[3] * first->centerOffset.y + (matrix[6] * first->centerOffset.z);
        matrix[10] = matrix[1] * first->centerOffset.x + matrix[4] * first->centerOffset.y + matrix[7] * first->centerOffset.z;
        matrix[11] = matrix[2] * first->centerOffset.x + matrix[5] * first->centerOffset.y + matrix[8] * first->centerOffset.z;
        faceCount = mesh->data2->numFaces;
        pointCount = mesh->data2->numVertices;
        memset(context->faceSides, 1, faceCount);
        memset(context->pointsInView, 1, pointCount);
        transformVerticesByMatrix(mesh->data2->vertices, context->points, matrix, pointCount, context->pointsInView);
        t3dFillSkyColors(firstColors, context->colors, sky, pointCount);
        s3dCulledColorConvert(context->colors, pointCount, context->pointsInView);
        s3dUpdateMaterialPaletteAnimations(mesh->data2->materialPalette, context);
        s3dSetDMSpriteClipFlagsInEyeSpace(context, first->definition);
        s3dProcessDMSpriteInEyeSpace4(world, context, first->definition, first->materialPalette);
        t3dRenderDeferredPolygons();
        t3dRenderTransDeferredPolygons();
        t3dRenderTranslDeferredPolygons();
    }

    if (sprite && actor) {
        T3D_DAG* dag;
        T3D_DAG* end;
        float timeOfDay;

        turnOffFogAndDepthBuffer();
        context->regionClipFlags = ~0x20;   /* cut off at each side of the view but the far one */
        context->clipFlags = ~0x20;
        actor->location.position.x = -context->minusCameraX;
        actor->location.position.y = -context->minusCameraY;
        actor->location.position.z = -context->minusCameraZ;
        actor->scaleFactor = 5000.0f;
        actor->flags |= 0x20000000;         /* its matrices are to be made again */
        context->sprite = sprite;
        timeOfDay = sky->timeOfDay;
        dag = sprite->dags;
        end = dag + sprite->numDags;
        for (; dag < end; dag++)
        {
            unsigned int frames = t3dGetTrackNumFrames(dag->track);
            t3dSetDagToThisFrameAndTime(dag, 0, world->time - (int)(dag->timing.updateInterval * frames * timeOfDay));
        }
        bSetSpriteClipFlags = 0;   /* 0x100f63ec */
        _t3dPaintHierarchicalSprite(world, context, actor);
        bSetSpriteClipFlags = 1;   /* 0x100f63ec */
        t3dRenderDeferredPolygons();
        t3dRenderTransDeferredPolygons();
        t3dRenderTranslDeferredPolygons();
    }

    if (sky->bDualLayer == 1 && second) {
        turnOffFogAndDepthBuffer();
        context->regionClipFlags = ~0x20;   /* cut off at each side of the view but the far one */
        context->clipFlags = ~0x20;
        mesh = second->definition;
        s3dReallocateDMSpriteRenderContextPools(context, mesh);
        SKY_MATRIX(matrix, context);
        matrix[9] = matrix[0] * second->centerOffset.x + matrix[3] * second->centerOffset.y + (matrix[6] * second->centerOffset.z);
        matrix[10] = matrix[1] * second->centerOffset.x + matrix[4] * second->centerOffset.y + matrix[7] * second->centerOffset.z;
        matrix[11] = matrix[2] * second->centerOffset.x + matrix[5] * second->centerOffset.y + matrix[8] * second->centerOffset.z;
        faceCount = mesh->data2->numFaces;
        pointCount = mesh->data2->numVertices;
        memset(context->faceSides, 1, faceCount);
        memset(context->pointsInView, 1, pointCount);
        transformVerticesByMatrix(mesh->data2->vertices, context->points, matrix, pointCount, context->pointsInView);
        t3dFillSkyColors(secondColors, context->colors, sky, mesh->data2->numVertices);
        s3dCulledColorConvert(context->colors, pointCount, context->pointsInView);
        s3dUpdateMaterialPaletteAnimations(mesh->data2->materialPalette, context);
        s3dSetDMSpriteClipFlagsInEyeSpace(context, second->definition);
        s3dProcessDMSpriteInEyeSpace4(world, context, second->definition, second->materialPalette);
        t3dRenderDeferredPolygons();
        t3dRenderTransDeferredPolygons();
        t3dRenderTranslDeferredPolygons();
    }
    restoreFogAndDepthBuffer();
    return 0;
}
