/* 0x10055e10 CParticleSystem::DestroyBoundEmitters: destroys the emitters bound to an actor, for t3dDestroyActor 0x1000cb80. Gives 0, -1 when
   there were none.
   The DLL's own mistake: when two emitters of one definition that stand next to each other in its list are destroyed, those before them
   that are to stay fall out of the list and are never drawn or freed again. Those are newer ones: each new emitter is put first
   (CEmitterDef::CreateEmitter 0x10043840). */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::DestroyBoundEmitters(T3D_ACTORINSTANCE* actor) const
{
    int result = -1;
    int i;
    CEmitterDef* def;
    CEmitter* prev;
    CEmitter* e;
    CEmitter* next;

    for (i = 0; i < emitterDefCount; i++) {
        def = emitterDefs[i];
        for (prev = NULL, e = def->emitters; e != NULL; prev = e, e = next) {
            next = e->next;
            if (e->actor == actor) {
                if (prev != NULL)
                    prev->next = next;
                else
                    def->emitters = next;
                delete e;
                e = NULL;
                result = 0;
            }
        }
    }
    return result;
}
