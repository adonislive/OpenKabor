/* 0x1005a430 _t3dParticleSystemProcessFrame: moves all particles on by the time since the last frame, starts new ones and writes those in view
   into the vertex buffer. It draws only when the buffer fills up; the rest is for _t3dParticleSystemRender 0x1005a470. Gives 0, or -1
   when Direct3D can't lock or unlock the buffer or the drawing fails. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int _t3dParticleSystemProcessFrame(T3D_WORLD* world, struct T3D_tagCAMERA* camera)
{
    int result = -1;

    if (s_pParticleSystem->ProcessFrame(world, camera) < 0)
        stfdebug("CParticleSystem::ProcessFrame() failed.\n");
    else
        result = 0;
    return result;
}
