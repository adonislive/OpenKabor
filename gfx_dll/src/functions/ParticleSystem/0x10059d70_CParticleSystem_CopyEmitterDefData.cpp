/* 0x10059d70 CParticleSystem::CopyEmitterDefData (our name; copyEmitterProperties here before): copies emitter definition from over
   emitter definition to; nothing happens when one of them does not exist. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "ParticleSystem.h"

void CParticleSystem::CopyEmitterDefData(int to, int from)
{
    if (to >= 0 && to < emitterDefCount && from >= 0 && from < emitterDefCount) {
        strcpy(emitterDefData[to].name, emitterDefData[from].name);
        strcpy(emitterDefData[to].textureFile, emitterDefData[from].textureFile);
        emitterDefData[to].useDagAxes = emitterDefData[from].useDagAxes;
        emitterDefData[to].noDepthWrite = emitterDefData[from].noDepthWrite;
        emitterDefData[to].additive = emitterDefData[from].additive;
        emitterDefData[to].alongAxis = emitterDefData[from].alongAxis;
        emitterDefData[to].followEmitter = emitterDefData[from].followEmitter;
        emitterDefData[to].duration = emitterDefData[from].duration;
        emitterDefData[to].particleLife = emitterDefData[from].particleLife;
        emitterDefData[to].beginCount = emitterDefData[from].beginCount;
        emitterDefData[to].stepCount = emitterDefData[from].stepCount;
        emitterDefData[to].stepRate = emitterDefData[from].stepRate;
        emitterDefData[to].startDelay = emitterDefData[from].startDelay;
        emitterDefData[to].fadeInTime = emitterDefData[from].fadeInTime;
        emitterDefData[to].fadeOutTime = emitterDefData[from].fadeOutTime;
        emitterDefData[to].growTime = emitterDefData[from].growTime;
        emitterDefData[to].shrinkTime = emitterDefData[from].shrinkTime;
        emitterDefData[to].fullCountDistance = emitterDefData[from].fullCountDistance;
        emitterDefData[to].maxAlpha = emitterDefData[from].maxAlpha;
        emitterDefData[to].shape = emitterDefData[from].shape;
        emitterDefData[to].radius = emitterDefData[from].radius;
        emitterDefData[to].radius2 = emitterDefData[from].radius2;
        emitterDefData[to].height = emitterDefData[from].height;
        emitterDefData[to].offsetZ = emitterDefData[from].offsetZ;
        emitterDefData[to].offsetX = emitterDefData[from].offsetX;
        emitterDefData[to].offsetY = emitterDefData[from].offsetY;
        emitterDefData[to].tiltX = emitterDefData[from].tiltX;
        emitterDefData[to].tiltY = emitterDefData[from].tiltY;
        emitterDefData[to].size = emitterDefData[from].size;
        emitterDefData[to].depthOffset = emitterDefData[from].depthOffset;
        emitterDefData[to].startRed = emitterDefData[from].startRed;
        emitterDefData[to].startGreen = emitterDefData[from].startGreen;
        emitterDefData[to].startBlue = emitterDefData[from].startBlue;
        emitterDefData[to].endRed = emitterDefData[from].endRed;
        emitterDefData[to].endGreen = emitterDefData[from].endGreen;
        emitterDefData[to].endBlue = emitterDefData[from].endBlue;
        emitterDefData[to].speedZMin = emitterDefData[from].speedZMin;
        emitterDefData[to].speedZMax = emitterDefData[from].speedZMax;
        emitterDefData[to].accelZ = emitterDefData[from].accelZ;
        emitterDefData[to].speedXMin = emitterDefData[from].speedXMin;
        emitterDefData[to].speedXMax = emitterDefData[from].speedXMax;
        emitterDefData[to].accelX = emitterDefData[from].accelX;
        emitterDefData[to].speedYMin = emitterDefData[from].speedYMin;
        emitterDefData[to].speedYMax = emitterDefData[from].speedYMax;
        emitterDefData[to].accelY = emitterDefData[from].accelY;
        emitterDefData[to].speedOutMin = emitterDefData[from].speedOutMin;
        emitterDefData[to].speedOutMax = emitterDefData[from].speedOutMax;
        emitterDefData[to].accelOut = emitterDefData[from].accelOut;
        emitterDefData[to].speedAroundMin = emitterDefData[from].speedAroundMin;
        emitterDefData[to].speedAroundMax = emitterDefData[from].speedAroundMax;
        emitterDefData[to].accelAround = emitterDefData[from].accelAround;
        emitterDefData[to].gravity = emitterDefData[from].gravity;
        emitterDefData[to].drift = emitterDefData[from].drift;
        emitterDefData[to].frameCount = emitterDefData[from].frameCount;
        emitterDefData[to].frameRate = emitterDefData[from].frameRate;
        emitterDefData[to].spinSpeed = emitterDefData[from].spinSpeed;
    }
}
