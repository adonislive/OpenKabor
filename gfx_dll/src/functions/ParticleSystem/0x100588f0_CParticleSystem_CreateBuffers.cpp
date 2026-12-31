/* 0x100588f0 CParticleSystem::CreateBuffers: makes the vertex buffer the particles are drawn from, for 16000 points, six to a particle.
   Gives 0, -1 without a device or when Direct3D can't make it. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::CreateBuffers()
{
    int result = -1;

    if (device == NULL)
        stfdebug("Direct3D device has not been set.\n");
    else if (FAILED(device->CreateVertexBuffer(16000 * 0x20, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY,
                                                 D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1, D3DPOOL_DEFAULT,
                                                 &vertexBuffer)))
        stfdebug("IDirect3DDevice8::CreateVertexBuffer() failed to create vertex buffer for particle system.\n");
    else
        result = 0;
    return result;
}
