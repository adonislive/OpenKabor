/* 0x1004af00 s3dTransformDMSkinSpriteVerticesToEyeSpace2 (named as in the Mac and PPC clients, transformAndRenderSpriteLighting here
   before): takes the points of a DM sprite hung on the parts of a hierarchical sprite straight to the camera's space, into the render
   context's points: for each run of points, the matrix of its part as s3dSetDMSkinSpriteDAGObjectToEyeTransform 0x1004bd50 makes it
   (written out here, with the context's rows and offset and the sprite's center copied first), then the points in use through
   s3dCulledTransform4x3. The actor is not used. */
/* The start's statement order decides the registers (data, point, end, then the center, the context's rows and offset, then
   out, run, used). The first seven outputs (m[0][0]..m[2][0]) are written as statement sums, z term first, the rest as one
   expression each: c2 places the call's set-up (used pushed, esi cleared, m's address) among m[3][0]'s x87 code by the
   number of statements before it, as in the DLL (with six it lands later, with eight or nine earlier). */
// COMPILE_FLAGS: /O2
#include "PaintDMs.h"
extern "C" {
#include "Dmsprite.h"
#include "Hsprite.h"
#include "Zoneapi.h"
#include "RenderFunctions.h"
}

extern "C" void s3dTransformDMSkinSpriteVerticesToEyeSpace2(S3D_DMSPRITEINSTANCE* sprite, T3D_ACTORINSTANCE* actor, T3D_HIERARCHICALSPRITEINSTANCE* hsprite,
                                                 T3D_RENDERCONTEXT* context)
{
    float m[4][3];
    DMSpriteData* data;
    T3D_XYZ* point;
    T3D_XYZ* end;
    T3D_XYZ* out;
    unsigned char* used;
    DMSkinRun* run;
    unsigned int n;
    T3DPlacement* place;
    float cx, cy, cz;
    float clipX0, clipX1, clipX2;
    float clipY0, clipY1, clipY2;
    float eyeZ0, eyeZ1, eyeZ2;
    float minusCameraX, minusCameraY, minusCameraZ;
    float x, y, z;
    float t;

    data = sprite->definition->data;
    point = data->vertices;
    end = point + data->numVertices;
    cx = sprite->centerOffset.x;
    cy = sprite->centerOffset.y;
    cz = sprite->centerOffset.z;
    clipX0 = context->worldToClipX[0];
    clipX1 = context->worldToClipX[1];
    clipX2 = context->worldToClipX[2];
    clipY0 = context->worldToClipY[0];
    clipY1 = context->worldToClipY[1];
    clipY2 = context->worldToClipY[2];
    eyeZ0 = context->worldToEye[0][2];
    eyeZ1 = context->worldToEye[1][2];
    eyeZ2 = context->worldToEye[2][2];
    minusCameraX = context->minusCameraX;
    minusCameraY = context->minusCameraY;
    minusCameraZ = context->minusCameraZ;
    out = context->points;
    run = data->skinRuns;
    used = data->vertexUsed;
    for (; point < end; run++) {
        place = (T3DPlacement*)hsprite->dags[run->dag].objectToWorld;
        x = place->axes[0][0];
        y = place->axes[0][1];
        z = place->axes[0][2];
        t = z * clipX2;
        t += y * clipX1;
        t += x * clipX0;
        m[0][0] = t;
        t = z * clipY2;
        t += y * clipY1;
        t += x * clipY0;
        m[0][1] = t;
        t = z * eyeZ2;
        t += y * eyeZ1;
        t += x * eyeZ0;
        m[0][2] = t;
        x = place->axes[1][0];
        y = place->axes[1][1];
        z = place->axes[1][2];
        t = z * clipX2;
        t += y * clipX1;
        t += x * clipX0;
        m[1][0] = t;
        t = z * clipY2;
        t += y * clipY1;
        t += x * clipY0;
        m[1][1] = t;
        t = z * eyeZ2;
        t += y * eyeZ1;
        t += x * eyeZ0;
        m[1][2] = t;
        x = place->axes[2][0];
        y = place->axes[2][1];
        z = place->axes[2][2];
        t = z * clipX2;
        t += y * clipX1;
        t += x * clipX0;
        m[2][0] = t;
        m[2][1] = x * clipY0 + y * clipY1 + z * clipY2;
        m[2][2] = x * eyeZ0 + y * eyeZ1 + z * eyeZ2;
        x = cz * place->axes[2][0];
        x += cy * place->axes[1][0];
        x += cx * place->axes[0][0];
        x += place->position.x;
        x += minusCameraX;
        y = cz * place->axes[2][1];
        y += cy * place->axes[1][1];
        y += cx * place->axes[0][1];
        y += place->position.y;
        y += minusCameraY;
        z = cx * place->axes[0][2];
        z += cz * place->axes[2][2];
        z += cy * place->axes[1][2];
        z += place->position.z;
        z += minusCameraZ;
        m[3][0] = x * clipX0 + y * clipX1 + z * clipX2;
        m[3][1] = x * clipY0 + y * clipY1 + z * clipY2;
        m[3][2] = x * eyeZ0 + y * eyeZ1 + z * eyeZ2;
        n = run->count;
        s3dCulledTransform4x3(point, out, m, n, used);
        point += n;
        out += n;
        used += n;
    }
}
