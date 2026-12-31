/* 0x1005a350 t3dParticleSystemDestroyEmitter: ends an effect at once: destroys the emitter with its particles. Gives 0, or -1 when there is no
   such emitter. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemDestroyEmitter(void* emitter)
{
    return s_pParticleSystem->DestroyEmitter(emitter);
}
