/* 0x100551e0 CParticleSystem::boIsValid: whether the constructor 0x10054fe0 came to its end. CEmitter::boIsValid has the same code; the linker
   kept one copy. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

bool CParticleSystem::boIsValid() const
{
    return valid;
}
