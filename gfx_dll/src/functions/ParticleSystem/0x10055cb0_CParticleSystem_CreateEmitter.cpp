/* 0x10055cb0 CParticleSystem::CreateEmitter: makes an emitter of the definition index and gives what CEmitterDef::CreateEmitter 0x10043840
   gives; 0 and no emitter when the definition is not usable, -1 when index is too high or there is no memory. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::CreateEmitter(int index, unsigned long tag, int duration, float density, float strength, T3D_XYZ place,
                                   T3D_ACTORINSTANCE* actor, T3D_DAG* dag, void** emitter) const
{
    int result = -1;
    int ret;

    *emitter = NULL;
    if (index >= emitterDefCount)
        stfdebug("Emitter definition index is out of range.\n");
    else if (!emitterDefs[index]->usable)
        result = 0;
    else if ((ret = emitterDefs[index]->CreateEmitter(tag, duration, density, strength, place, actor, dag, emitter)) < 0)
        stfdebug("CEmitterDef::CreateEmitter() failed.\n");
    else
        result = ret;
    return result;
}
