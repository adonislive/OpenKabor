/* 0x1005a180 t3dParticleSystemCreate: makes the one particle system, which draws the effects of spells, with the emitter definitions of
   SpellsNew.edd. Gives 0, or -1 without memory for it (`new` is the C runtime's and gives 0 then). It has to be there before the device
   is started and as long as actors are destroyed: none of the functions after it, but t3dParticleSystemDestroy, checks for it, and
   without it they crash. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

extern "C" int t3dParticleSystemCreate(void)
{
    int result = -1;

    s_pParticleSystem = new CParticleSystem;
    if (!s_pParticleSystem)
        stfdebug("CParticleSystem construction failed.\n");
    else if (!s_pParticleSystem->boIsValid()) {
        stfdebug("Constructed invalid CParticleSystem object.\n");
        delete s_pParticleSystem;
        s_pParticleSystem = 0;
    }
    else
        result = 0;
    return result;
}
