// 0x1007e970 t3dDPVSCameraSetup: gives the visibility library (dpvs.dll) the camera's view: the frustum when the far plane, the angle of
// view or the size of the screen changed, and the size of the screen when that changed. A new near plane or aspect ratio alone is not
// noticed: the DLL's own mistake. The names are as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern float fLastYon;              /* 0x100f9244 the far plane the library was given last, -1.0f at the start */
extern float fLastViewAngle;        /* 0x100f9248 and half the angle of view, -999.0f at the start */
extern int nLastRenderWidth;        /* 0x10a47e9c and the size of the screen, in pixels */
extern int nLastRenderHeight;       /* 0x10a47ea0 */

extern "C" void __cdecl t3dDPVSCameraSetup(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_CAMERA* camera)
{
    if (!g_bUseUmbra)
        return;
    if (context->width != nLastRenderWidth || context->height != nLastRenderHeight)
        fLastYon = camera->yon - 1.0f;         /* so that the frustum is set below */
    if (fabsf(camera->yon - fLastYon) > 0.001f || fabsf(camera->halfViewAngle - fLastViewAngle) > 0.001f) {
        DPVS::Frustum frustum;
        float side, above;

        side = (float)tan(camera->halfViewAngle * 0.012271847f);       /* 2 pi / 512 */
        above = side / camera->aspectRatio;
        frustum.left = side;
        frustum.right = -side;
        frustum.bottom = -above;
        frustum.top = above;
        frustum.zNear = camera->hither;
        frustum.zFar = camera->yon;
        ((DPVS::Camera*)world->dpvsCamera)->setFrustum(frustum);
        fLastYon = camera->yon;
        fLastViewAngle = camera->halfViewAngle;
    }
    if (context->width != nLastRenderWidth || context->height != nLastRenderHeight) {
        /* 0x4b: what the library is to do, in bits the DLL has no names of; the last two bring the size of the screen to 640 x 480 */
        ((DPVS::Camera*)world->dpvsCamera)->setParameters(context->width, context->height, 0x4b, 640.0f / context->width,
            480.0f / context->height);
        nLastRenderWidth = context->width;
        nLastRenderHeight = context->height;
        ((DPVS::Camera*)world->dpvsCamera)->setObjectMinimumCoverage(2.0f, 2.0f, 0.97f);
    }
}
