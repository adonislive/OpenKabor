// COMPILE_FLAGS: /O2
/* ParticleSystem's constants, one block in the DLL: function_map\data_names.csv gives the first its address. Then its variable, whose section
   name gives it its address. */
#include "ParticleSystem.h"

/* the values of a blank emitter definition, in the order of the fields */
extern const char defaultName[] = "Blank Emitter Definition";   /* 0x100c74a0: name */
extern const char defaultTextureFile[] = "TextureFileName.dds"; /* 0x100c74bc: textureFile */
extern const float defaultDuration = 0.0f;                      /* 0x100c74d0: duration */
extern const float defaultParticleLife = -1.0f;                 /* 0x100c74d4: particleLife */
extern const float defaultStepRate = 0.0f;                      /* 0x100c74d8: stepRate */
extern const float defaultStartDelay = 0.0f;                    /* 0x100c74dc: startDelay */
extern const float defaultFadeInTime = 0.0f;                    /* 0x100c74e0: fadeInTime */
extern const float defaultFadeOutTime = 0.0f;                   /* 0x100c74e4: fadeOutTime */
extern const float defaultGrowTime = 0.0f;                      /* 0x100c74e8: growTime */
extern const float defaultShrinkTime = 0.0f;                    /* 0x100c74ec: shrinkTime */
extern const float defaultFullCountDistance = 80.0f;            /* 0x100c74f0: fullCountDistance */
extern const float defaultMaxAlpha = 1.0f;                      /* 0x100c74f4: maxAlpha */
extern const float defaultRadius = 0.0f;                        /* 0x100c74f8: radius */
extern const float defaultRadius2 = 0.0f;                       /* 0x100c74fc: radius2 */
extern const float defaultHeight = 0.0f;                        /* 0x100c7500: height */
extern const float defaultOffsetZ = 0.0f;                       /* 0x100c7504: offsetZ */
extern const float defaultOffsetX = 0.0f;                       /* 0x100c7508: offsetX */
extern const float defaultOffsetY = 0.0f;                       /* 0x100c750c: offsetY */
extern const float defaultTiltX = 0.0f;                         /* 0x100c7510: tiltX */
extern const float defaultTiltY = 0.0f;                         /* 0x100c7514: tiltY */
extern const float defaultSize = 1.0f;                          /* 0x100c7518: size */
extern const float defaultDepthOffset = 0.0f;                   /* 0x100c751c: depthOffset */
extern const float defaultSpeedZMin = 0.0f;                     /* 0x100c7520: speedZMin */
extern const float defaultSpeedZMax = 0.0f;                     /* 0x100c7524: speedZMax */
extern const float defaultAccelZ = 0.0f;                        /* 0x100c7528: accelZ */
extern const float defaultSpeedXMin = 0.0f;                     /* 0x100c752c: speedXMin */
extern const float defaultSpeedXMax = 0.0f;                     /* 0x100c7530: speedXMax */
extern const float defaultAccelX = 0.0f;                        /* 0x100c7534: accelX */
extern const float defaultSpeedYMin = 0.0f;                     /* 0x100c7538: speedYMin */
extern const float defaultSpeedYMax = 0.0f;                     /* 0x100c753c: speedYMax */
extern const float defaultAccelY = 0.0f;                        /* 0x100c7540: accelY */
extern const float defaultSpeedOutMin = 0.0f;                   /* 0x100c7544: speedOutMin */
extern const float defaultSpeedOutMax = 0.0f;                   /* 0x100c7548: speedOutMax */
extern const float defaultAccelOut = 0.0f;                      /* 0x100c754c: accelOut */
extern const float defaultSpeedAroundMin = 0.0f;                /* 0x100c7550: speedAroundMin */
extern const float defaultSpeedAroundMax = 0.0f;                /* 0x100c7554: speedAroundMax */
extern const float defaultAccelAround = 0.0f;                   /* 0x100c7558: accelAround */
extern const float defaultGravity = 0.0f;                       /* 0x100c755c: gravity */
extern const float defaultDrift = 0.0f;                         /* 0x100c7560: drift */
extern const float defaultFrameRate = 16.0f;                    /* 0x100c7564: frameRate */
extern const float defaultSpinSpeed = 0.0f;                     /* 0x100c7568: spinSpeed */
extern const float longestFrameTime = 1.0f;                     /* 0x100c756c: the longest time a frame counts for (ProcessFrame) */
extern const char FILE_IDENTIFICATION[4] = "EDD";               /* 0x100c7570: the start of an emitter definition data file */
extern const char FILE_CURRENT_VERSION[4] = "105";              /* 0x100c7574: the version that follows it */

#pragma bss_seg(".datz$103cb834")
extern "C" { int g_nParticlesRendered; }    /* 0x103cb834: how many particles this frame drew (t3dDoFPSOverlay 0x10069b70 shows it); the Mac name */
#pragma bss_seg(".datz$103cb838")
CParticleSystem* s_pParticleSystem;         /* 0x103cb838 */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$103cb828")
int g_0x103cb828[3];               /* 0x103cb828 */
#pragma bss_seg()
