/* 0x1005a330 t3dParticleSystemReplaceEmitterBinding: binds the emitters that are bound to actor `from` to actor `to`, as when a player's figure
   is exchanged for another. They are bound to the whole actor then, not to a part of it. Gives 0, or -1 when there were none. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemReplaceEmitterBinding(T3D_ACTORINSTANCE* from, T3D_ACTORINSTANCE* to)
{
    return s_pParticleSystem->ReplaceEmitterBinding(from, to);
}
