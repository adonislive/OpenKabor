/* 0x10055360 CParticleSystem::CondenseEmitterDef (named after the export t3dParticleSystemCondenseEmitterDef, which calls it;
   removeParticleEmitter here before): when an emitter definition before definition index (from 1) has the same data, puts its index in
   duplicate and takes definition index out, with its emitters; else duplicate is 0. Gives 0. The DLL's own mistakes: neither index nor
   malloc's answer is tested. */
// COMPILE_FLAGS: /O2
#include <stdlib.h>
#include <string.h>
#include "ParticleSystem.h"

int CParticleSystem::CondenseEmitterDef(int index, int* duplicate)
{
    int j;
    SEmitterDefData* data;
    CEmitterDef** defs;
    int i;

    *duplicate = 0;
    for (j = 1; j < index; j++) {
        if (_strcmpi(emitterDefData[j].name, emitterDefData[index].name) == 0 &&
            _strcmpi(emitterDefData[j].textureFile, emitterDefData[index].textureFile) == 0 &&
            emitterDefData[j].useDagAxes == emitterDefData[index].useDagAxes &&
            emitterDefData[j].noDepthWrite == emitterDefData[index].noDepthWrite &&
            emitterDefData[j].additive == emitterDefData[index].additive &&
            emitterDefData[j].alongAxis == emitterDefData[index].alongAxis &&
            emitterDefData[j].followEmitter == emitterDefData[index].followEmitter &&
            emitterDefData[j].duration == emitterDefData[index].duration &&
            emitterDefData[j].particleLife == emitterDefData[index].particleLife &&
            emitterDefData[j].beginCount == emitterDefData[index].beginCount &&
            emitterDefData[j].stepCount == emitterDefData[index].stepCount &&
            emitterDefData[j].stepRate == emitterDefData[index].stepRate &&
            emitterDefData[j].startDelay == emitterDefData[index].startDelay &&
            emitterDefData[j].fadeInTime == emitterDefData[index].fadeInTime &&
            emitterDefData[j].fadeOutTime == emitterDefData[index].fadeOutTime &&
            emitterDefData[j].growTime == emitterDefData[index].growTime &&
            emitterDefData[j].shrinkTime == emitterDefData[index].shrinkTime &&
            emitterDefData[j].fullCountDistance == emitterDefData[index].fullCountDistance &&
            emitterDefData[j].maxAlpha == emitterDefData[index].maxAlpha &&
            emitterDefData[j].shape == emitterDefData[index].shape &&
            emitterDefData[j].radius == emitterDefData[index].radius &&
            emitterDefData[j].radius2 == emitterDefData[index].radius2 &&
            emitterDefData[j].height == emitterDefData[index].height &&
            emitterDefData[j].offsetZ == emitterDefData[index].offsetZ &&
            emitterDefData[j].offsetX == emitterDefData[index].offsetX &&
            emitterDefData[j].offsetY == emitterDefData[index].offsetY &&
            emitterDefData[j].tiltX == emitterDefData[index].tiltX &&
            emitterDefData[j].tiltY == emitterDefData[index].tiltY &&
            emitterDefData[j].size == emitterDefData[index].size &&
            emitterDefData[j].depthOffset == emitterDefData[index].depthOffset &&
            emitterDefData[j].startRed == emitterDefData[index].startRed &&
            emitterDefData[j].startGreen == emitterDefData[index].startGreen &&
            emitterDefData[j].startBlue == emitterDefData[index].startBlue &&
            emitterDefData[j].endRed == emitterDefData[index].endRed &&
            emitterDefData[j].endGreen == emitterDefData[index].endGreen &&
            emitterDefData[j].endBlue == emitterDefData[index].endBlue &&
            emitterDefData[j].speedZMin == emitterDefData[index].speedZMin &&
            emitterDefData[j].speedZMax == emitterDefData[index].speedZMax &&
            emitterDefData[j].accelZ == emitterDefData[index].accelZ &&
            emitterDefData[j].speedXMin == emitterDefData[index].speedXMin &&
            emitterDefData[j].speedXMax == emitterDefData[index].speedXMax &&
            emitterDefData[j].accelX == emitterDefData[index].accelX &&
            emitterDefData[j].speedYMin == emitterDefData[index].speedYMin &&
            emitterDefData[j].speedYMax == emitterDefData[index].speedYMax &&
            emitterDefData[j].accelY == emitterDefData[index].accelY &&
            emitterDefData[j].speedOutMin == emitterDefData[index].speedOutMin &&
            emitterDefData[j].speedOutMax == emitterDefData[index].speedOutMax &&
            emitterDefData[j].accelOut == emitterDefData[index].accelOut &&
            emitterDefData[j].speedAroundMin == emitterDefData[index].speedAroundMin &&
            emitterDefData[j].speedAroundMax == emitterDefData[index].speedAroundMax &&
            emitterDefData[j].accelAround == emitterDefData[index].accelAround &&
            emitterDefData[j].gravity == emitterDefData[index].gravity &&
            emitterDefData[j].drift == emitterDefData[index].drift &&
            emitterDefData[j].frameCount == emitterDefData[index].frameCount &&
            emitterDefData[j].frameRate == emitterDefData[index].frameRate &&
            emitterDefData[j].spinSpeed == emitterDefData[index].spinSpeed)
            break;
    }
    if (j < index) {
        *duplicate = j;
        emitterDefCount--;
        data = (SEmitterDefData*)malloc(emitterDefCount * sizeof(SEmitterDefData));
        memcpy(data, emitterDefData, index * sizeof(SEmitterDefData));
        memcpy(&data[index], &emitterDefData[index + 1], (emitterDefCount - index) * sizeof(SEmitterDefData));
        free(emitterDefData);
        emitterDefData = data;
        delete emitterDefs[index];
        emitterDefs[index] = NULL;
        defs = (CEmitterDef**)malloc(emitterDefCount * sizeof(CEmitterDef*));
        memcpy(defs, emitterDefs, index * sizeof(CEmitterDef*));
        memcpy(&defs[index], &emitterDefs[index + 1], (emitterDefCount - index) * sizeof(CEmitterDef*));
        free(emitterDefs);
        emitterDefs = defs;
        for (i = 0; i < emitterDefCount; i++)
            emitterDefs[i]->data = &emitterDefData[i];
    }
    return 0;
}
