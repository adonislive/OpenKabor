/* 0x10054fe0 CParticleSystem::CParticleSystem: reads the emitter definitions from SpellsNew.edd (when there are none it makes two up,
   "None" and a blank one) and makes an emitter definition for each. The DLL's own mistake: neither malloc's answer nor that of `new` is
   tested. */
// COMPILE_FLAGS: /O2 /GX
#include <stdlib.h>
#include <string.h>
#include "ParticleSystem.h"

CParticleSystem::CParticleSystem()
{
    int i;

    valid = false;
    emitterDefData = NULL;
    emitterDefs = NULL;
    textures = NULL;
    vertexBuffer = NULL;
    device = NULL;
    lastFrameTime = 0;
    nearClipPlane = 2.0f;
    emitterDefCount = 0;
    ReadEmitterDefData("SpellsNew.edd", &emitterDefCount, &emitterDefData);
    if (emitterDefCount == 0) {
        emitterDefCount = 2;
        emitterDefData = (SEmitterDefData*)malloc(2 * sizeof(SEmitterDefData));
        memset(emitterDefData, 0, sizeof(SEmitterDefData));
        strcpy(emitterDefData[0].name, "None");
        strcpy(emitterDefData[0].textureFile, "nul");
        SetDefaultEmitterDefData(1);
    }
    emitterDefs = (CEmitterDef**)malloc(emitterDefCount * sizeof(CEmitterDef*));
    for (i = 0; i < emitterDefCount; i++) {
        emitterDefs[i] = new CEmitterDef;
        emitterDefs[i]->data = &emitterDefData[i];
    }
    valid = true;
}
