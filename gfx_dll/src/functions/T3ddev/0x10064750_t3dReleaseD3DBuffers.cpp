/* 0x10064750 t3dReleaseD3DBuffers: gives up all vertex and index buffers, and forgets what waits to be drawn in front of the 3D view. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dReleaseD3DBuffers(void)
{
    RELEASE(g_pD3DIndexBuffer)
    RELEASE(g_pD3DVertexBuffer)
    RELEASE(g_pD3DTransIndexBuffer)
    RELEASE(g_pD3DTransVertexBuffer)
    g_iNumD3DIndices = 0;
    g_iNumD3DVertices = 0;
    g_iNumD3DTransIndices = 0;
    g_iNumD3DTransVertices = 0;
    RELEASE(g_pIndexBuffer)
    RELEASE(g_pChromaVertexBuffer)
    RELEASE(g_pWorldAlphaVertexBuffer)
    RELEASE(g_pOpaqueVertexBuffer)
    g_iNumOpaqueVertices = 0;
    g_iNumChromaVertices = 0;
    g_iNumWorldAlphaVertices = 0;
    clear_deferred_2d_items();
}
