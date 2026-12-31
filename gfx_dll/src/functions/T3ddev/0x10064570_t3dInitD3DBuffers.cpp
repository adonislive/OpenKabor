/* 0x10064570 t3dInitD3DBuffers: makes the vertex and index buffers anew: those of _t3dInitTnLBuffers 0x1006c700 and two pairs for what is drawn
   in screen coordinates, solid and transparent, each with room for 41000 points and 2048 indices. Nothing waits to be drawn in front of
   the 3D view afterwards. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dInitD3DBuffers(void)
{
    _t3dInitTnLBuffers();
    RELEASE(g_pD3DIndexBuffer)
    if (g_bUseSVP == TRUE)
        _t3dgGlobals.device.pD3DDevice8->CreateIndexBuffer(2048 * sizeof(WORD), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | D3DUSAGE_SOFTWAREPROCESSING,
                                                           D3DFMT_INDEX16, D3DPOOL_DEFAULT, &g_pD3DIndexBuffer);
    else
        _t3dgGlobals.device.pD3DDevice8->CreateIndexBuffer(2048 * sizeof(WORD), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                                                           D3DFMT_INDEX16, D3DPOOL_DEFAULT, &g_pD3DIndexBuffer);
    RELEASE(g_pD3DVertexBuffer)
    if (g_bUseSVP == TRUE)
        _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(41000 * sizeof(D3DTLVERTEX2), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | D3DUSAGE_SOFTWAREPROCESSING,
                                                            D3DFVF_T3D, D3DPOOL_DEFAULT, &g_pD3DVertexBuffer);
    else
        _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(41000 * sizeof(D3DTLVERTEX2), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                                                            D3DFVF_T3D, D3DPOOL_DEFAULT, &g_pD3DVertexBuffer);
    RELEASE(g_pD3DTransIndexBuffer)
    if (g_bUseSVP == TRUE)
        _t3dgGlobals.device.pD3DDevice8->CreateIndexBuffer(2048 * sizeof(WORD), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | D3DUSAGE_SOFTWAREPROCESSING,
                                                           D3DFMT_INDEX16, D3DPOOL_DEFAULT, &g_pD3DTransIndexBuffer);
    else
        _t3dgGlobals.device.pD3DDevice8->CreateIndexBuffer(2048 * sizeof(WORD), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                                                           D3DFMT_INDEX16, D3DPOOL_DEFAULT, &g_pD3DTransIndexBuffer);
    RELEASE(g_pD3DTransVertexBuffer)
    if (g_bUseSVP == TRUE)
        _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(41000 * sizeof(D3DTLVERTEX2), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY | D3DUSAGE_SOFTWAREPROCESSING,
                                                            D3DFVF_T3D, D3DPOOL_DEFAULT, &g_pD3DTransVertexBuffer);
    else
        _t3dgGlobals.device.pD3DDevice8->CreateVertexBuffer(41000 * sizeof(D3DTLVERTEX2), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                                                            D3DFVF_T3D, D3DPOOL_DEFAULT, &g_pD3DTransVertexBuffer);
    g_iNumD3DIndices = 0;
    g_iNumD3DVertices = 0;
    g_iNumD3DTransIndices = 0;
    g_iNumD3DTransVertices = 0;
    clear_deferred_2d_items();
}
