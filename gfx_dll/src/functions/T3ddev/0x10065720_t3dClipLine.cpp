/* 0x10065720 t3dClipLine: cuts a line, from a to b in the camera's directions, off where it leaves what the camera sees; a and b are changed.
   Gives 1, or 0 when nothing of it is left. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"

extern "C" int t3dClipLine(T3D_RENDERCONTEXT* context, T3D_XYZ* a, T3D_XYZ* b)
{
    float t;

    if ((a->y + a->z) < 0 || (a->z - a->y) < 0 || (a->x + a->z) < 0 ||
        (a->z - a->x) < 0 || (a->z - context->nearZ) < 0 || (context->farZ - a->z) < 0 ||
        (b->y + b->z) < 0 || (b->z - b->y) < 0 || (b->x + b->z) < 0 ||
        (b->z - b->x) < 0 || (b->z - context->nearZ) < 0 || (context->farZ - b->z) < 0) {
        if (a->z + a->y < 0 && b->z + b->y < 0)
            return 0;
        if (a->y + a->z < 0) {
            T3D_XYZ point;

            t = (a->y + a->z) / ((a->y + a->z) - (b->y + b->z));
            point.z = (b->z - a->z) * t + a->z;
            point.y = -point.z;
            point.x = (b->x - a->x) * t + a->x;
            *a = point;
        } else if (b->y + b->z < 0) {
            T3D_XYZ point;

            t = (a->y + a->z) / ((a->y + a->z) - (b->y + b->z));
            point.z = (b->z - a->z) * t + a->z;
            point.y = -point.z;
            point.x = (b->x - a->x) * t + a->x;
            *b = point;
        }

        if (a->z - a->y < 0 && b->z - b->y < 0)
            return 0;
        if (a->z - a->y < 0) {
            T3D_XYZ point;

            t = (a->z - a->y) / ((a->z - a->y) - (b->z - b->y));
            point.z = (b->z - a->z) * t + a->z;
            point.y = point.z;
            point.x = (b->x - a->x) * t + a->x;
            *a = point;
        } else if (b->z - b->y < 0) {
            T3D_XYZ point;

            t = (a->z - a->y) / ((a->z - a->y) - (b->z - b->y));
            point.z = (b->z - a->z) * t + a->z;
            point.y = point.z;
            point.x = (b->x - a->x) * t + a->x;
            *b = point;
        }

        if (a->x + a->z < 0 && b->x + b->z < 0)
            return 0;
        if (a->x + a->z < 0) {
            T3D_XYZ point;

            t = (a->x + a->z) / ((a->x + a->z) - (b->x + b->z));
            point.z = (b->z - a->z) * t + a->z;
            point.x = -point.z;
            point.y = (b->y - a->y) * t + a->y;
            *a = point;
        } else if (b->x + b->z < 0) {
            T3D_XYZ point;

            t = (a->x + a->z) / ((a->x + a->z) - (b->x + b->z));
            point.z = (b->z - a->z) * t + a->z;
            point.x = -point.z;
            point.y = (b->y - a->y) * t + a->y;
            *b = point;
        }

        if (a->z - a->x < 0 && a->x + a->z < 0)         /* a twice, the DLL's own mistake; the test of t below finds what this misses */
            return 0;
        if (a->z - a->x < 0) {
            T3D_XYZ point;

            t = (a->z - a->x) / ((a->z - a->x) - (b->z - b->x));
            if (t < 0 || t > 1.0f)
                return 0;
            point.z = (b->z - a->z) * t + a->z;
            point.x = point.z;
            point.y = (b->y - a->y) * t + a->y;
            *a = point;
        } else if (b->z - b->x < 0) {
            T3D_XYZ point;

            t = (a->z - a->x) / ((a->z - a->x) - (b->z - b->x));
            if (t < 0 || t > 1.0f)
                return 0;
            point.z = (b->z - a->z) * t + a->z;
            point.x = point.z;
            point.y = (b->y - a->y) * t + a->y;
            *b = point;
        }

        if (a->z - context->nearZ < 0 && b->z - context->nearZ < 0)
            return 0;
        if (a->z - context->nearZ < 0) {
            T3D_XYZ point;

            t = (a->z - context->nearZ) / ((a->z - context->nearZ) - (b->z - context->nearZ));
            point.z = context->nearZ;
            point.x = (b->x - a->x) * t + a->x;
            point.y = (b->y - a->y) * t + a->y;
            *a = point;
        } else if (b->z - context->nearZ < 0) {
            T3D_XYZ point;

            t = (a->z - context->nearZ) / ((a->z - context->nearZ) - (b->z - context->nearZ));
            point.z = context->nearZ;
            point.x = (b->x - a->x) * t + a->x;
            point.y = (b->y - a->y) * t + a->y;
            *b = point;
        }

        if (context->farZ - a->z < 0 && context->farZ - b->z < 0)
            return 0;
        if (context->farZ - a->z < 0) {
            T3D_XYZ point;

            t = (context->farZ - a->z) / ((context->farZ - a->z) - (context->farZ - b->z));
            point.z = context->farZ;
            point.x = (b->x - a->x) * t + a->x;
            point.y = (b->y - a->y) * t + a->y;
            *a = point;
        } else if (context->farZ - b->z < 0) {
            T3D_XYZ point;

            t = (context->farZ - a->z) / ((context->farZ - a->z) - (context->farZ - b->z));
            point.z = context->farZ;
            point.x = (b->x - a->x) * t + a->x;
            point.y = (b->y - a->y) * t + a->y;
            *b = point;
        }
    }
    return 1;
}
