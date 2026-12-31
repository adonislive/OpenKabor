// 0x1007eaf0 t3dDPVSRenderRegions: draws what the camera sees of the zone and the actors, as the visibility library (dpvs.dll) finds it. The
// library gets the camera's place and turn only when they changed since the last call. Nothing happens when the library is not in
// use (g_bUseUmbra 0). The names are as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

void _t3dRenderArrays(void);            /* 0x1007dea0 */

extern "C" void __cdecl t3dDPVSRenderRegions(T3D_WORLD* world, T3D_RENDERCONTEXT* context, T3D_CAMERA* camera)
{
    static float fLastHeading = -1.0f;
    static float fLastPitch = -1.0f;
    static float fLastRoll = -1.0f;
    static float fLastX = -1.0f;
    static float fLastY = -1.0f;
    static float fLastZ = -1.0f;
    unsigned int n;
    T3D_ACTORINSTANCE* actor;
    float heading, pitch, roll;
    int i, j;

    if (!g_bUseUmbra)
        return;
    for (n = 0; n < world->numActorInstances; n++) {
        actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[n];      /* or, where there is none, the number of the next free place */
        if ((unsigned int)actor > world->maxActorInstances && *(DPVSEntry**)&actor->tag)
            (*(DPVSEntry**)&actor->tag)->visible = 0;
    }
    t3dDPVSCameraSetup(world, context, camera);
    heading = camera->heading * 0.703125f;         /* 360 / 512: in degrees */
    pitch = camera->pitch * 0.703125f;
    roll = camera->roll * 0.703125f;
    if (fLastHeading != heading || fLastPitch != pitch || fLastRoll != roll || fLastX != camera->position.x || fLastY != camera->position.y
        || fabsf(fLastZ - camera->position.z) > 0.001f) {
        DPVS::Matrix4x4 matrix, aroundX, aroundY, aroundZ, place;

        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                matrix.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                aroundX.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                aroundY.m[i][j] = (i != j) ? 0.0f : 1.0f;
        for (i = 0; i < 4; i++)
            for (j = 0; j < 4; j++)
                aroundZ.m[i][j] = (i != j) ? 0.0f : 1.0f;
        D3DXMatrixRotationX((D3DXMATRIX*)&aroundX, D3DXToRadian(90.0f - pitch));
        D3DXMatrixRotationY((D3DXMATRIX*)&aroundY, D3DXToRadian(roll));
        D3DXMatrixRotationZ((D3DXMATRIX*)&aroundZ, D3DXToRadian(heading + 90.0f));
        D3DXMatrixTranslation((D3DXMATRIX*)&place, camera->position.x, camera->position.y, camera->position.z);
        D3DXMatrixMultiply((D3DXMATRIX*)&matrix, (D3DXMATRIX*)&matrix, (D3DXMATRIX*)&aroundX);
        D3DXMatrixMultiply((D3DXMATRIX*)&matrix, (D3DXMATRIX*)&matrix, (D3DXMATRIX*)&aroundY);
        D3DXMatrixMultiply((D3DXMATRIX*)&matrix, (D3DXMATRIX*)&matrix, (D3DXMATRIX*)&aroundZ);
        D3DXMatrixMultiply((D3DXMATRIX*)&matrix, (D3DXMATRIX*)&matrix, (D3DXMATRIX*)&place);
        ((DPVS::Camera*)world->dpvsCamera)->setCameraToCellMatrix(matrix);
        fLastHeading = heading;
        fLastPitch = pitch;
        fLastRoll = roll;
        fLastX = camera->position.x;
        fLastY = camera->position.y;
        fLastZ = camera->position.z;
    }
    s_pCurrWorld = world;
    s_pCurrRenderContext = context;
    s_pCurrCamera = camera;
    ((DPVS::Camera*)world->dpvsCamera)->resolveVisibility((DPVS::Commander*)world->dpvsCommander, 1, 0.0f);
    _t3dRenderArrays();
}
