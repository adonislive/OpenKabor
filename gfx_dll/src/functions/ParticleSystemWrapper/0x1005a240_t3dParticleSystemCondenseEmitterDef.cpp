/* 0x1005a240 t3dParticleSystemCondenseEmitterDef: when an earlier emitter definition, from number 1 on, has the same values as definition
   `index`, puts that one's number in `result` and takes definition `index` out, with its emitters; else `result` is 0. Always 0. The
   definitions behind it move up. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemCondenseEmitterDef(int index, int* result)
{
    return s_pParticleSystem->CondenseEmitterDef(index, result);
}
