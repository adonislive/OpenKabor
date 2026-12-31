/* 0x10055a00 CParticleSystem::AppendEmitterDefDataFile (named after the export t3dParticleSystemAppendEmitterDefDataFile, which calls it;
   appendParticleEmitterDefinitions here before): reads the emitter definitions of file and adds all but its first record after the ones
   there are. Gives 0, also when the file can't be read. The DLL's own mistake: malloc's answer, which AddEmitterDef 0x100551f0 does
   test, is not tested here, nor is that of `new`. */
// COMPILE_FLAGS: /O2 /GX
#include <stdlib.h>
#include <string.h>
#include "ParticleSystem.h"

int CParticleSystem::AppendEmitterDefDataFile(char* file)
{
    int count = 0;
    SEmitterDefData* data = NULL;
    int old;
    SEmitterDefData* newData;
    CEmitterDef** defs;
    int i;

    ReadEmitterDefData(file, &count, &data);
    if (count >= 2) {
        old = emitterDefCount;
        emitterDefCount = count + old - 1;
        newData = (SEmitterDefData*)malloc(emitterDefCount * sizeof(SEmitterDefData));
        memcpy(newData, emitterDefData, old * sizeof(SEmitterDefData));
        free(emitterDefData);
        emitterDefData = newData;
        memcpy(&newData[old], &data[1], (count - 1) * sizeof(SEmitterDefData));
        defs = (CEmitterDef**)malloc(emitterDefCount * sizeof(CEmitterDef*));
        memcpy(defs, emitterDefs, old * sizeof(CEmitterDef*));
        free(emitterDefs);
        emitterDefs = defs;
        for (i = old; i < emitterDefCount; i++)
            emitterDefs[i] = new CEmitterDef;
        for (i = 0; i < emitterDefCount; i++)
            emitterDefs[i]->data = &emitterDefData[i];
    }
    if (data != NULL)
        free(data);
    return 0;
}
