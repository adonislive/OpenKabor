/* 0x10043030 _t3dClipPolygonXYZUVIRGB: _t3dClipPolygonXYZIRGB 0x10042c10 for a polygon with texture coordinates as well, u and v: cuts off
   what is outside the view and limits the colors to 255. Gives how many points are left, 0 when nothing is left or for less than 3, or
   -9216 when the lists have no room for 6 more points; *points: the list they are in, clipVertA or clipVertB.
   The DLL's own mistake: with -9216 *points is a pointer that was never set. It takes a polygon of more than maxClipVertices - 6 points;
   those the DLL makes itself have 3 or 4. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

#define BETWEEN(field) ((b->field - a->field) * part + a->field)     /* 0x10043030 */
#define BETWEEN_COLOR(field) (((b->field - a->field) * part16 >> 16) + a->field)     /* 0x10043030 */

int _t3dClipPolygonXYZUVIRGB(T3D_RENDERCONTEXT* context, int count, T3DPoint** points)
{
    unsigned int room = context->maxClipVertices;
    unsigned int left;
    unsigned int planes;
    unsigned int plane;
    T3DPoint* from;
    T3DPoint* to;
    T3DPoint* swap;
    float* distances;
    float nearZ, farZ;
    T3DPoint* point;
    T3DPoint* end;
    float* distance;
    float* fill;
    float here, there, part;
    int part16;
    T3DPoint* a;
    T3DPoint* b;
    T3DPoint* out;
    int more;

    if ((unsigned int)count >= 3) {
        if ((unsigned int)count + 6 > room) {
            left = -9216;
            goto done;
        }
        left = count;
        from = context->clipVertA;
        planes = context->clipFlags;
        if (planes) {
            nearZ = context->nearZ;
            farZ = context->farZ;
            to = context->clipVertB;
            distances = (float*)context->clipDistances;
            for (plane = 0; plane < 6; plane++, distances += room) {
                if (planes & 1) {
                    /* how far each point is inside the plane */
                    end = from + left;
                    fill = distances;
                    switch (plane) {
                    case 0:
                        for (point = from; point < end; point++)
                            *fill++ = point->z + point->y;
                        break;
                    case 1:
                        for (point = from; point < end; point++)
                            *fill++ = point->z - point->y;
                        break;
                    case 2:
                        for (point = from; point < end; point++)
                            *fill++ = point->z + point->x;
                        break;
                    case 3:
                        for (point = from; point < end; point++)
                            *fill++ = point->z - point->x;
                        break;
                    case 4:
                        for (point = from; point < end; point++)
                            *fill++ = point->z - nearZ;
                        break;
                    case 5:
                        for (point = from; point < end; point++)
                            *fill++ = farZ - point->z;
                        break;
                    default:
                        DebugBreak();
                    }
                    out = to;
                    a = from;
                    here = distances[0];
                    distance = distances + 1;
                    more = 1;
                    do {
                        b = a + 1;
                        if (b != end)
                            there = *distance++;
                        else {
                            there = distances[0];
                            b = from;
                            more = 0;
                        }
                        if (here >= 0.0f)
                            *out++ = *a;
                        if ((*(int*)&here ^ *(int*)&there) & 0x80000000) {
                            /* the side from a to b crosses the plane */
                            part = here / (here - there);
                            part16 = (int)(part * 65536.0f);
                            switch (plane) {
                            case 0:
                                out->z = BETWEEN(z);
                                out->y = -out->z;
                                out->x = BETWEEN(x);
                                break;
                            case 1:
                                out->z = BETWEEN(z);
                                out->y = out->z;
                                out->x = BETWEEN(x);
                                break;
                            case 2:
                                out->z = BETWEEN(z);
                                out->x = -out->z;
                                out->y = BETWEEN(y);
                                break;
                            case 3:
                                out->z = BETWEEN(z);
                                out->x = out->z;
                                out->y = BETWEEN(y);
                                break;
                            case 4:
                                out->z = nearZ;
                                out->x = BETWEEN(x);
                                out->y = BETWEEN(y);
                                break;
                            case 5:
                                out->z = farZ;
                                out->x = a->x + (b->x - a->x) * part;
                                out->y = a->y + (b->y - a->y) * part;
                                break;
                            default:
                                DebugBreak();
                            }
                            out->r = BETWEEN_COLOR(r);
                            out->g = BETWEEN_COLOR(g);
                            out->b = BETWEEN_COLOR(b);
                            out->u = BETWEEN(u);
                            out->v = BETWEEN(v);
                            out++;
                        }
                        a = b;
                        here = there;
                    } while (more);
                    left = out - to;
                    swap = from;
                    from = to;
                    to = swap;
                    if (left < 3) {
                        left = 0;
                        goto done;
                    }
                }
                planes >>= 1;
            }
        }
    } else {
        from = context->clipVertA;
        left = 0;
    }
done:
    end = from + left;
    for (point = from; point < end; point++) {
        if (point->r > 255)
            point->r = 255;
        if (point->g > 255)
            point->g = 255;
        if (point->b > 255)
            point->b = 255;
    }
    *points = from;
    return left;
}
