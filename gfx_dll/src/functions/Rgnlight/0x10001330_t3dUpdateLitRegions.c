/* 0x10001330 _t3dUpdateLitRegions: puts a point light into the regions its radius reaches now, after taking it out of those it was
   in. Gives what _t3dTraverseProximalRegions 0x10001140 gives: 0, or -49858 when memory is short. The name is the Mac client's, whose
   function does the same (there the code of _t3dRemoveFromLitRegions is written out in place of the call). */
#include "Rgnlight.h"

int __cdecl _t3dUpdateLitRegions(T3D_WORLD* world, T3D_POINTLIGHT* light)   /* 0x10001330 */
{
    _t3dRemoveFromLitRegions(world, light);
    return _t3dTraverseProximalRegions(world, &light->position, light->radiusOfInfluence, _t3dUpdateLitRegionCallback, light);
}
