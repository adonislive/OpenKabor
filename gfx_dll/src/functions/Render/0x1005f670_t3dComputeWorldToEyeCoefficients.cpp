// 0x1005f670 _t3dComputeWorldToEyeCoefficients: the render context's numbers for turning places in the world into the camera's view.
// Gives 1, or -8213 when half of the view's angle is below 1 or from 128 on (a quarter of a full turn). A fraction of that angle is cut off:
// the DLL's own mistake, as in t3dComputeCameraWorldToEyeCoefficients 0x10041aa0. Only s3dPickObjectOnScreen 0x10008530 calls this one.
// The brackets around each computed value matter: each is one step more for the compiler's scheduler, and they decide where its
// first stretch of 81 steps ends. The name is as in the Mac symbols.
// COMPILE_FLAGS: /O2
#include "Render.h"
#include "Mfloat.h"

extern "C" int _t3dComputeWorldToEyeCoefficients(T3D_RENDERCONTEXT* context, T3D_CAMERA* camera)
{
    float cosHeading, cosRoll, cosPitch, sinHeading, sinRoll, sinPitch;
    float cotangent, aspectCotangent;
    float t, b;
    float scaleX, scaleY;
    unsigned int angle;
    int result = 1;

    cosHeading = t3dFloatCosine(camera->heading);
    cosRoll = t3dFloatCosine(camera->roll);
    cosPitch = t3dFloatCosine(camera->pitch);
    sinHeading = t3dFloatSine(camera->heading);
    sinRoll = t3dFloatSine(camera->roll);
    sinPitch = t3dFloatSine(camera->pitch);
    angle = (unsigned int)camera->halfViewAngle;
    if (angle >= 1 && angle < 128) {
        context->worldToEye[2][2] = sinPitch;
        context->worldToEye[0][2] = (cosPitch * cosHeading);
        context->worldToEye[1][2] = (sinHeading * cosPitch);
        context->worldToEye[2][0] = (-(sinRoll * cosPitch));
        context->worldToEye[2][1] = (cosPitch * cosRoll);
        context->worldToEye[0][0] = (sinPitch * sinRoll * cosHeading + sinHeading * cosRoll);
        t = (-(cosRoll * cosHeading));
        context->worldToEye[1][0] = (t + sinPitch * sinRoll * sinHeading);
        b = (sinPitch * cosRoll);
        context->worldToEye[0][1] = (sinRoll * sinHeading - b * cosHeading);
        context->worldToEye[1][1] = (-(sinRoll * cosHeading) - b * sinHeading);
        cotangent = t3dg_pMathVars->arcTanTree[angle].cotangent;
        scaleX = context->scaleX;
        context->worldToClipX[0] = (context->worldToEye[0][0] * cotangent);
        context->worldToScreenX[0] = (context->worldToClipX[0] * scaleX);
        context->worldToClipX[1] = (context->worldToEye[1][0] * cotangent);
        context->worldToScreenX[1] = (context->worldToClipX[1] * scaleX);
        context->worldToClipX[2] = (context->worldToEye[2][0] * cotangent);
        context->worldToScreenX[2] = (context->worldToClipX[2] * scaleX);
        aspectCotangent = (cotangent * camera->aspectRatio);
        scaleY = context->scaleY;
        context->worldToClipY[0] = (context->worldToEye[0][1] * aspectCotangent);
        context->worldToScreenY[0] = (context->worldToClipY[0] * scaleY);
        context->worldToClipY[1] = (context->worldToEye[1][1] * aspectCotangent);
        context->worldToScreenY[1] = (context->worldToClipY[1] * scaleY);
        context->worldToClipY[2] = (context->worldToEye[2][1] * aspectCotangent);
        context->worldToScreenY[2] = (context->worldToClipY[2] * scaleY);
        context->viewCotangentY = aspectCotangent;
        context->viewCotangentX = cotangent;
        context->viewCotangentProduct = aspectCotangent * cotangent;
        context->inverseCotangentXSquared = 1.0f / (cotangent * cotangent);
        context->inverseCotangentYSquared = 1.0f / (aspectCotangent * aspectCotangent);
    } else
        result = -8213;
    return result;
}
