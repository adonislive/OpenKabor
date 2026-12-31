/* 0x1005a370 t3dParticleSystemDestroyBoundEmitters: destroys the emitters bound to an actor, with their particles; t3dDestroyActor 0x1000cb80
   calls it. Gives 0, or -1 when there were none. For a mistake in it see CParticleSystem::DestroyBoundEmitters 0x10055e10. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemDestroyBoundEmitters(T3D_ACTORINSTANCE* actor)
{
    return s_pParticleSystem->DestroyBoundEmitters(actor);
}
