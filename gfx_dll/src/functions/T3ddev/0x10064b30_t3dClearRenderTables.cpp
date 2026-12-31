/* 0x10064b30 t3dClearRenderTables: the start of a frame: renderNumber goes up by one, no polygon, line or point is waiting, and the counts of
   triangles for t3dDoFPSOverlay 0x10069b70 are 0 again. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dClearRenderTables(void)
{
    _t3dgGlobals.device.renderNumber++;
    _t3dgGlobals.device.trianglesDrawn = 0;
    _t3dgGlobals.device.opaqueTriangles = 0;
    _t3dgGlobals.device.chromaTriangles = 0;
    _t3dgGlobals.device.alphaTriangles = 0;
    g_iNumTnLtriangles = 0;
    g_iNumTnLtrianglesOpaque = 0;
    g_iNumTnLtrianglesChroma = 0;
    g_iNumTnLtrianglesAlpha = 0;
    g_iNumTnLtrianglesFlora = 0;
    _t3dgGlobals.device.field_2F0 = 0;
    deferred_polygon_count = 0;
    deferred_trans_polygon_count = 0;
    d3d_vertex_count = 0;
    d3d_trans_vertex_count = 0;
    d3d_trans_vertex_index_count = 0;
    d3d_vertex_index_count = 0;
    d3d_opaque_line_vertex_count = 0;
    d3d_trans_line_vertex_count = 0;
    d3d_additive_line_vertex_count = 0;
    d3d_opaque_point_vertex_count = 0;
    d3d_trans_point_vertex_count = 0;
    d3d_additive_point_vertex_count = 0;
    g_iNumD3DIndices = 0;
    g_iNumD3DVertices = 0;
    g_iNumD3DTransIndices = 0;
    g_iNumD3DTransVertices = 0;
    g_iNumOpaqueVertices = 0;
    g_iNumChromaVertices = 0;
    g_iNumWorldAlphaVertices = 0;
    g_iNumChrAlphaVertices = 0;
}
