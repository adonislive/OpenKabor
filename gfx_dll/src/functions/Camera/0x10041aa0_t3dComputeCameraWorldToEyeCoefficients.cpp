/* 0x10041aa0 t3dComputeCameraWorldToEyeCoefficients: works out a camera's axes from the way it looks, and how far a place in front of it
   is from the middle of the picture. Gives 1, -1 for a picture without a size or a halfViewAngle below 1 or from 128 on (512 to the circle).
   The DLL's own mistake: a fraction of halfViewAngle is cut off here, because the angle is looked up in a table. _setD3DMatrixPipe 0x10064880,
   t3dSetCameraFrustum 0x10041df0, t3dDPVSCameraSetup 0x1007e970 and the spell effects (CParticleSystem::ProcessFrame 0x10055ef0) take the
   exact angle, so with a fraction the two don't fit together. With eqgame's own 110 and 86 it is a whole number, 55 and 43.
   The parentheses around a whole product or a table read make no code, but each pair counts as a step for the compiler, and where its
   stretches of 82 steps end decides where it puts the integer copies among the x87 code. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Mfloat.h"

float t3dFloatSine(float angle);                              /* 0x1007c0a0 */
float t3dFloatCosine(float angle);                            /* 0x1007c130 */
}

extern "C" int t3dComputeCameraWorldToEyeCoefficients(T3D_CAMERA* camera)
{
    int result = 1;
    unsigned int angle;
    float cosHeading, cosPitch, cosRoll;
    float sinHeading, sinPitch, sinRoll;
    float a, b;

    if (!camera->renderBufferWidth || !camera->renderBufferHeight)
        result = -1;
    else {
        camera->scaleX = camera->renderBufferWidth * 0.5f;
        camera->scaleY = camera->renderBufferHeight * 0.5f;
        angle = (unsigned int)camera->halfViewAngle;
        if (angle < 1 || angle >= 128)
            result = -1;
        else {
            cosHeading = t3dFloatCosine(camera->heading);
            cosRoll = t3dFloatCosine(camera->roll);
            cosPitch = t3dFloatCosine(camera->pitch);
            sinHeading = t3dFloatSine(camera->heading);
            sinRoll = t3dFloatSine(camera->roll);
            sinPitch = t3dFloatSine(camera->pitch);
            a = sinPitch * sinRoll;
            b = sinPitch * cosRoll;
            camera->worldToEye[2][2] = sinPitch;
            camera->worldToEye[0][2] = (cosPitch * cosHeading);
            camera->worldToEye[1][2] = (sinHeading * cosPitch);
            camera->worldToEye[2][0] = (-(sinRoll * cosPitch));
            camera->worldToEye[2][1] = cosPitch * cosRoll;
            camera->worldToEye[0][0] = (a * cosHeading) + (sinHeading * cosRoll);
            camera->worldToEye[1][0] = (-(cosRoll * cosHeading)) + (a * sinHeading);
            camera->worldToEye[0][1] = (sinRoll * sinHeading) - (b * cosHeading);
            camera->worldToEye[1][1] = (-(sinRoll * cosHeading)) - (b * sinHeading);
            camera->cotangentX = (t3dg_pMathVars->arcTanTree[angle].cotangent);
            camera->worldToClipX[0] = (camera->worldToEye[0][0] * camera->cotangentX);
            camera->worldToScreenX[0] = camera->worldToClipX[0] * camera->scaleX;
            camera->worldToClipX[1] = camera->worldToEye[1][0] * camera->cotangentX;
            camera->worldToScreenX[1] = camera->worldToClipX[1] * camera->scaleX;
            camera->worldToClipX[2] = camera->worldToEye[2][0] * camera->cotangentX;
            camera->worldToScreenX[2] = camera->worldToClipX[2] * camera->scaleX;
            camera->cotangentY = (camera->aspectRatio * camera->cotangentX);
            camera->worldToClipY[0] = (camera->worldToEye[0][1] * camera->cotangentY);
            camera->worldToScreenY[0] = camera->worldToClipY[0] * camera->scaleY;
            camera->worldToClipY[1] = camera->worldToEye[1][1] * camera->cotangentY;
            camera->worldToScreenY[1] = camera->worldToClipY[1] * camera->scaleY;
            camera->worldToClipY[2] = camera->worldToEye[2][1] * camera->cotangentY;
            camera->worldToScreenY[2] = camera->worldToClipY[2] * camera->scaleY;
            camera->viewCotangentY = camera->cotangentY;
            camera->viewCotangentX = camera->cotangentX;
            camera->viewCotangentProduct = camera->cotangentX * camera->cotangentY;
            camera->inverseCotangentXSquared = 1.0f / (camera->cotangentX * camera->cotangentX);
            camera->inverseCotangentYSquared = 1.0f / (camera->cotangentY * camera->cotangentY);
        }
    }
    return result;
}
