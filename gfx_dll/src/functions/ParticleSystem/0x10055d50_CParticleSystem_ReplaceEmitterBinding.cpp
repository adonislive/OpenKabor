/* 0x10055d50 CParticleSystem::ReplaceEmitterBinding: binds the emitters bound to one object to another, to the whole of it and not to a
   part. Gives 0, -1 when there were none. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::ReplaceEmitterBinding(T3D_ACTORINSTANCE* from, T3D_ACTORINSTANCE* to) const
{
    int result = -1;
    int i;
    CEmitter* emitter;

    for (i = 0; i < emitterDefCount; i++) {
        for (emitter = emitterDefs[i]->emitters; emitter != NULL; emitter = emitter->next) {
            if (emitter->actor == from) {
                emitter->actor = to;
                emitter->dag = NULL;
                result = 0;
            }
        }
    }
    return result;
}
