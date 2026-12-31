/* COMPILE_FLAGS: /O2 */
/* The collision tests' data; the section name gives each one its address. */
#include "s3dcoll.h"

int unCollisionKey = 1;                 /* 0x100da080: counts the collision searches */

#pragma bss_seg(".datz$10103720")
S3D_COLLSPHERE_INFO ActorSphereInfo;    /* 0x10103720: the sphere moved into the space of the actor being tested */
#pragma bss_seg(".datz$10103788")
int unExcludeKey;                       /* 0x10103788: the search under way: what unCollisionKey was when it began */
#pragma bss_seg(".datz$10103790")
S3D_COLLRAY_INFO ActorRayInfo;          /* 0x10103790: the ray moved into the space of the actor being tested */
#pragma bss_seg(".datz$101037f8")
T3D_XYZ xyzNoCenterOffset;              /* 0x101037f8: 0, 0, 0: in the place of a sprite's center when an actor's own polyhedron is tested */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$10103718")
int g_0x10103718[2];                    /* 0x10103718 */
#pragma bss_seg()
