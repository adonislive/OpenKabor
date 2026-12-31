/* 0x1005a3d0 t3dParticleSystemSetNearClipPlane: particles nearer to the camera than z, in the world's units, are not drawn. 2.0 at the start. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" void t3dParticleSystemSetNearClipPlane(float z)
{
    s_pParticleSystem->nearClipPlane = z;
}
