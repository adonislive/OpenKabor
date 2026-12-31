/* Rgnlight.h -- which regions a light reaches. _t3dRemoveFromLitRegions and _t3dUpdateLitRegions are in Lightapi.h. "Rgnlight" is a
   hint from the Mac client's file list (SRC/collsn/Rgnlight.c); nothing in this DLL names the file. */
#ifndef RGNLIGHT_H
#define RGNLIGHT_H

#include "Lightapi.h"
#include "Proximal.h"

int __cdecl _t3dUpdateLitRegionCallback(T3D_WORLD* world, T3D_REGION* region, void* data);            /* 0x10001360 */

#endif
