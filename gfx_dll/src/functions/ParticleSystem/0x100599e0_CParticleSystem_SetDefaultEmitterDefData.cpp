/* 0x100599e0 CParticleSystem::SetDefaultEmitterDefData: gives definition index the values of a blank emitter definition; nothing
   happens when there is no such definition. */
// COMPILE_FLAGS: /O2
#include <string.h>
#include "ParticleSystem.h"

/* its two strings; its numbers are the constants in ParticleSystem.h (0x100c74d0..0x100c756b) */
extern const char defaultName[];            /* 0x100c74a0, "Blank Emitter Definition" */
extern const char defaultTextureFile[];     /* 0x100c74bc, "TextureFileName.dds" */

void CParticleSystem::SetDefaultEmitterDefData(int index)
{
    if (index >= 0 && index < emitterDefCount) {
        strcpy(emitterDefData[index].name, defaultName);                        /* 0x100c74a0 */
        strcpy(emitterDefData[index].textureFile, defaultTextureFile);          /* 0x100c74bc */
        emitterDefData[index].useDagAxes = 0;
        emitterDefData[index].noDepthWrite = 0;
        emitterDefData[index].additive = 0;
        emitterDefData[index].alongAxis = 0;
        emitterDefData[index].followEmitter = 0;
        emitterDefData[index].duration = defaultDuration;                       /* 0x100c74d0 */
        emitterDefData[index].particleLife = defaultParticleLife;               /* 0x100c74d4 */
        emitterDefData[index].beginCount = 1;
        emitterDefData[index].stepCount = 0;
        emitterDefData[index].stepRate = defaultStepRate;                       /* 0x100c74d8 */
        emitterDefData[index].startDelay = defaultStartDelay;                   /* 0x100c74dc */
        emitterDefData[index].fadeInTime = defaultFadeInTime;                   /* 0x100c74e0 */
        emitterDefData[index].fadeOutTime = defaultFadeOutTime;                 /* 0x100c74e4 */
        emitterDefData[index].growTime = defaultGrowTime;                       /* 0x100c74e8 */
        emitterDefData[index].shrinkTime = defaultShrinkTime;                   /* 0x100c74ec */
        emitterDefData[index].fullCountDistance = defaultFullCountDistance;     /* 0x100c74f0 */
        emitterDefData[index].maxAlpha = defaultMaxAlpha;                       /* 0x100c74f4 */
        emitterDefData[index].shape = 0;
        emitterDefData[index].radius = defaultRadius;                           /* 0x100c74f8 */
        emitterDefData[index].radius2 = defaultRadius2;                         /* 0x100c74fc */
        emitterDefData[index].height = defaultHeight;                           /* 0x100c7500 */
        emitterDefData[index].offsetZ = defaultOffsetZ;                         /* 0x100c7504 */
        emitterDefData[index].offsetX = defaultOffsetX;                         /* 0x100c7508 */
        emitterDefData[index].offsetY = defaultOffsetY;                         /* 0x100c750c */
        emitterDefData[index].tiltX = defaultTiltX;                             /* 0x100c7510 */
        emitterDefData[index].tiltY = defaultTiltY;                             /* 0x100c7514 */
        emitterDefData[index].size = defaultSize;                               /* 0x100c7518 */
        emitterDefData[index].depthOffset = defaultDepthOffset;                 /* 0x100c751c */
        emitterDefData[index].startRed = 0xff;
        emitterDefData[index].startGreen = 0xff;
        emitterDefData[index].startBlue = 0xff;
        emitterDefData[index].endRed = 0xff;
        emitterDefData[index].endGreen = 0xff;
        emitterDefData[index].endBlue = 0xff;
        emitterDefData[index].speedZMin = defaultSpeedZMin;                     /* 0x100c7520 */
        emitterDefData[index].speedZMax = defaultSpeedZMax;                     /* 0x100c7524 */
        emitterDefData[index].accelZ = defaultAccelZ;                           /* 0x100c7528 */
        emitterDefData[index].speedXMin = defaultSpeedXMin;                     /* 0x100c752c */
        emitterDefData[index].speedXMax = defaultSpeedXMax;                     /* 0x100c7530 */
        emitterDefData[index].accelX = defaultAccelX;                           /* 0x100c7534 */
        emitterDefData[index].speedYMin = defaultSpeedYMin;                     /* 0x100c7538 */
        emitterDefData[index].speedYMax = defaultSpeedYMax;                     /* 0x100c753c */
        emitterDefData[index].accelY = defaultAccelY;                           /* 0x100c7540 */
        emitterDefData[index].speedOutMin = defaultSpeedOutMin;                 /* 0x100c7544 */
        emitterDefData[index].speedOutMax = defaultSpeedOutMax;                 /* 0x100c7548 */
        emitterDefData[index].accelOut = defaultAccelOut;                       /* 0x100c754c */
        emitterDefData[index].speedAroundMin = defaultSpeedAroundMin;           /* 0x100c7550 */
        emitterDefData[index].speedAroundMax = defaultSpeedAroundMax;           /* 0x100c7554 */
        emitterDefData[index].accelAround = defaultAccelAround;                 /* 0x100c7558 */
        emitterDefData[index].gravity = defaultGravity;                         /* 0x100c755c */
        emitterDefData[index].drift = defaultDrift;                             /* 0x100c7560 */
        emitterDefData[index].frameCount = 16;
        emitterDefData[index].frameRate = defaultFrameRate;                     /* 0x100c7564 */
        emitterDefData[index].spinSpeed = defaultSpinSpeed;                     /* 0x100c7568 */
    }
}
