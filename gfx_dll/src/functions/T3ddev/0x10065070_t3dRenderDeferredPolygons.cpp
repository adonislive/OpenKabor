/* 0x10065070 t3dRenderDeferredPolygons: draws the solid polygons and lines that wait: the polygons without a texture, the lines, the polygons of
   each texture, and at the end those of the finer textures that lie over others (details is not 0). None waits afterwards. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dRenderDeferredPolygons(void)
{
    T3D_tagBMINFO* texture;
    int bMore;

    if (_t3dgGlobals.device.polygons) {
        t3dSelectTexture(NULL);
        t3dRenderDeferredTriangleList(_t3dgGlobals.device.polygons);
        _t3dgGlobals.device.polygons = NULL;
    }
    if (d3d_opaque_line_vertex_count) {
        t3dSelectTexture(NULL);
        _t3dgGlobals.device.pD3DDevice8->SetVertexShader(D3DFVF_T3D);
        _t3dgGlobals.device.pD3DDevice8->DrawPrimitiveUP(D3DPT_LINELIST, d3d_opaque_line_vertex_count / 2, d3d_opaque_line_vertex_table,
                                                          sizeof(d3d_opaque_line_vertex_table[0]));
        d3d_opaque_line_vertex_count = 0;
    }
    bMore = FALSE;
    for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
        if (texture->polygons) {
            if (texture->polygons->details != 0.0f) {
                bMore = TRUE;
            } else {
                t3dSelectTexture(texture);
                t3dRenderDeferredTriangleList(texture->polygons);
                texture->polygons = NULL;
            }
        }
    }
    if (bMore == TRUE) {
        for (texture = _t3dgGlobals.device.usedTextures; texture; texture = texture->nextUsed) {
            if (texture->polygons && texture->polygons->details != 0.0f) {
                t3dSelectTexture(texture);
                t3dRenderDeferredTriangleList(texture->polygons);
                texture->polygons = NULL;
            }
        }
    }
    deferred_polygon_count = 0;
    d3d_vertex_count = 0;
    d3d_vertex_index_count = 0;
}
