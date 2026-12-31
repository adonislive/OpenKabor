/* 0x1005a3c0 t3dParticleSystemEmitterDefData: gives the emitter definitions themselves, t3dParticleSystemEmitterDefCount records in a row, not
   a copy. The place is good until a definition is added or taken out. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" SEmitterDefData* t3dParticleSystemEmitterDefData(void)
{
    return s_pParticleSystem->emitterDefData;
}
