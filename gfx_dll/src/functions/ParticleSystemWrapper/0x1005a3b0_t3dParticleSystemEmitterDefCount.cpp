/* 0x1005a3b0 t3dParticleSystemEmitterDefCount: gives how many emitter definitions there are. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemEmitterDefCount(void)
{
    return s_pParticleSystem->emitterDefCount;
}
