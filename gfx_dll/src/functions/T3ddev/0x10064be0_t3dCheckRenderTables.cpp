/* 0x10064be0 t3dCheckRenderTables: makes room for count more polygons, for which it reckons 9 points each. When the tables of the solid ones are
   too full, it draws those that wait; when those of the transparent ones are, it draws all solid ones and then the transparent ones. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" void t3dCheckRenderTables(unsigned int count)
{
    if (deferred_polygon_count + count > 15000 || d3d_vertex_count + count * 9 > 20000)
        t3dRenderDeferredPolygons();
    if (deferred_trans_polygon_count + count > 15000 || d3d_trans_vertex_count + count * 9 > 20000) {
        _RenderD3DXMeshes(0);
        _t3dRenderBuffer(0);
        t3dRenderDeferredPolygons();
        t3dRenderTransDeferredPolygons();
        _RenderD3DXMeshes(1);
        _t3dRenderBuffer(1);
        t3dRenderTranslDeferredPolygons();
    }
}
