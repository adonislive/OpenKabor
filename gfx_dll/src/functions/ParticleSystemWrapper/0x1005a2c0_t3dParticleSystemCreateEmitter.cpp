/* 0x1005a2c0 t3dParticleSystemCreateEmitter: starts an effect: makes an emitter of definition `index`, at `place` or bound to an actor or to a
   part of it (dag), and puts it into `emitter`. Gives how many milliseconds the effect lasts, 0 for one of more than 600 seconds.
   Without an emitter it gives 0 when the definition is not usable or density is 0 or less, and -1 when index is too high or there is no
   memory. duration is in milliseconds too, 0 or less for the definition's own time; density and strength are 1.0 for what the definition
   says; tag: a number of the caller's to destroy it by (CEmitterDef::CreateEmitter 0x10043840). */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemCreateEmitter(int index, unsigned long tag, int duration, float density, float strength,
                                              T3D_XYZ place, T3D_ACTORINSTANCE* actor, T3D_DAG* dag, void** emitter)
{
    int result = -1;
    int ret;

    *emitter = 0;
    ret = s_pParticleSystem->CreateEmitter(index, tag, duration, density, strength, place, actor, dag, emitter);
    if (ret < 0)
        stfdebug("CParticleSystem::CreateEmitter() failed.\n");
    else
        result = ret;
    return result;
}
