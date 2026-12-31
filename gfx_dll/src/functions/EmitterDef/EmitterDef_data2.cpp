// COMPILE_FLAGS: /O2
/* The values of a blank emitter definition, the second of two copies nothing in the DLL reads (0x100c72d4 and 0x100c75b8).
   CParticleSystem::SetDefaultEmitterDefData 0x100599e0 uses a third one (ParticleSystem_data.cpp, 0x100c74d0..0x100c756b), which lacks the
   whole numbers. They look like the constants of one header, compiled into three files; which the other two were is not known. One block:
   function_map\data_names.csv gives the first its address.
   The two numbers in front, 16 and 8, have no name: nothing reads them. Looked at: the code of the particles.
   CParticleSystem::ProcessFrame 0x10055ef0 takes 8 circles of 16 places for shape 2 when it makes fewer than 9 at a time, and 16 is
   also the least number of particles to begin with in CEmitterDef::CreateEmitter 0x10043840. Nothing shows that they are these,
   and the Mac client's data has no such block. */

extern const int g_0x100c75b8 = 16;   /* 0x100c75b8: nothing reads it */
extern const int g_0x100c75bc = 8;   /* 0x100c75bc: nothing reads it */
extern const char defaultNameCopy2[28] = "Blank Emitter Definition";   /* 0x100c75c0: name */
extern const char defaultTextureFileCopy2[20] = "TextureFileName.dds";   /* 0x100c75dc: textureFile */
extern const int defaultUseDagAxesCopy2 = 0;   /* 0x100c75f0: useDagAxes */
extern const int defaultNoDepthWriteCopy2 = 0;   /* 0x100c75f4: noDepthWrite */
extern const int defaultAdditiveCopy2 = 0;   /* 0x100c75f8: additive */
extern const int defaultAlongAxisCopy2 = 0;   /* 0x100c75fc: alongAxis */
extern const int defaultFollowEmitterCopy2 = 0;   /* 0x100c7600: followEmitter */
extern const float defaultDurationCopy2 = 0.0f;   /* 0x100c7604: duration */
extern const float defaultParticleLifeCopy2 = -1.0f;   /* 0x100c7608: particleLife */
extern const int defaultBeginCountCopy2 = 1;   /* 0x100c760c: beginCount */
extern const int defaultStepCountCopy2 = 0;   /* 0x100c7610: stepCount */
extern const float defaultStepRateCopy2 = 0.0f;   /* 0x100c7614: stepRate */
extern const float defaultStartDelayCopy2 = 0.0f;   /* 0x100c7618: startDelay */
extern const float defaultFadeInTimeCopy2 = 0.0f;   /* 0x100c761c: fadeInTime */
extern const float defaultFadeOutTimeCopy2 = 0.0f;   /* 0x100c7620: fadeOutTime */
extern const float defaultGrowTimeCopy2 = 0.0f;   /* 0x100c7624: growTime */
extern const float defaultShrinkTimeCopy2 = 0.0f;   /* 0x100c7628: shrinkTime */
extern const float defaultFullCountDistanceCopy2 = 80.0f;   /* 0x100c762c: fullCountDistance */
extern const float defaultMaxAlphaCopy2 = 1.0f;   /* 0x100c7630: maxAlpha */
extern const int defaultShapeCopy2 = 0;   /* 0x100c7634: shape */
extern const float defaultRadiusCopy2 = 0.0f;   /* 0x100c7638: radius */
extern const float defaultRadius2Copy2 = 0.0f;   /* 0x100c763c: radius2 */
extern const float defaultHeightCopy2 = 0.0f;   /* 0x100c7640: height */
extern const float defaultOffsetZCopy2 = 0.0f;   /* 0x100c7644: offsetZ */
extern const float defaultOffsetXCopy2 = 0.0f;   /* 0x100c7648: offsetX */
extern const float defaultOffsetYCopy2 = 0.0f;   /* 0x100c764c: offsetY */
extern const float defaultTiltXCopy2 = 0.0f;   /* 0x100c7650: tiltX */
extern const float defaultTiltYCopy2 = 0.0f;   /* 0x100c7654: tiltY */
extern const float defaultSizeCopy2 = 1.0f;   /* 0x100c7658: size */
extern const float defaultDepthOffsetCopy2 = 0.0f;   /* 0x100c765c: depthOffset */
extern const int defaultStartRedCopy2 = 0xff;   /* 0x100c7660: startRed */
extern const int defaultStartGreenCopy2 = 0xff;   /* 0x100c7664: startGreen */
extern const int defaultStartBlueCopy2 = 0xff;   /* 0x100c7668: startBlue */
extern const int defaultEndRedCopy2 = 0xff;   /* 0x100c766c: endRed */
extern const int defaultEndGreenCopy2 = 0xff;   /* 0x100c7670: endGreen */
extern const int defaultEndBlueCopy2 = 0xff;   /* 0x100c7674: endBlue */
extern const float defaultSpeedZMinCopy2 = 0.0f;   /* 0x100c7678: speedZMin */
extern const float defaultSpeedZMaxCopy2 = 0.0f;   /* 0x100c767c: speedZMax */
extern const float defaultAccelZCopy2 = 0.0f;   /* 0x100c7680: accelZ */
extern const float defaultSpeedXMinCopy2 = 0.0f;   /* 0x100c7684: speedXMin */
extern const float defaultSpeedXMaxCopy2 = 0.0f;   /* 0x100c7688: speedXMax */
extern const float defaultAccelXCopy2 = 0.0f;   /* 0x100c768c: accelX */
extern const float defaultSpeedYMinCopy2 = 0.0f;   /* 0x100c7690: speedYMin */
extern const float defaultSpeedYMaxCopy2 = 0.0f;   /* 0x100c7694: speedYMax */
extern const float defaultAccelYCopy2 = 0.0f;   /* 0x100c7698: accelY */
extern const float defaultSpeedOutMinCopy2 = 0.0f;   /* 0x100c769c: speedOutMin */
extern const float defaultSpeedOutMaxCopy2 = 0.0f;   /* 0x100c76a0: speedOutMax */
extern const float defaultAccelOutCopy2 = 0.0f;   /* 0x100c76a4: accelOut */
extern const float defaultSpeedAroundMinCopy2 = 0.0f;   /* 0x100c76a8: speedAroundMin */
extern const float defaultSpeedAroundMaxCopy2 = 0.0f;   /* 0x100c76ac: speedAroundMax */
extern const float defaultAccelAroundCopy2 = 0.0f;   /* 0x100c76b0: accelAround */
extern const float defaultGravityCopy2 = 0.0f;   /* 0x100c76b4: gravity */
extern const float defaultDriftCopy2 = 0.0f;   /* 0x100c76b8: drift */
extern const int defaultFrameCountCopy2 = 16;   /* 0x100c76bc: frameCount */
extern const float defaultFrameRateCopy2 = 16.0f;   /* 0x100c76c0: frameRate */
extern const float defaultSpinSpeedCopy2 = 0.0f;   /* 0x100c76c4: spinSpeed */
