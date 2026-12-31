/* 0x1005a280 t3dParticleSystemSaveEmitterDefDataFile: writes all emitter definitions to a file. Gives 0, or -1 when the file can't be
   opened or written; in the second case it stays open: the DLL's own mistake. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemSaveEmitterDefDataFile(char* file)
{
    return s_pParticleSystem->SaveEmitterDefDataFile(file);
}
