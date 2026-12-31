/* 0x10055c70 CParticleSystem::ReleaseTexture (named after the export t3dParticleSystemReleaseTexture, which calls it;
   releaseParticleTexture here before): an emitter definition forgets its texture, so Render 0x100584b0 looks for it again by the file's
   name; the texture itself stays in the list. Gives 0, -1 when index is too high. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::ReleaseTexture(int index)
{
    int result = -1;

    if (index >= emitterDefCount)
        stfdebug("Emitter definition index is out of range.\n");
    else {
        emitterDefs[index]->ReleaseTexture();
        result = 0;
    }
    return result;
}
