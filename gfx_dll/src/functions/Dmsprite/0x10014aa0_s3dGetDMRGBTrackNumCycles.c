/* 0x10014aa0 s3dGetDMRGBTrackNumCycles: how many cycles it has played. The DLL exports the same code as s3dGetDMSpriteMaterialPalette,
   s3dGetDMTrackNumCycles, t3dGet3DSpriteDefinitionNumPolygons, t3dGetLightDefinitionDefaultInstance, t3dGetLightSkipFrames,
   t3dGetPolyhedronDefinitionNumVertices, t3dGetTrackDefaultUpdateInterval and t3dGetZoneUserData too. */
#include "Dmsprite.h"

int __cdecl s3dGetDMRGBTrackNumCycles(DMRGBTrack* track)   /* 0x10014aa0 */
{
    return track->timing.numCycles;
}
