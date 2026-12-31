/* Proximal.h -- going through the regions near a place, down the world's BSP tree. "Proximal" is a hint from the Mac client's file
   list (SRC/collsn/Proximal.c); nothing in this DLL names the file. */
#ifndef PROXIMAL_H
#define PROXIMAL_H

#include "World.h"
#include "Object.h"
#include "Zoneapi.h"

/* what _t3dTraverseProximalRegions calls for each region it reaches: 0 to go on */
typedef int (__cdecl* ProximalRegionCallback)(T3D_WORLD* world, T3D_REGION* region, void* data);

int __cdecl _t3dTraverseProximalRegions(T3D_WORLD* world, T3D_XYZ* position, float radius,
    ProximalRegionCallback callback, void* data);                                                              /* 0x10001140 */

#endif
