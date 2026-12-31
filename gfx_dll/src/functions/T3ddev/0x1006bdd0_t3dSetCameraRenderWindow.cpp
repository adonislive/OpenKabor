/* 0x1006bdd0 t3dSetCameraRenderWindow: sets the part of the screen a camera draws to, for the camera and for the device. When that is not the
   whole screen, the whole screen is cleared before each frame (g_bForceClear). */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dSetCameraRenderWindow(T3D_CAMERA* camera, RECT* window)
{
    D3DVIEWPORT8 viewport;

    camera->renderWindowLeft = (float)window->left;
    camera->renderWindowTop = (float)window->top;
    camera->renderBufferWidth = window->right - window->left;
    camera->renderBufferHeight = window->bottom - window->top;
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        memset(&viewport, 0, sizeof(viewport));
        viewport.X = window->left;
        viewport.Y = window->top;
        viewport.Width = window->right - window->left;
        viewport.Height = window->bottom - window->top;
        viewport.MinZ = 0.0f;
        viewport.MaxZ = 1.0f;
        if (FAILED(_t3dgGlobals.device.pD3DDevice8->SetViewport(&viewport)))
            return;
        break;
    }
    if (viewport.X == _t3dgGlobals.device.viewport.X && viewport.Y == _t3dgGlobals.device.viewport.Y &&
        viewport.Width == _t3dgGlobals.device.viewport.Width && viewport.Height == _t3dgGlobals.device.viewport.Height)
        g_bForceClear = 0;
    else
        g_bForceClear = 1;
}
