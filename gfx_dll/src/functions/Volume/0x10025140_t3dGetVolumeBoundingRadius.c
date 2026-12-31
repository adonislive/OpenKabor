/* 0x10025140 t3dGetVolumeBoundingRadius: the radius of a sphere that a volume fits in, 0 for none and for a kind without measures. */
#include "Volume.h"
#include "Polyhdrn.h"
#include "Sphrlist.h"

float __cdecl t3dGetVolumeBoundingRadius(Volume* volume)   /* 0x10025140 */
{
    if (!volume)
        return 0.0f;
    switch (volume->type) {
    case 0:      /* t3dgnNullDataType */
    case 0x2e:   /* t3dgnSpriteVolumeOnlyDataType */
    case 0x52:   /* t3dgnSpriteDefPolyhedronDataType */
    case 0x54:   /* t3dgnDAGCollisionsDataType */
        return 0.0f;
    case 0x2a:
        return ((Sphere*)volume)->radius;
    case 0x2b:
        return ((T3D_XYZSPHERE*)volume)->radius;
    case 0x2c:
        return ((Sphylinder*)volume)->height * 0.5f + ((Sphylinder*)volume)->radius;
    case 0x2d:
        return ((XYZSphylinder*)volume)->height * 0.5f + ((XYZSphylinder*)volume)->radius;
    case 2:
        return ((T3D_POLYHEDRONINSTANCE*)volume)->definition->boundingRadius * ((T3D_POLYHEDRONINSTANCE*)volume)->scaleFactor;
    case 4:
        return ((T3D_SPHERELISTINSTANCE*)volume)->definition->boundingRadius * ((T3D_SPHERELISTINSTANCE*)volume)->scaleFactor;
    default:
        return 0.0f;
    }
}
