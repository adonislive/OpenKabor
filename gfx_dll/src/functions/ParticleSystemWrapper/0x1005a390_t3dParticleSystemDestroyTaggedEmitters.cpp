/* 0x1005a390 t3dParticleSystemDestroyTaggedEmitters: destroys the emitters that were made with this tag, with their particles. Gives 0, or -1
   when there were none. For a mistake in it see CParticleSystem::DestroyTaggedEmitters 0x10055e80. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemDestroyTaggedEmitters(unsigned long tag)
{
    return s_pParticleSystem->DestroyTaggedEmitters(tag);
}
