/* 0x10064880 _setD3DMatrixPipe: gives the device a camera's matrices: the projection, from its angle, aspectRatio and hither (the far end is
   always 20000), and with g_bUseTnL also the view, from its place, heading and pitch, and a world matrix that changes nothing.
   context is not used. The DLL's own mistake: the picture's size is that at a distance of 1, _D3DXMatrixPerspectiveRH@20 0x1008d7db wants the one at
   hither (it makes 2 * hither / width and 2 * hither / height of it); so it is right only with a hither of 1, as eqgame's is (HitherClip). */
// COMPILE_FLAGS: /O2
#include <math.h>
#include "T3ddev.h"
#include "d3dx8math.h"

extern "C" void _setD3DMatrixPipe(T3D_CAMERA* camera, T3D_RENDERCONTEXT* context)
{
    D3DXMATRIX matrix, rotationX, rotationZ, rotationY, translation;
    float heading, pitch, angle;
    float size;

    size = (float)tan(camera->halfViewAngle * 0.012271847f);                   /* 2 pi / 512: its angles are 512 to the circle */
    D3DXMatrixPerspectiveRH(&matrix, size * 2.0f, size / camera->aspectRatio * -2.0f, camera->hither, 20000.0f);
    matrix._31 = -matrix._31;
    matrix._32 = -matrix._32;
    matrix._33 = -matrix._33;
    matrix._34 = -matrix._34;
    _t3dgGlobals.device.pD3DDevice8->SetTransform(D3DTS_PROJECTION, &matrix);
    if (g_bUseTnL) {
        heading = camera->heading;
        heading *= (360.0f / 512.0f);
        pitch = camera->pitch;
        pitch *= (360.0f / 512.0f);
        pitch = 90.0f - pitch;
        pitch *= (D3DX_PI / 180.0f);
        D3DXMatrixRotationX(&rotationX, pitch);
        angle = 90.0f - heading;
        angle *= (D3DX_PI / 180.0f);
        D3DXMatrixRotationZ(&rotationZ, angle);
        D3DXMatrixRotationY(&rotationY, 0.0f);
        D3DXMatrixTranslation(&translation, -camera->position.x, -camera->position.y, -camera->position.z);
        D3DXMatrixIdentity(&matrix);
        D3DXMatrixMultiply(&matrix, &rotationX, &matrix);
        D3DXMatrixMultiply(&matrix, &rotationY, &matrix);
        D3DXMatrixMultiply(&matrix, &rotationZ, &matrix);
        D3DXMatrixMultiply(&matrix, &translation, &matrix);
        _t3dgGlobals.device.pD3DDevice8->SetTransform(D3DTS_VIEW, &matrix);
        D3DXMatrixIdentity(&matrix);
        _t3dgGlobals.device.pD3DDevice8->SetTransform(D3DTS_WORLD, &matrix);
    }
}
