/* 0x100551e0 CEmitter::boIsValid: whether it was made without an error.
   CParticleSystem::boIsValid has the same code; the linker kept one copy. */
// COMPILE_FLAGS: /O2
#include "Emitter.h"

bool CEmitter::boIsValid() const   /* 0x100551e0 */
{
    return valid;
}
