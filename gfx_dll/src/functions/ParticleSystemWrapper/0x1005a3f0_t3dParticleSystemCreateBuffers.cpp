/* 0x1005a3f0 _t3dParticleSystemCreateBuffers: makes the vertex buffer the particles are drawn from. Gives 0, or -1 without a device or
   when Direct3D can't make it. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int _t3dParticleSystemCreateBuffers(void)
{
    int result = -1;

    if (s_pParticleSystem->CreateBuffers() < 0)
        stfdebug("CParticleSystem::CreateBuffers() failed.\n");
    else
        result = 0;
    return result;
}
