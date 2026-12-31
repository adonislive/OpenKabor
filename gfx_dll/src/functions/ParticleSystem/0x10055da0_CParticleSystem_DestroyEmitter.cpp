/* 0x10055da0 CParticleSystem::DestroyEmitter (named after the export t3dParticleSystemDestroyEmitter, which calls it;
   removeEmitterFromParticleSystem here before): takes an emitter from its definition's list and destroys it. Gives 0, or -1 when it is in none. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::DestroyEmitter(void* emitter)
{
    int result = -1;
    int i;
    CEmitterDef* def;
    CEmitter* prev;
    CEmitter* e;

    for (i = 0; i < emitterDefCount; i++) {
        def = emitterDefs[i];
        prev = NULL;
        for (e = def->emitters; e != NULL; prev = e, e = e->next) {
            if (e == emitter) {
                if (prev != NULL)
                    prev->next = e->next;
                else
                    def->emitters = e->next;
                delete e;
                result = 0;
                goto done;
            }
        }
    }
done:
    return result;
}
