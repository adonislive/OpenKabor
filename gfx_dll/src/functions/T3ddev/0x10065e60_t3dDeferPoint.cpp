/* 0x10065e60 t3dDeferPoint: keeps one point, given in the camera's directions, to be drawn later. It gets the color of the rain, which is also
   written to color; only color's a is used. flags: 0x1000000: it can be seen through, with 0x100000 it is added to the picture. Gives 1, or 0
   when the camera does not see it or 5000 are waiting already. Points without 0x1000000 are kept too, but nothing in the DLL draws them. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dDeferPoint(T3D_RENDERCONTEXT* context, T3D_XYZ* point, T3D_RGB* color, unsigned int flags)
{
    int result = 1;
    float scaleX, scaleY, centerX, centerY, scaleZ, nearZ, rhw;
    int fog;
    D3DTLVERTEX2* vertex;

    if (point->y + point->z < 0 || point->z - point->y < 0 || point->x + point->z < 0 || point->z - point->x < 0 ||
        point->z - context->nearZ < 0 || context->farZ - point->z < 0)
        return 0;
    color->r = (unsigned char)rainRed;
    color->g = (unsigned char)rainGreen;
    color->b = (unsigned char)rainBlue;
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        scaleX = context->scaleX;
        scaleY = context->scaleY;
        centerX = scaleX + context->left;
        centerY = scaleY + context->top;
        scaleZ = context->scaleZ;
        nearZ = context->nearZ;
        if (flags & 0x1000000) {
            if (flags & 0x100000) {
                if (d3d_additive_point_vertex_count + 1 > 5000) {
                    result = 0;
                } else {
                    vertex = &d3d_additive_point_vertex_table[d3d_additive_point_vertex_count];
                    rhw = 1.0f / point->z;
                    fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->x = point->x * rhw * scaleX + centerX;
                    vertex->y = centerY - point->y * rhw * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE((color->r * color->a) >> 8, (color->g * color->a) >> 8, (color->b * color->a) >> 8, 255);
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    d3d_additive_point_vertex_count++;
                }
            } else {
                if (d3d_trans_point_vertex_count + 1 > 5000) {
                    result = 0;
                } else {
                    vertex = &d3d_trans_point_vertex_table[d3d_trans_point_vertex_count];
                    rhw = 1.0f / point->z;
                    fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->x = point->x * rhw * scaleX + centerX;
                    vertex->y = centerY - point->y * rhw * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE(color->r, color->g, color->b, color->a);
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    d3d_trans_point_vertex_count++;
                }
            }
        } else {
            if (d3d_opaque_point_vertex_count + 1 > 5000) {
                result = 0;
            } else {
                vertex = &d3d_opaque_point_vertex_table[d3d_opaque_point_vertex_count];
                rhw = 1.0f / point->z;
                fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                vertex->x = point->x * rhw * scaleX + centerX;
                vertex->y = centerY - point->y * rhw * scaleY;
                vertex->z = scaleZ - rhw * nearZ * scaleZ;
                vertex->rhw = rhw;
                vertex->color = T3D_RGBA_MAKE(color->r, color->g, color->b, color->a);
                vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                d3d_opaque_point_vertex_count++;
            }
        }
        break;
    }
    return result;
}
