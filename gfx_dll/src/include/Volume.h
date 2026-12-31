/* Volume.h -- volumes: spheres and sphylinders, each with or without a place of its own; polyhedrons (Polyhdrn.h) and sphere lists
   (Sphrlist.h) are volumes too. A sphylinder is, by its name and by the radius that t3dGetVolumeBoundingRadius 0x10025140 gives (height / 2
   + radius), a cylinder with half a ball at each end.
   "Volume" is a hint from the Mac client's file list (SRC/database/Volume.c); nothing in this DLL names the file. What the
   fields mean comes from the exported functions that use them. */
#ifndef VOLUME_H
#define VOLUME_H

#include "World.h"

typedef struct Volume {                 /* what every volume starts with; our name (t3dDuplicateVolume 0x10024ef0) */
    int type;                           /* 0x00 0: none, 2: a polyhedron, 4: a sphere list, 0x2a to 0x2d: below; 0x2e, 0x52, 0x54: without
                                           measures, T3dinit_data.c says what each stands for */
} Volume;

/* there is one of each of these, in T3dinit_data.c; they are never copied */
extern Volume t3dgnNullDataType;                    /* 0x10a47ed0: type 0: no volume; it stands for "no sprite" too, and in the text parser
                                                       for the collisionInfo and the dynamicInfo that a sky region does not have */
extern Volume t3dgnSpriteVolumeOnlyDataType;        /* 0x100f9314: type 0x2e: the volume of the sprite the actor shows */
extern Volume t3dgnSpriteDefPolyhedronDataType;     /* 0x100f9318: type 0x52: the sprite's own mesh */
extern Volume t3dgnDAGCollisionsDataType;           /* 0x100f931c: type 0x54: the hierarchical sprite's own parts */

typedef struct Sphere {                 /* our name (t3dCreateSphere 0x10024ca0) */
    int type;                           /* 0x00 always 0x2a */
    T3D_OBJECT* owner;                  /* 0x04 what it belongs to; an actor's (0x18) flags get 0x20000000 when the radius changes */
    float radius;                       /* 0x08 */
} Sphere;

typedef struct T3D_XYZSPHERE {          /* t3dCreateXYZSphere 0x10024d30; the name is the PPC client's */
    int type;                           /* 0x00 always 0x2b */
    T3D_XYZ center;                     /* 0x04 */
    float radius;                       /* 0x10 */
} T3D_XYZSPHERE;

typedef struct Sphylinder {             /* our name (t3dCreateSphylinder 0x10024d70) */
    int type;                           /* 0x00 always 0x2c */
    T3D_OBJECT* owner;                  /* 0x04 as a sphere's; the height counts too */
    float height;                       /* 0x08 */
    float radius;                       /* 0x0C */
} Sphylinder;

typedef struct XYZSphylinder {          /* our name (t3dCreateXYZSphylinder 0x10024e20) */
    int type;                           /* 0x00 always 0x2d */
    T3D_XYZ base;                       /* 0x04 */
    float height;                       /* 0x10 */
    float radius;                       /* 0x14 */
} XYZSphylinder;
#endif
