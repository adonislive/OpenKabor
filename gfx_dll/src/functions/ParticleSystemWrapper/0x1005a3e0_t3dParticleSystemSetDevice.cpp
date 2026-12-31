/* 0x1005a3e0 _t3dParticleSystemSetDevice: sets the Direct3D device the particles are drawn with; before _t3dParticleSystemCreateBuffers. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" void _t3dParticleSystemSetDevice(IDirect3DDevice8* device)
{
    s_pParticleSystem->device = device;
}
