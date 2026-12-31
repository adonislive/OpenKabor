/* 0x1005a2a0 t3dParticleSystemReleaseTexture: makes emitter definition `index` look for its texture again, by the file's name, the next time it
   is drawn: for when that name was changed. The texture itself stays in memory. Gives 0, or -1 when index is too high. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemReleaseTexture(int index)
{
    return s_pParticleSystem->ReleaseTexture(index);
}
