/* 0x10066280 t3dDeferLine1: keeps one line, given in the camera's directions, to be drawn later: the color of the rain at a, black at b. flags:
   0x1000000: it can be seen through, how much is in bits 16 to 19; with 0x100000 it is added to the picture (render method: Renderinfo.h).
   The DLL's one call, in t3dPaintParticleCloud 0x1005b160, gives 0x11B0007: added, 12 sixteenths. A solid line would get no value for the
   fog. Gives 1, or 0 when the camera does not see it or 2500 are waiting already. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dDeferLine1(T3D_RENDERCONTEXT* context, T3D_XYZ* a, T3D_XYZ* b, unsigned int flags)
{
    int result = 1;
    int alpha;
    float scaleX, scaleY, centerX, centerY, scaleZ, nearZ, rhw;
    int fog;
    D3DTLVERTEX2* vertex;
    T3D_XYZ first, second;

    first = *a;
    second = *b;
    if (t3dClipLine(context, &first, &second) != 1)
        return 0;
    if (!(flags & 0x1000000))
        alpha = 255;
    else if (flags & 0x100000)
        alpha = (((flags >> 16) & 0xF) + 1) * 255 / 16;
    else
        alpha = ((flags >> 16) & 0xF) * 255 / 16;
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
                if (d3d_additive_line_vertex_count + 2 > 5000) {
                    result = 0;
                } else {
                    vertex = &d3d_additive_line_vertex_table[d3d_additive_line_vertex_count];
                    rhw = 1.0f / first.z;
                    fog = max(0, min(255, (int)((first.z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->x = first.x * rhw * scaleX + centerX;
                    vertex->y = centerY - first.y * rhw * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE((rainRed * alpha) >> 8, (rainGreen * alpha) >> 8, (rainBlue * alpha) >> 8, 255);
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    vertex++;
                    d3d_additive_line_vertex_count++;
                    rhw = 1.0f / second.z;
                    fog = max(0, min(255, (int)((second.z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->x = second.x * rhw * scaleX + centerX;
                    vertex->y = centerY - second.y * rhw * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE(0, 0, 0, 255);
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    d3d_additive_line_vertex_count++;
                }
            } else {
                if (d3d_trans_line_vertex_count + 2 > 5000) {
                    result = 0;
                } else {
                    vertex = &d3d_trans_line_vertex_table[d3d_trans_line_vertex_count];
                    rhw = 1.0f / first.z;
                    fog = max(0, min(255, (int)((first.z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->x = first.x * rhw * scaleX + centerX;
                    vertex->y = centerY - first.y * rhw * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE(rainRed, rainGreen, rainBlue, alpha);
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    vertex++;
                    d3d_trans_line_vertex_count++;
                    rhw = 1.0f / second.z;
                    fog = max(0, min(255, (int)((second.z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->x = second.x * rhw * scaleX + centerX;
                    vertex->y = centerY - second.y * rhw * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE(0, 0, 0, alpha);
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    d3d_trans_line_vertex_count++;
                }
            }
        } else {
            if (d3d_opaque_line_vertex_count + 2 > 5000) {
                result = 0;
            } else {
                vertex = &d3d_opaque_line_vertex_table[d3d_opaque_line_vertex_count];
                rhw = 1.0f / first.z;
                vertex->x = first.x * rhw * scaleX + centerX;
                vertex->y = centerY - first.y * rhw * scaleY;
                vertex->z = scaleZ - rhw * nearZ * scaleZ;
                vertex->rhw = rhw;
                vertex->color = T3D_RGBA_MAKE(rainRed, rainGreen, rainBlue, alpha);
                vertex++;
                d3d_opaque_line_vertex_count++;
                rhw = 1.0f / second.z;
                vertex->x = second.x * rhw * scaleX + centerX;
                vertex->y = centerY - second.y * rhw * scaleY;
                vertex->z = scaleZ - rhw * nearZ * scaleZ;
                vertex->rhw = rhw;
                vertex->color = T3D_RGBA_MAKE(0, 0, 0, alpha);
                d3d_opaque_line_vertex_count++;
            }
        }
        break;
    }
    return result;
}
