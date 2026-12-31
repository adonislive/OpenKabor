/* 0x100423a0 _t3dClipPolygonXYZUV: cuts the polygon in the render context's first list off at the planes of the view that it crosses
   (context->clipFlags, one bit for each: T3ddev.h), with the texture places. *points becomes the list that the cut polygon is in. Gives
   how many points that has, 0 when nothing is left or "count", the number of the polygon's points, is less than 3. The name is as in the Mac
   symbols. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

/* Cuts the polygon off at one plane: DISTANCE is how far "point" is inside it, PLACE sets x, y and z of "out", where the side from a to b
   crosses it. Each plane has its own row of distances. The result is in "from", the list that is free in "to". */
#define CLIP(DISTANCE, PLACE) \
    { \
        end = from + left; \
        fill = distances; \
        for (point = from; point < end; point++) \
            *fill++ = DISTANCE; \
        out = to; \
        a = from; \
        here = distances[0]; \
        distance = distances + 1; \
        more = 1; \
        do { \
            b = a + 1; \
            if (b != end) \
                there = *distance++; \
            else { \
                there = distances[0]; \
                b = from; \
                more = 0; \
            } \
            if (here >= 0.0f) \
                *out++ = *a; \
            if ((*(int*)&here ^ *(int*)&there) & 0x80000000) { \
                part = here / (here - there); \
                PLACE \
                out->u = (b->u - a->u) * part + a->u; \
                out->v = (b->v - a->v) * part + a->v; \
                out++; \
            } \
            a = b; \
            here = there; \
        } while (more); \
        left = out - to; \
        swap = from; \
        from = to; \
        to = swap; \
        if (left < 3) { \
            left = 0; \
            goto done; \
        } \
    }
#define BETWEEN(field) ((b->field - a->field) * part + a->field)

int _t3dClipPolygonXYZUV(T3D_RENDERCONTEXT* context, int count, T3DPoint** points)
{
    unsigned int room = context->maxClipVertices;
    unsigned int left;
    unsigned int planes;
    T3DPoint* from;
    T3DPoint* to;
    float* distances;
    float nearZ, farZ;
    T3DPoint* point;
    T3DPoint* swap;
    T3DPoint* end;
    float* distance;
    float* fill;
    float here, there, part;
    T3DPoint* a;
    T3DPoint* b;
    T3DPoint* out;
    int more;

    if ((unsigned int)count >= 3) {
        left = count;
        planes = context->clipFlags;
        from = context->clipVertA;
        if (planes) {
            nearZ = context->nearZ;
            farZ = context->farZ;
            to = context->clipVertB;
            distances = (float*)context->clipDistances;
            if (planes & 1)
                CLIP(point->z + point->y,
                              out->z = BETWEEN(z); out->y = -out->z; out->x = BETWEEN(x);)
            distances += room;
            if (planes & 2)
                CLIP(point->z - point->y,
                              out->z = BETWEEN(z); out->y = out->z; out->x = BETWEEN(x);)
            distances += room;
            if (planes & 4)
                CLIP(point->z + point->x,
                              out->z = BETWEEN(z); out->x = -out->z; out->y = BETWEEN(y);)
            distances += room;
            if (planes & 8)
                CLIP(point->z - point->x,
                              out->z = BETWEEN(z); out->x = out->z; out->y = BETWEEN(y);)
            distances += room;
            if (planes & 0x10)
                CLIP(point->z - nearZ,
                              out->z = nearZ; out->x = BETWEEN(x); out->y = BETWEEN(y);)
            distances += room;
            if (planes & 0x20)
                CLIP(farZ - point->z,
                              out->z = farZ; out->x = BETWEEN(x); out->y = BETWEEN(y);)
        }
    } else {
        from = context->clipVertA;
        left = 0;
    }
done:
    *points = from;
    return left;
}
