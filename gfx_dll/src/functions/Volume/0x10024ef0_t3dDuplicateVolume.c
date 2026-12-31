/* 0x10024ef0 t3dDuplicateVolume: a copy of a volume, 0 for one of a type it doesn't know; for no volume (0) it gives t3dgnNullDataType. The
   four that stand for a kind without measures are not copied: there is one of each, and it is given back itself. */
#include "Volume.h"

void* __cdecl t3dAllocateMemory(unsigned int size);                             /* 0x10081140 */
Volume* __cdecl t3dDuplicatePolyhedron(T3D_WORLD* world, Volume* original);     /* 0x10021bd0 */
Volume* __cdecl t3dDuplicateSphereList(T3D_WORLD* world, Volume* original);     /* 0x10021bd0 */

static __inline Sphere* duplicateSphere(Sphere* from)   /* as t3dDuplicateSphere 0x10024cd0 */
{
    Sphere* sphere;

    sphere = (Sphere*)t3dAllocateMemory(sizeof(Sphere));
    if (sphere) {
        *sphere = *from;
        sphere->owner = 0;
    }
    return sphere;
}

static __inline T3D_XYZSPHERE* duplicateXYZSphere(T3D_XYZSPHERE* from)   /* as t3dDuplicateXYZSphere 0x100161b0 */
{
    T3D_XYZSPHERE* sphere;

    sphere = (T3D_XYZSPHERE*)t3dAllocateMemory(sizeof(T3D_XYZSPHERE));
    if (sphere)
        *sphere = *from;
    return sphere;
}

static __inline Sphylinder* duplicateSphylinder(Sphylinder* from)   /* as t3dDuplicateSphylinder 0x10024da0 */
{
    Sphylinder* sphylinder;

    sphylinder = (Sphylinder*)t3dAllocateMemory(sizeof(Sphylinder));
    if (sphylinder) {
        *sphylinder = *from;
        sphylinder->owner = 0;
    }
    return sphylinder;
}

static __inline XYZSphylinder* duplicateXYZSphylinder(XYZSphylinder* from)   /* as t3dDuplicateXYZSphylinder 0x10024e60 */
{
    XYZSphylinder* sphylinder;

    sphylinder = (XYZSphylinder*)t3dAllocateMemory(sizeof(XYZSphylinder));
    if (sphylinder)
        *sphylinder = *from;
    return sphylinder;
}

Volume* __cdecl t3dDuplicateVolume(T3D_WORLD* world, Volume* volume)   /* 0x10024ef0 */
{
    if (!volume)
        return &t3dgnNullDataType;   /* 0x10a47ed0 */
    switch (volume->type) {
    case 0:
        return &t3dgnNullDataType;   /* 0x10a47ed0 */
    case 0x2e:
        return &t3dgnSpriteVolumeOnlyDataType;   /* 0x100f9314 */
    case 0x52:
        return &t3dgnSpriteDefPolyhedronDataType;   /* 0x100f9318 */
    case 0x54:
        return &t3dgnDAGCollisionsDataType;   /* 0x100f931c */
    case 0x2a:
        return (Volume*)duplicateSphere((Sphere*)volume);
    case 0x2b:
        return (Volume*)duplicateXYZSphere((T3D_XYZSPHERE*)volume);
    case 0x2c:
        return (Volume*)duplicateSphylinder((Sphylinder*)volume);
    case 0x2d:
        return (Volume*)duplicateXYZSphylinder((XYZSphylinder*)volume);
    case 2:
        return t3dDuplicatePolyhedron(world, volume);
    case 4:   /* a sphere list */
        return t3dDuplicateSphereList(world, volume);
    default:
        return 0;
    }
}
