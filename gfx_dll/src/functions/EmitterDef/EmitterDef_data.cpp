// COMPILE_FLAGS: /O2
/* The values of a blank emitter definition, the first of two copies nothing in the DLL reads (0x100c72d4 and 0x100c75b8).
   CParticleSystem::SetDefaultEmitterDefData 0x100599e0 uses a third one (ParticleSystem_data.cpp, 0x100c74d0..0x100c756b), which lacks the
   whole numbers. They look like the constants of one header, compiled into three files; which the other two were is not known. One block:
   function_map\data_names.csv gives the first its address.
   The two numbers in front, 16 and 8, have no name: nothing reads them. Looked at: the code of the particles.
   CParticleSystem::ProcessFrame 0x10055ef0 takes 8 circles of 16 places for shape 2 when it makes fewer than 9 at a time, and 16 is
   also the least number of particles to begin with in CEmitterDef::CreateEmitter 0x10043840. Nothing shows that they are these,
   and the Mac client's data has no such block. */

extern const int g_0x100c72d4 = 16;   /* 0x100c72d4: nothing reads it */
extern const int g_0x100c72d8 = 8;   /* 0x100c72d8: nothing reads it */
extern const char defaultNameCopy1[28] = "Blank Emitter Definition";   /* 0x100c72dc: name */
extern const char defaultTextureFileCopy1[20] = "TextureFileName.dds";   /* 0x100c72f8: textureFile */
extern const int defaultUseDagAxesCopy1 = 0;   /* 0x100c730c: useDagAxes */
extern const int defaultNoDepthWriteCopy1 = 0;   /* 0x100c7310: noDepthWrite */
extern const int defaultAdditiveCopy1 = 0;   /* 0x100c7314: additive */
extern const int defaultAlongAxisCopy1 = 0;   /* 0x100c7318: alongAxis */
extern const int defaultFollowEmitterCopy1 = 0;   /* 0x100c731c: followEmitter */
extern const float defaultDurationCopy1 = 0.0f;   /* 0x100c7320: duration */
extern const float defaultParticleLifeCopy1 = -1.0f;   /* 0x100c7324: particleLife */
extern const int defaultBeginCountCopy1 = 1;   /* 0x100c7328: beginCount */
extern const int defaultStepCountCopy1 = 0;   /* 0x100c732c: stepCount */
extern const float defaultStepRateCopy1 = 0.0f;   /* 0x100c7330: stepRate */
extern const float defaultStartDelayCopy1 = 0.0f;   /* 0x100c7334: startDelay */
extern const float defaultFadeInTimeCopy1 = 0.0f;   /* 0x100c7338: fadeInTime */
extern const float defaultFadeOutTimeCopy1 = 0.0f;   /* 0x100c733c: fadeOutTime */
extern const float defaultGrowTimeCopy1 = 0.0f;   /* 0x100c7340: growTime */
extern const float defaultShrinkTimeCopy1 = 0.0f;   /* 0x100c7344: shrinkTime */
extern const float defaultFullCountDistanceCopy1 = 80.0f;   /* 0x100c7348: fullCountDistance */
extern const float defaultMaxAlphaCopy1 = 1.0f;   /* 0x100c734c: maxAlpha */
extern const int defaultShapeCopy1 = 0;   /* 0x100c7350: shape */
extern const float defaultRadiusCopy1 = 0.0f;   /* 0x100c7354: radius */
extern const float defaultRadius2Copy1 = 0.0f;   /* 0x100c7358: radius2 */
extern const float defaultHeightCopy1 = 0.0f;   /* 0x100c735c: height */
extern const float defaultOffsetZCopy1 = 0.0f;   /* 0x100c7360: offsetZ */
extern const float defaultOffsetXCopy1 = 0.0f;   /* 0x100c7364: offsetX */
extern const float defaultOffsetYCopy1 = 0.0f;   /* 0x100c7368: offsetY */
extern const float defaultTiltXCopy1 = 0.0f;   /* 0x100c736c: tiltX */
extern const float defaultTiltYCopy1 = 0.0f;   /* 0x100c7370: tiltY */
extern const float defaultSizeCopy1 = 1.0f;   /* 0x100c7374: size */
extern const float defaultDepthOffsetCopy1 = 0.0f;   /* 0x100c7378: depthOffset */
extern const int defaultStartRedCopy1 = 0xff;   /* 0x100c737c: startRed */
extern const int defaultStartGreenCopy1 = 0xff;   /* 0x100c7380: startGreen */
extern const int defaultStartBlueCopy1 = 0xff;   /* 0x100c7384: startBlue */
extern const int defaultEndRedCopy1 = 0xff;   /* 0x100c7388: endRed */
extern const int defaultEndGreenCopy1 = 0xff;   /* 0x100c738c: endGreen */
extern const int defaultEndBlueCopy1 = 0xff;   /* 0x100c7390: endBlue */
extern const float defaultSpeedZMinCopy1 = 0.0f;   /* 0x100c7394: speedZMin */
extern const float defaultSpeedZMaxCopy1 = 0.0f;   /* 0x100c7398: speedZMax */
extern const float defaultAccelZCopy1 = 0.0f;   /* 0x100c739c: accelZ */
extern const float defaultSpeedXMinCopy1 = 0.0f;   /* 0x100c73a0: speedXMin */
extern const float defaultSpeedXMaxCopy1 = 0.0f;   /* 0x100c73a4: speedXMax */
extern const float defaultAccelXCopy1 = 0.0f;   /* 0x100c73a8: accelX */
extern const float defaultSpeedYMinCopy1 = 0.0f;   /* 0x100c73ac: speedYMin */
extern const float defaultSpeedYMaxCopy1 = 0.0f;   /* 0x100c73b0: speedYMax */
extern const float defaultAccelYCopy1 = 0.0f;   /* 0x100c73b4: accelY */
extern const float defaultSpeedOutMinCopy1 = 0.0f;   /* 0x100c73b8: speedOutMin */
extern const float defaultSpeedOutMaxCopy1 = 0.0f;   /* 0x100c73bc: speedOutMax */
extern const float defaultAccelOutCopy1 = 0.0f;   /* 0x100c73c0: accelOut */
extern const float defaultSpeedAroundMinCopy1 = 0.0f;   /* 0x100c73c4: speedAroundMin */
extern const float defaultSpeedAroundMaxCopy1 = 0.0f;   /* 0x100c73c8: speedAroundMax */
extern const float defaultAccelAroundCopy1 = 0.0f;   /* 0x100c73cc: accelAround */
extern const float defaultGravityCopy1 = 0.0f;   /* 0x100c73d0: gravity */
extern const float defaultDriftCopy1 = 0.0f;   /* 0x100c73d4: drift */
extern const int defaultFrameCountCopy1 = 16;   /* 0x100c73d8: frameCount */
extern const float defaultFrameRateCopy1 = 16.0f;   /* 0x100c73dc: frameRate */
extern const float defaultSpinSpeedCopy1 = 0.0f;   /* 0x100c73e0: spinSpeed */
