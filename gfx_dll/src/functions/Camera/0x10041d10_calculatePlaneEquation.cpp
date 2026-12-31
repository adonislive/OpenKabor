/* 0x10041d10 calculatePlaneEquation (our name): the plane through three points: a point is on it when its product with the normal is the
   distance. */
// COMPILE_FLAGS: /O2
#include <math.h>
#include "T3ddev.h"
extern "C" {
#include "Geom.h"
}

extern "C" void calculatePlaneEquation(Plane* plane, T3D_XYZ* a, T3D_XYZ* b, T3D_XYZ* c)
{
    T3D_XYZ u, v;
    float scale;

    u.x = a->x - b->x;
    u.y = a->y - b->y;
    u.z = a->z - b->z;
    v.x = c->x - b->x;
    v.y = c->y - b->y;
    v.z = c->z - b->z;
    plane->normal.x = u.y * v.z - u.z * v.y;
    plane->normal.y = u.z * v.x - u.x * v.z;
    plane->normal.z = u.x * v.y - u.y * v.x;
    scale = 1.0 / sqrt(plane->normal.x * plane->normal.x + plane->normal.y * plane->normal.y
        + plane->normal.z * plane->normal.z);
    plane->normal.x = plane->normal.x * scale;
    plane->normal.y = plane->normal.y * scale;
    plane->normal.z = plane->normal.z * scale;
    plane->distance = plane->normal.x * b->x + plane->normal.y * b->y + plane->normal.z * b->z;
}
