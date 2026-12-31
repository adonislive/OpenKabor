/* 0x10041430 _t3dRenderBlitSprite: draws a blit sprite at a place in the world, always facing the view and turned by `angle` (512 to the
   circle); each corner is `scale` from the middle. Out of view, nothing is done. When the next frame of its simple sprite is due, that
   comes first; with skipFrames as many frames are passed over as it is late. `renderInfo` gets the bitmap and gives the color, and the
   four corners go to t3dDeferPolygon. Always gives 0. The animation goes on here even when the simple sprite is suspended (flag 8). Two
   mistakes of the DLL itself: with skipFrames and an update interval of 0 it divides by 0, which ends the game, and with an angle of -65
   or less it reads in front of its sine and cosine tables. In front of the cosines are whole numbers (sineFix16 in Mfloat.h), which for
   angles down to -319 are no valid floats: the corners then have no place at all. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "BlitSpr.h"

extern "C" int _t3dRenderBlitSprite(BlitSprite* sprite, T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_RENDERINFO* renderInfo,
                                    T3D_XYZ* place, float angle, float scale)
{
    int planes;
    unsigned int method;
    SimpleSprite* simple;
    unsigned int late;
    T3DPoint* point;
    float width, height;
    double x, y, z;                         /* double: the DLL keeps all three on the x87 stack to the end */
    float eyeX, eyeY, eyeZ;
    float sine, cosine;
    int i;

    planes = _t3dClipWorldSpaceSpherical(&context->frustum, place, scale * 1.414214f);
    if (planes != -1) {
        context->clipFlags = planes;
        method = sprite->renderMethod;
        if (method & 0x80000000)
            method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
        simple = (SimpleSprite*)sprite->simpleSprite;
        if (simple->definition->numFrames > 1 && simple->nextUpdateTime < world->time) {
            if (simple->skipFrames) {
                unsigned int delay = simple->updateInterval;      /* a local here, but not below: it decides the registers */

                late = world->time - simple->nextUpdateTime;
                if (late > delay * 16) {
                    simple->currentFrame += late / delay + 1;
                    simple->currentFrame %= simple->definition->numFrames;
                    late -= late / delay * delay;
                } else {
                    while (late > delay) {
                        simple->currentFrame++;
                        if (simple->currentFrame >= simple->definition->numFrames)
                            simple->currentFrame = 0;
                        late -= delay;
                    }
                    simple->currentFrame++;
                    if (simple->currentFrame >= simple->definition->numFrames)
                        simple->currentFrame = 0;
                }
                simple->nextUpdateTime = world->time - late + delay;
            } else {
                simple->currentFrame++;
                if (simple->currentFrame >= simple->definition->numFrames)
                    simple->currentFrame = 0;
                simple->nextUpdateTime = simple->updateInterval + world->time;
            }
            simple->currentBMInfo = simple->definition->bmInfoList[simple->currentFrame];
        }
        renderInfo->simpleSprite = (T3D_OBJECT*)*simple->currentBMInfo;
        width = scale * context->cotangentX;
        height = scale * context->cotangentY;
        x = context->minusCameraX + place->x;
        y = context->minusCameraY + place->y;
        z = context->minusCameraZ + place->z;
        eyeX = context->worldToClipX[0] * x + context->worldToClipX[1] * y + context->worldToClipX[2] * z;
        eyeY = context->worldToClipY[0] * x + context->worldToClipY[1] * y + context->worldToClipY[2] * z;
        eyeZ = context->worldToEye[0][2] * x + context->worldToEye[1][2] * y + context->worldToEye[2][2] * z;
        i = (int)angle + 64;
        if (i >= 512)
            i -= ((unsigned int)i >> 9) * 512;
        sine = t3dg_pMathVars->sine[i];
        cosine = t3dg_pMathVars->cosine[i];
        point = context->clipVertA;
        point->u = 1.0f;
        point->v = 1.0f;
        point->x = cosine * width + eyeX;
        point->y = sine * height + eyeY;
        point->z = eyeZ;
        point->r = renderInfo->color.r;
        point->g = renderInfo->color.g;
        point->b = renderInfo->color.b;
        point++;
        point->u = 1.0f;
        point->v = 0.0f;
        point->x = sine * width + eyeX;
        point->y = eyeY - cosine * height;
        point->z = eyeZ;
        point->r = renderInfo->color.r;
        point->g = renderInfo->color.g;
        point->b = renderInfo->color.b;
        point++;
        point->u = 0.0f;
        point->v = 0.0f;
        point->x = eyeX - cosine * width;
        point->y = eyeY - sine * height;
        point->z = eyeZ;
        point->r = renderInfo->color.r;
        point->g = renderInfo->color.g;
        point->b = renderInfo->color.b;
        point++;
        point->x = eyeX - sine * width;
        point->y = cosine * height + eyeY;
        point->z = eyeZ;
        point->u = 0.0f;
        point->v = 1.0f;
        point->r = renderInfo->color.r;
        point->g = renderInfo->color.g;
        point->b = renderInfo->color.b;
        t3dDeferPolygon(context, NULL, 4, renderInfo, method | 0x40000000);   /* the points have their colors already */
    }
    return 0;
}
