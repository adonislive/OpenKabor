/* 0x10043830 CEmitterDef::ReleaseTexture (our name, as CParticleSystem::ReleaseTexture 0x10055c70, which calls it; resetEntityState here
   before): forgets the texture. */
#include <stdio.h>
#include "EmitterDef.h"

void CEmitterDef::ReleaseTexture()
{
    texture = NULL;
    usable = true;
}
