/* 0x1006c700 _t3dInitTnLBuffers: makes the buffers for the triangles the card turns itself anew: 15050 points for the solid ones, 15050 for those
   with holes, 30050 for those one can see through, and 2048 indices. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void _t3dInitTnLBuffers(void)
{
    RELEASE(g_pOpaqueVertexBuffer)
    _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(15050 * sizeof(T3DTnLVertex), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFVF_T3D_TNL,
                                                        D3DPOOL_DEFAULT, &g_pOpaqueVertexBuffer);
    RELEASE(g_pChromaVertexBuffer)
    _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(15050 * sizeof(T3DTnLVertex), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFVF_T3D_TNL,
                                                        D3DPOOL_DEFAULT, &g_pChromaVertexBuffer);
    RELEASE(g_pWorldAlphaVertexBuffer)
    _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(30050 * sizeof(T3DTnLVertex), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFVF_T3D_TNL,
                                                        D3DPOOL_DEFAULT, &g_pWorldAlphaVertexBuffer);
    RELEASE(g_pIndexBuffer)
    _t3dgGlobals.device.pD3DDevice8->CreateIndexBuffer(2048 * sizeof(WORD), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, D3DFMT_INDEX16,
                                                       D3DPOOL_DEFAULT, &g_pIndexBuffer);
    g_iNumOpaqueVertices = 0;
    g_iNumChromaVertices = 0;
    g_iNumWorldAlphaVertices = 0;
}
