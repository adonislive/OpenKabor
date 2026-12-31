/* 0x1005a220 t3dParticleSystemAddEmitterDef: adds an emitter definition behind the others: a copy of definition copyFrom when that is above 0,
   else a blank one. Gives 0, or -1 without memory (for the mistakes then see CParticleSystem::AddEmitterDef 0x100551f0). What
   t3dParticleSystemEmitterDefData 0x1005a3c0 gave before is freed. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemAddEmitterDef(int copyFrom)
{
    return s_pParticleSystem->AddEmitterDef(copyFrom);
}
