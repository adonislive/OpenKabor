/* 0x100551f0 CParticleSystem::AddEmitterDef (named after the export t3dParticleSystemAddEmitterDef, which calls it;
   addEmitterToParticleSystem here before): one emitter definition more, a copy of definition copyFrom when that is above 0, else a blank
   one. Gives 0, -1 when malloc has no memory. The DLL's own mistakes: emitterDefCount is one too high then; when only the second malloc
   fails, the old definitions still point into the table of data that was just freed; the result of `new` isn't tested; and with a copyFrom
   that is not the number of an old definition the new one stays as malloc gave it. eqgame never calls the export.
   What the source has to keep for the same code: one return with every failure going to done, the second one setting result
   again; and the two notFirst lines, without which each exit gets a copy of the end. */
// COMPILE_FLAGS: /O2 /GX
#include <stdlib.h>
#include <string.h>
#include "ParticleSystem.h"

__inline void notFirst(void) { }
extern void notFirst(void);

int CParticleSystem::AddEmitterDef(int copyFrom)
{
    int result = -1;
    SEmitterDefData* data;
    CEmitterDef** defs;
    int i;

    emitterDefCount++;
    data = (SEmitterDefData*)malloc(emitterDefCount * sizeof(SEmitterDefData));
    if (data == NULL) {
        stfdebug("Error allocating new emitter data definition table\n");
        goto done;
    }
    memcpy(data, emitterDefData, (emitterDefCount - 1) * sizeof(SEmitterDefData));
    free(emitterDefData);
    emitterDefData = data;
    if (copyFrom > 0)
        CopyEmitterDefData(emitterDefCount - 1, copyFrom);
    else
        SetDefaultEmitterDefData(emitterDefCount - 1);
    defs = (CEmitterDef**)malloc(emitterDefCount * sizeof(CEmitterDef*));
    if (defs == NULL) {
        stfdebug("Error allocating new emitter definition pointer array.\n");
        result = -1;
        goto done;
    }
    memcpy(defs, emitterDefs, (emitterDefCount - 1) * sizeof(CEmitterDef*));
    free(emitterDefs);
    emitterDefs = defs;
    emitterDefs[emitterDefCount - 1] = new CEmitterDef;
    for (i = 0; i < emitterDefCount; i++)
        emitterDefs[i]->data = &emitterDefData[i];
    result = 0;
done:
    return result;
}
