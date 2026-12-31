/* 0x1005a260 t3dParticleSystemAppendEmitterDefDataFile: adds the emitter definitions of a file, all but its first one, behind those there are.
   Gives 0, also when the file can't be read. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemAppendEmitterDefDataFile(char* file)
{
    return s_pParticleSystem->AppendEmitterDefDataFile(file);
}
