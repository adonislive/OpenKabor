/* 0x10058940 CParticleSystem::ReleaseBuffers: lets go of the vertex buffer. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

void CParticleSystem::ReleaseBuffers()
{
    if (vertexBuffer) {
        vertexBuffer->Release();
        vertexBuffer = NULL;
    }
}
