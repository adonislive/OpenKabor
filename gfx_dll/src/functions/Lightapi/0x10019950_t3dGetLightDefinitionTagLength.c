/* 0x10019950 t3dGetLightDefinitionTagLength: meant to give how long a definition's tag is, but the test is the wrong way round, the
   DLL's own mistake: 0 when there is a tag, and when there is none it reads at address 0. */
#include "Lightapi.h"

unsigned int __cdecl t3dGetLightDefinitionTagLength(T3D_LIGHTDEFINITION* definition)   /* 0x10019950 */
{
    if (definition->tag)
        return 0;
    return strlen(definition->tag);
}
