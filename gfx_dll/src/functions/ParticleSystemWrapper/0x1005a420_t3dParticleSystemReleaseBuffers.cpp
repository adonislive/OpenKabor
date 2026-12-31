/* 0x1005a420 _t3dParticleSystemReleaseBuffers: releases that vertex buffer, before the device is reset or released. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" void _t3dParticleSystemReleaseBuffers(void)
{
    s_pParticleSystem->ReleaseBuffers();
}
