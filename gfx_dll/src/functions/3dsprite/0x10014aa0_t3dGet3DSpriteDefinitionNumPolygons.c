/* 0x10014aa0 t3dGet3DSpriteDefinitionNumPolygons: how many polygons a 3D sprite definition has. s3dGetDMRGBTrackNumCycles has the same code; the
   linker kept one copy. */
#include "3dsprite.h"

unsigned int __cdecl t3dGet3DSpriteDefinitionNumPolygons(Sprite3DDefinition* definition)   /* 0x10014aa0 */
{
    return definition->numPolygons;
}
