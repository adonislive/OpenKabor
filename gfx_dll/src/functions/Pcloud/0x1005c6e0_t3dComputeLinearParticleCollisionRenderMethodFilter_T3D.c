// COMPILE_FLAGS: /O2
/* 0x1005c6e0 t3dComputeLinearParticleCollisionRenderMethodFilter_T3D: says whether a particle can hit the faces drawn with a render method;
   t3dComputeLinearParticleCollision_T3D 0x1005c6f0 hands it to s3dCollideRaySegmentWithWorld, s3dGetActorScaledAmbient 0x1004ac80 uses it too.
   Gives 1 when both of the method's two lowest bits are set (filled faces: Renderinfo.h), else 0. actor and data are
   not used. The clients have a function of its own for the second use, s3dGetActorScaledAmbientRenderMethodFilter; the linker will have
   kept one of the two. */
/* The test written as an if with return 1 / return 0: c2 loads the method as a dword and tests al, as in the DLL; the same
   test returned as an expression gives and eax, 3 / cmp eax, 3 (17 bytes), and any char cast loads a byte (1 byte). */
#include "Pcloud.h"

int __cdecl t3dComputeLinearParticleCollisionRenderMethodFilter_T3D(T3D_ACTORINSTANCE* actor, unsigned long method, unsigned long* data)
{
    if ((method & 3) == 3)
        return 1;
    return 0;
}
