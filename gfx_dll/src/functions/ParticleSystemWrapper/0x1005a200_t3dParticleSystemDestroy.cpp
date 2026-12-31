/* 0x1005a200 t3dParticleSystemDestroy: frees the particle system, if there is one, with its emitters and textures. The vertex buffer is
   released with the device (_t3dParticleSystemReleaseBuffers 0x1005a420). */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" void t3dParticleSystemDestroy(void)
{
    if (s_pParticleSystem) {
        delete s_pParticleSystem;
        s_pParticleSystem = 0;
    }
}
