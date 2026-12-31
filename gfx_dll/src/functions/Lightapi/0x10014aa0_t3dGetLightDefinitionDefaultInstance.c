/* 0x10014aa0 t3dGetLightDefinitionDefaultInstance: the light that a definition holds itself; the others are copied from it.
   s3dGetDMRGBTrackNumCycles has the same code; the linker kept one copy. */
#include "Lightapi.h"

struct T3D_tagLIGHTINSTANCE* __cdecl t3dGetLightDefinitionDefaultInstance(T3D_LIGHTDEFINITION* definition)   /* 0x10014aa0 */
{
    return definition->defaultInstance;
}
