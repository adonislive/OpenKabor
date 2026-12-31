/* 0x1005a470 _t3dParticleSystemRender: draws the particles that are in the vertex buffer. Gives 0, or -1 when Direct3D refuses the
   buffer, a texture or the drawing. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int _t3dParticleSystemRender(void)
{
    int result = -1;

    if (s_pParticleSystem->Render() < 0)
        stfdebug("CParticleSystem::Render() failed.\n");
    else
        result = 0;
    return result;
}
