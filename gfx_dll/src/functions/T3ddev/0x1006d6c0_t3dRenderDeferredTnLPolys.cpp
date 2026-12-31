/* 0x1006d6c0 _t3dRenderDeferredTnLPolys: draws a list of triangles out of the vertex buffer that is set, and adds them to g_iNumTnLtriangles; the
   second parameter is not used. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

void _t3dRenderDeferredTnLPolys(_deferredTnLPoly_tag* polygons, int unused)
{
    unsigned short* indices = NULL;
    int count = 0;
    _deferredTnLPoly_tag* polygon = polygons;
    int lowest = 0x7FFFFFFF;
    int highest = 0x80000000;

    g_pIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
    while (polygon) {
        memcpy(&indices[count], polygon->indices, sizeof(polygon->indices));
        count += 3;
        g_iNumTnLtriangles++;
        if (polygon->indices[0] < lowest)
            lowest = polygon->indices[0];
        else if (polygon->indices[0] > highest)
            highest = polygon->indices[0];
        if (polygon->indices[1] < lowest)
            lowest = polygon->indices[1];
        else if (polygon->indices[1] > highest)
            highest = polygon->indices[1];
        if (polygon->indices[2] < lowest)
            lowest = polygon->indices[2];
        else if (polygon->indices[2] > highest)
            highest = polygon->indices[2];
        if (count > 2000) {
            g_pIndexBuffer->Unlock();
            _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, count / 3);
            g_pIndexBuffer->Lock(0, 0, (BYTE**)&indices, D3DLOCK_DISCARD | D3DLOCK_NOSYSLOCK);
            count = 0;
            lowest = 0x7FFFFFFF;
            highest = 0x80000000;
        }
        polygon = polygon->next;
    }
    g_pIndexBuffer->Unlock();
    if (count > 0)
        _t3dgGlobals.device.pD3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, lowest, highest - lowest + 1, 0, count / 3);
}
