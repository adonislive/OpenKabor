#include <string.h>  // strcpy (the real C runtime header)
extern "C" int _imp__g_0x007f97d4;  // C name of __imp__g_0x007f97d4, the symbol the dllimport files use
#define EQGFX_DX8_NO_DECLARATIONS   // this file writes the slots as raw ints (GetProcAddress results, 0)
#include "EQGfx_Dx8.h"   // t3dGetCameraLocation, s3dGetWorldVisibleActorList, t3dGetActorLocation, t3dFloatFastCosine, t3dFloatFastSine, t3dSetPointLightXYZ, t3dStopPCloudAndAutoDestroy, t3dSetRainColor, t3dUpdateDisplay, s3dSetCameraActorYon, t3dDeviceSupportsResolution, t3dSetCameraLens, t3dClearRenderToBlack, t3dSetFog, t3dSetActorUserData, t3dCreateLight, t3dCreatePointLightEx, t3dSetPointLightStaticSceneInfluenceFlag, t3dSetPointLightDynamicSceneInfluenceFlag, t3dDestroyPointLight, s3dPickObjectOnScreen, t3dIsActorInvisible, t3dGetActorDefinitionDefaultInstance, t3dGetActorSprite, t3dComputeActorDefinitionBoundingRadius, t3dCreateSphere, t3dCreateActorEx, t3dSet2DSpriteCurrentFrame, t3dDestroySphere, t3dSetActorBoundingRadius, t3dUpdateTouchedRegions, t3dDestroyActor, t3dGetActorDefinition, t3dGetActorDefinitionNumActions, t3dGetActorDefinitionNumLevelsOfDetail, t3dGetHierarchicalSpriteDefinition, t3dGetHierarchicalSpriteDefinitionDefaultInstance, t3dGetHierarchicalSpriteCollisionVolume, t3dDuplicateHierarchicalSprite, t3dGetActorCollisionVolumeType, t3dGetActorCollisionVolume, t3dDestroyVolume, s3dDetachSkinFromHierarchicalSprite, s3dDuplicateDMSprite, s3dSetDMSpriteMaterialPalette, s3dAttachSkinToHierarchicalSprite, t3dSetDagSprite, s3dCreateDMSprite, t3dCreateHierarchicalSprite, t3dGetHierarchicalSpriteDefinitionBoundingRadius, t3dSetHierarchicalSpriteDefinitionBoundingRadius, t3dDestroyHierarchicalSprite, s3dDestroyDMSprite, s3dCreateStringSprite, s3dSetStringSpriteMaxScaleFactor, s3dSetStringSpriteYonClip, s3dSetStringSpriteTint, s3dDestroyStringSprite, t3dBindParticleCloudSpawn, t3dSetSkyDualLayer, t3dFloatSine, t3dFloatCosine, t3dSetDirectionalLightNormal, t3dFloatSqrt, t3dSetRadialFloraCenter, t3dSetRadialFloraRadius, t3dSetRadialFloraObjectList, t3dFastFileInit, t3dDefineBMInfo, t3dFastFileFinish, s3dSetPrecalcLighting, s3dGetActorScaledAmbient, s3dSetWorldSpecialAmbient, t3dHierarchicalSpriteUpdateAllTransformations, t3dGetCurrentDagObjectToWorldTransform, t3dSetBlitSpriteTint, t3dGetActorUserData, t3dGetZonesContainingWorldXYZPosition, t3dGetZoneUserData, t3dGetPointLightXYZ, t3dIsHierarchicalSpriteValid, t3dGetHierarchicalSpriteDefinitionNumDags, t3dGetTrackDefaultUpdateInterval, t3dDagHasPendingTrack, t3dSetDagSpeed, t3dSetDagReverse, t3dSetDagPendingSpeed, t3dSetDagPendingReverse, t3dGetWorldTime, t3dDagFadeToNewTrack, t3dSetDagPendingOneCycle, t3dSetDagPendingInterpolate, t3dSetDagTrack, t3dRestartDagFromThisTime, t3dGetDagDynamic, t3dGetCurrentDagFrameTransform, t3dSetCurrentDagFrameTransformation, t3dAngleArcTangentFloat, s3dCollideActorWithWorld, s3dCollideActorWithWorldAlongUnitDirection, t3dGetSphereRadius, t3dGetScaledActorBoundingRadius, t3dParticleSystemDestroyTaggedEmitters, t3dSetPCloudBlitsprite, t3dSetPCloudGravity, t3dSetPCloudSpawnNormal, t3dSetPCloudSpawnRadius, t3dSetPCloudSpawnAngle, t3dSetPCloudSpawnLifespan, t3dSetPCloudSpawnVelocity, t3dSetPCloudSpawnRate, t3dSetPCloudSpawnScale, t3dSetPCloudColor, t3dSetPCloudDuration, t3dClearDisplayBuffers, t3dOverlayCreate, t3dOverlayDestroy, GetDetailPaletteInfo, GetCpuSpeed2, GetCpuSpeed3, s3dCollideRaySegmentWithWorld, s3dCreateFontTexture, s3dDestroyFontTexture, s3dDisableActorDupRemoval, s3dEnableActorDupRemoval, s3dGetDMSpriteDefinition, s3dGetMaterialPaletteEntry, s3dGetNumObsoleteObjects, s3dParsePatchLighting, s3dRaySegmentHitsWorldSolid, s3dSetDynamicLOD, s3dSetMaterialPaletteEntry, s3dSetMaterialPaletteEntryTint, t3dAddDirectionalLightToRegion, t3dBindPointLightToDMSprite, t3dCalculateAccurateCoefficientsFromHeadingPitchRoll, t3dChangeDeviceResolution, t3dCleanUpLibrary, t3dCreate3DSprite, t3dCreateCamera, t3dCreateDirectionalLight, t3dCreatePalette, t3dCreateRenderContext, t3dCreateWorld, t3dGetCharWidths, t3dDestroyFont, t3dDeferTextW, t3dDeferTextOnOverlayW, t3dDeferRectC, t3dDeferQuadC, t3dDeferQuadTexC, t3dDeferLineC, t3dDeferRect, t3dDeferQuadTex, t3dDefer2DQuad, t3dClearDeferred2DItems, t3dDestroy3DSprite, t3dDestroyCamera, t3dDestroyPalette, t3dDestroyRenderContext, t3dDestroyWorld, t3dEnableAutoMipMapping, t3dEnumDevices, t3dFlushWorld, t3dFPSEnable, t3dFreeMemory, t3dFreeReferenceList, t3dGetCameraRenderBufferHeight, t3dGetCameraRenderBufferWidth, t3dGetCameraYon, t3dGetCPUName, t3dGetCPUSpeed, t3dGetRegionNumberFromWorldAndXYZ, t3dGetWorldNumRegions, t3dInitializeDevice, t3dSetCensorship, t3dInitializeLibrary, t3dInitReferenceList, t3dInitSky, t3dOverlayApply, t3dOverlayClear, t3dOverlayClearArea, t3dOverlayLock, t3dOverlayOpen, t3dOverlayUnlock, t3dParseReadWorldWithPalette, t3dReinitializeDevice, t3dReleaseDevice, t3dRenderPartialScene, t3dScreenCapture, t3dSetActorScaleFactor, t3dSetActorSurfacePitchType, t3dSetCameraAssociatedActor, t3dSetCameraRenderWindow, t3dSetColorKey, t3dSetDirectionalLightDynamicSceneInfluenceFlag, t3dSetDirectionalLightStaticSceneInfluenceFlag, t3dSetGammaLevel, t3dSetHierarchicalSpriteUserFrameControl, t3dSetPCloudDensityMultiplier, t3dSetPCloudDensityMultiplierAndRecalc, t3dSetPointLightRadiusOfInfluence, t3dSetRenderContextMMXEnabled, t3dSetRenderContextRGBModel, t3dSetRenderContextTransparentPen, t3dSetRenderContextZBuffering, t3dSetSky, t3dSetWorldKeepTexturePalettes, t3dSetWorldTime, t3dSwitchMode, t3dTranslateZonesToRegionEnvironmentFlags, t3dUndefineParticleCloud, t3dSetDebugRenderFlags, t3dSaveCachedWorld, t3dLoadCachedWorld, t3dWorldLoadOptimization, t3dGetModeCount, t3dGetModeInfo, t3dSetMode, t3dInitFontManager, t3dDestroyFontManager, t3dSetCurrentLanguage, t3dDeferCachedTextW, t3dGetCachedTextExtentW, t3dGetCachedFontWidth, t3dGetCachedFontName, t3dGetCachedFontHeight, t3dGetCachedFontKerning, t3dCachedFontFillIndexArray, t3dParticleSystemCreate, t3dParticleSystemDestroy, t3dParticleSystemAddEmitterDef, t3dParticleSystemCondenseEmitterDef, t3dParticleSystemAppendEmitterDefDataFile, t3dParticleSystemSaveEmitterDefDataFile, t3dParticleSystemReleaseTexture, t3dParticleSystemReplaceEmitterBinding, t3dParticleSystemDestroyEmitter, t3dParticleSystemDestroyBoundEmitters, t3dParticleSystemEmitterDefCount, t3dParticleSystemSetNearClipPlane, t3dShareBMInfo, t3dUnshareBMInfo
extern int g_0x007f97d8;
extern int g_0x007f97fc;
extern "C" int g_0x007f9804;
extern "C" int g_0x007f9808;
extern "C" int g_0x007f980c;
extern "C" int g_0x007f9814;
extern "C" int g_0x007f981c;
extern "C" int g_0x007f9828;
extern "C" int g_0x007f982c;
extern int g_0x007f9840;
extern "C" int g_0x007f9854;
extern "C" int g_0x007f9858;
extern "C" int g_0x007f9860; // C, decided for this address
extern "C" int _imp__g_0x007f9864;  // C name of __imp__g_0x007f9864, the symbol the dllimport files use
extern "C" int g_0x007f986c;
extern "C" int g_0x007f9878;
extern "C" int g_0x007f987c;
extern "C" int g_0x007f9884;
extern "C" int g_0x007f9888;
extern "C" int g_0x007f988c;
extern "C" int g_0x007f9894;
extern int g_0x007f9898;
extern "C" int g_0x007f989c;
extern "C" int g_0x007f98a4;
extern int g_0x007f98b0;
extern "C" int g_0x007f98bc;
extern "C" int g_0x007f98c0;
extern "C" int g_0x007f98c4;
extern "C" int g_0x007f98c8;
extern "C" int g_0x007f98d0;
extern "C" int g_0x007f98e4;
extern "C" int g_0x007f98e8;
extern int g_0x007f98f0; // best guess: EQGfx_Dx8_t3dDeferRect
extern int g_0x007f98f8;
extern int g_0x007f98fc; // best guess: EQGfx_Dx8_t3dDeferLineC
extern int g_0x007f9900;
extern "C" int g_0x007f9904;
extern "C" int g_0x007f9908;
extern "C" int g_0x007f990c;
extern int g_0x007f9914;
extern int g_0x007f9920;
extern int g_0x007f9924;
extern "C" int g_0x007f9928;
extern "C" int g_0x007f992c;
extern "C" int g_0x007f9930;
extern "C" int g_0x007f9938;
extern int g_0x007f993c;
extern int g_0x007f9940;
extern "C" int _imp__g_0x007f9944;  // best guess: null_00000000h_007f9944 (C name of __imp__g_0x007f9944, the symbol the dllimport files use)
extern int g_0x007f9948;
extern "C" int g_0x007f994c;
extern "C" int g_0x007f9954;
extern "C" int g_0x007f9960;
extern "C" int g_0x007f9980;
extern "C" int g_0x007f9984;
extern "C" int g_0x007f9988;
extern int g_0x007f99a4;
extern "C" int g_0x007f99ac;
extern int g_0x007f99d8;
extern int g_0x007f99dc;
extern "C" int g_0x007f99f0;
extern "C" int _imp__g_0x007f99f4;  // best guess: null_00000000h_007f99f4 (C name of __imp__g_0x007f99f4, the symbol the dllimport files use)
extern "C" int _imp__g_0x007f99f8;  // best guess: null_00000000h_007f99f8 (C name of __imp__g_0x007f99f8, the symbol the dllimport files use)
extern "C" int g_0x007f9a14;
extern "C" int g_0x007f9a28;
extern "C" int g_0x007f9a30;
extern "C" int g_0x007f9a3c;
extern "C" int _imp__g_0x007f9a48;  // C name of __imp__g_0x007f9a48, the symbol the dllimport files use
extern "C" int g_0x007f9a4c; // best guess: null_00000000h_007f9a4c
extern "C" int g_0x007f9a5c;
extern "C" int g_0x007f9a64;
extern "C" int g_0x007f9a68;
extern "C" int g_0x007f9a6c; // best guess: pMemInitFunction
extern int g_0x007f9a84;
extern "C" int g_0x007f9a94;
extern int g_0x007f9a9c;
extern "C" int g_0x007f9ab0;
extern "C" int g_0x007f9ab8;
extern "C" int g_0x007f9ad0;
extern "C" int g_0x007f9ad8;
extern int g_0x007f9adc;
extern "C" int g_0x007f9b24;
extern "C" int g_0x007f9b2c;
extern "C" int g_0x007f9b34;
extern int g_0x007f9b3c;
extern "C" int g_0x007f9b44;
extern "C" int g_0x007f9b48;
extern int g_0x007f9b4c;
extern "C" int g_0x007f9b50;
extern "C" int g_0x007f9b58;
extern "C" int g_0x007f9b5c;
extern "C" int g_0x007f9b60;
extern "C" int g_0x007f9b64;
extern "C" int g_0x007f9b68;
extern "C" int g_0x007f9b6c;
extern "C" int g_0x007f9b70;
extern "C" int g_0x007f9b74;
extern "C" int g_0x007f9b78;
extern int g_0x007f9b7c;
extern "C" int g_0x007f9b80;
extern "C" int g_0x007f9b84;
extern "C" int g_0x007f9b88;
extern "C" int g_0x007f9b8c;
extern "C" int g_0x007f9b90;
extern "C" int _imp__g_0x007f9b98;  // best guess: null_00000000h_007f9b98 (C name of __imp__g_0x007f9b98, the symbol the dllimport files use)
extern "C" int g_0x007f9b9c;
extern "C" int g_0x007f9ba4;
extern "C" int g_0x007f9bac;
extern "C" int g_0x007f9bb4;
extern int g_0x007f9bb8;
extern "C" int g_0x007f9bbc;
extern int g_0x007f9bc4;
extern "C" int g_0x007f9bcc;
extern int g_0x007f9bd0;
extern "C" int g_0x007f9bec;
extern "C" int g_0x007f9bf4;
extern "C" int g_0x007f9bf8;
extern "C" int g_0x007f9bfc;
extern "C" int g_0x007f9c00;
extern "C" int g_0x007f9c08;
extern "C" int g_0x007f9c0c;
extern int g_0x007f9c10;
extern int g_0x007f9c1c;
extern int g_0x007f9c20;
extern int g_0x007f9c24;
extern int g_0x007f9c28;
extern int g_0x007f9c2c;
extern "C" int g_0x007f9c34;
extern int g_0x007f9c38;
extern int g_0x007f9c3c;
extern "C" int g_0x007f9c40;
extern int g_0x007f9c44;
extern "C" int g_0x007f97dc;
extern "C" int _imp__g_0x007f97e0;  // C name of __imp__g_0x007f97e0, the symbol the dllimport files use
extern "C" int g_0x007f97e4;
extern "C" int g_0x007f97e8;
extern "C" int g_0x007f97ec;
extern "C" int _imp__g_0x007f97f8;  // C name of __imp__g_0x007f97f8, the symbol the dllimport files use
extern "C" int g_0x007f9800;
extern "C" int g_0x007f9810;
extern "C" int g_0x007f9818;
extern "C" int g_0x007f9820;
extern "C" int _imp__g_0x007f9824;  // C name of __imp__g_0x007f9824, the symbol the dllimport files use
extern "C" int g_0x007f9830;
extern "C" int _imp__g_0x007f9834;  // C name of __imp__g_0x007f9834, the symbol the dllimport files use
extern "C" int g_0x007f9838;
extern "C" int _imp__g_0x007f983c;  // C name of __imp__g_0x007f983c, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9844;  // C name of __imp__g_0x007f9844, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9848;  // C name of __imp__g_0x007f9848, the symbol the dllimport files use
extern "C" int _imp__g_0x007f984c;  // C name of __imp__g_0x007f984c, the symbol the dllimport files use
extern "C" int g_0x007f9850;
extern "C" int g_0x007f985c;
extern "C" int g_0x007f9868;
extern "C" int g_0x007f9870;
extern "C" int g_0x007f9874;
extern "C" int g_0x007f9880;
extern "C" int g_0x007f9890;
extern "C" int g_0x007f98a0;
extern "C" int g_0x007f98b8;
extern "C" int _imp__g_0x007f98cc;  // C name of __imp__g_0x007f98cc, the symbol the dllimport files use
extern "C" int g_0x007f98d4;
extern "C" int g_0x007f98d8;
extern "C" int g_0x007f98dc;
extern "C" int g_0x007f98e0;
extern "C" int _imp__g_0x007f98ec;  // C name of __imp__g_0x007f98ec, the symbol the dllimport files use
extern "C" int _imp__g_0x007f98f4;  // C name of __imp__g_0x007f98f4, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9910;  // C name of __imp__g_0x007f9910, the symbol the dllimport files use
extern "C" int g_0x007f9918;
extern "C" int _imp__g_0x007f9934;  // C name of __imp__g_0x007f9934, the symbol the dllimport files use
extern "C" int g_0x007f9950;
extern "C" int g_0x007f9958;
extern "C" int _imp__g_0x007f995c;  // C name of __imp__g_0x007f995c, the symbol the dllimport files use
extern "C" int g_0x007f9964;
extern "C" int g_0x007f9968;
extern "C" int g_0x007f996c;
extern "C" int g_0x007f9970;
extern "C" int g_0x007f9978;
extern "C" int g_0x007f997c;
extern "C" int g_0x007f998c;
extern "C" int g_0x007f9998;
extern "C" int g_0x007f999c;
extern "C" int g_0x007f99a0;
extern "C" int g_0x007f99a8;
extern "C" int g_0x007f99b4;
extern "C" int g_0x007f99b8;
extern "C" int g_0x007f99bc;
extern "C" int g_0x007f99c0;
extern "C" int g_0x007f99c4;
extern "C" int g_0x007f99cc;
extern "C" int g_0x007f99d4;
extern "C" int g_0x007f99e0;
extern "C" int g_0x007f99e4;
extern "C" int g_0x007f99e8;
extern "C" int g_0x007f99ec;
extern "C" int _imp__g_0x007f99fc;  // C name of __imp__g_0x007f99fc, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9a00;  // C name of __imp__g_0x007f9a00, the symbol the dllimport files use
extern "C" int g_0x007f9a04;
extern "C" int _imp__g_0x007f9a08;  // C name of __imp__g_0x007f9a08, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9a0c;  // C name of __imp__g_0x007f9a0c, the symbol the dllimport files use
extern "C" int g_0x007f9a10;
extern "C" int g_0x007f9a18;
extern "C" int g_0x007f9a1c;
extern "C" int _imp__g_0x007f9a20;  // C name of __imp__g_0x007f9a20, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9a24;  // C name of __imp__g_0x007f9a24, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9a40;  // C name of __imp__g_0x007f9a40, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9a44;  // C name of __imp__g_0x007f9a44, the symbol the dllimport files use
extern "C" int g_0x007f9a50;
extern "C" int g_0x007f9a54;
extern "C" int g_0x007f9a58;
extern "C" int g_0x007f9a60;
extern "C" int g_0x007f9a70;
extern "C" int g_0x007f9a74;
extern "C" int g_0x007f9a78;
extern "C" int g_0x007f9a7c;
extern "C" int g_0x007f9a80;
extern "C" int g_0x007f9a88;
extern "C" int g_0x007f9a8c;
extern "C" int g_0x007f9aa0;
extern "C" int g_0x007f9aa8;
extern "C" int g_0x007f9aac;
extern "C" int g_0x007f9ab4;
extern "C" int _imp__g_0x007f9abc;  // C name of __imp__g_0x007f9abc, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9ac0;  // C name of __imp__g_0x007f9ac0, the symbol the dllimport files use
extern "C" int g_0x007f9ac8;
extern "C" int _imp__g_0x007f9acc;  // C name of __imp__g_0x007f9acc, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9ae4;  // C name of __imp__g_0x007f9ae4, the symbol the dllimport files use
extern "C" int g_0x007f9ae8;
extern "C" int g_0x007f9aec;
extern "C" int g_0x007f9af0;
extern "C" int _imp__g_0x007f9af4;  // C name of __imp__g_0x007f9af4, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9af8;  // C name of __imp__g_0x007f9af8, the symbol the dllimport files use
extern "C" int g_0x007f9afc;
extern "C" int g_0x007f9b00;
extern "C" int g_0x007f9b04;
extern "C" int g_0x007f9b08;
extern "C" int g_0x007f9b0c;
extern "C" int g_0x007f9b10;
extern "C" int g_0x007f9b14;
extern "C" int g_0x007f9b18;
extern "C" int _imp__g_0x007f9b1c;  // C name of __imp__g_0x007f9b1c, the symbol the dllimport files use
extern "C" int g_0x007f9b20;
extern "C" int g_0x007f9b28;
extern "C" int g_0x007f9b30;
extern "C" int g_0x007f9b38;
extern "C" int _imp__g_0x007f9b40;  // C name of __imp__g_0x007f9b40, the symbol the dllimport files use
extern "C" int g_0x007f9b54;
extern "C" int g_0x007f9b94;
extern "C" int g_0x007f9ba0;
extern "C" int _imp__g_0x007f9ba8;  // C name of __imp__g_0x007f9ba8, the symbol the dllimport files use
extern "C" int g_0x007f9bb0;
extern "C" int _imp__g_0x007f9bc0;  // C name of __imp__g_0x007f9bc0, the symbol the dllimport files use
extern "C" int g_0x007f9bd4;
extern "C" int g_0x007f9bd8;
extern "C" int g_0x007f9bdc;
extern "C" int g_0x007f9be0;
extern "C" int g_0x007f9be4;
extern "C" int g_0x007f9be8;
extern "C" int g_0x007f9bf0;
extern "C" int g_0x007f9c14;
extern "C" int g_0x007f9c18;
extern "C" int _imp__g_0x007f9c30;  // C name of __imp__g_0x007f9c30, the symbol the dllimport files use
extern "C" int _imp__g_0x007f9c48;  // C name of __imp__g_0x007f9c48, the symbol the dllimport files use
extern "C" int g_0x007f9c4c;
// 0x005493e8 Init_EQGfx_Dx8_turnoff
// strcpy + 288 global zero-stores

extern "C" int g_0x007f95d0;

extern "C" int g_0x007f97f0;
extern "C" int g_0x007f97f4;
extern "C" int g_0x007f98a8;
extern "C" int g_0x007f98ac;
extern "C" int g_0x007f98b4;
extern "C" int _imp__g_0x007f991c;  // C name of __imp__g_0x007f991c, the symbol the dllimport files use
extern "C" int g_0x007f9974;
extern "C" int g_0x007f9990;
extern "C" int g_0x007f9994;
extern "C" int g_0x007f99b0;
extern "C" int g_0x007f99c8;
extern "C" int g_0x007f99d0;
extern "C" int _imp__g_0x007f9a2c;  // C name of __imp__g_0x007f9a2c, the symbol the dllimport files use
extern "C" int g_0x007f9a34;
extern "C" int g_0x007f9a38;
extern "C" int g_0x007f9a90;
extern "C" int g_0x007f9a98;
extern "C" int g_0x007f9aa4;
extern "C" int _imp__g_0x007f9ac4;  // C name of __imp__g_0x007f9ac4, the symbol the dllimport files use
extern "C" int g_0x007f9ad4;
extern "C" int g_0x007f9ae0;
extern "C" int g_0x007f9bc8;
extern "C" int g_0x007f9c04;
extern "C" int g_0x007f97d0;

void Init_EQGfx_Dx8_turnoff() {   // 0x005493e8
    strcpy((char*)&g_0x007f95d0, "~*RPE");  // 0x005c63c0; 0x00613e8c
    _imp__GetDataAddresses = 0;   // 0x007f97d4
    GetDetailPaletteInfo = 0;   // 0x007f97d8
    t3dComputeActorDefinitionBoundingRadius = 0;   // 0x007f97dc
    _imp__t3dDefineParticleCloud = 0;   // 0x007f97e0
    GetCpuSpeed2 = 0;   // 0x007f97e4
    GetCpuSpeed3 = 0;   // 0x007f97e8
    s3dAttachSkinToHierarchicalSprite = 0;   // 0x007f97ec
    s3dCollideActorWithWorld = 0;   // 0x007f97f0
    s3dCollideActorWithWorldAlongUnitDirection = 0;   // 0x007f97f4
    _imp__s3dCollideSphereWithWorld = 0;   // 0x007f97f8
    s3dCollideRaySegmentWithWorld = 0;   // 0x007f97fc
    s3dCreateDMSprite = 0;   // 0x007f9800
    s3dCreateFontTexture = 0;   // 0x007f9804
    s3dCreateStringSprite = 0;   // 0x007f9808
    s3dDestroyDMSprite = 0;   // 0x007f980c
    s3dDestroyFontTexture = 0;   // 0x007f9810
    s3dDestroyStringSprite = 0;   // 0x007f9814
    s3dDetachSkinFromHierarchicalSprite = 0;   // 0x007f9818
    s3dDisableActorDupRemoval = 0;   // 0x007f981c
    s3dDuplicateDMSprite = 0;   // 0x007f9820
    _imp__s3dDuplicateMaterialPalette = 0;   // 0x007f9824
    s3dEnableActorDupRemoval = 0;   // 0x007f9828
    s3dGetActorScaledAmbient = 0;   // 0x007f982c
    s3dGetDMSpriteDefinition = 0;   // 0x007f9830
    _imp__s3dGetDMSpriteMaterialPalette = 0;   // 0x007f9834
    s3dGetMaterialPaletteEntry = 0;   // 0x007f9838
    _imp__s3dGetNumMaterialPaletteEntries = 0;   // 0x007f983c
    s3dGetNumObsoleteObjects = 0;   // 0x007f9840
    _imp__s3dGetNumSkinsAttachedToHierarchicalSprite = 0;   // 0x007f9844
    _imp__s3dGetSkinAttachedToHierarchicalSprite = 0;   // 0x007f9848
    _imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex = 0;   // 0x007f984c
    s3dGetWorldVisibleActorList = 0;   // 0x007f9850
    s3dParsePatchLighting = 0;   // 0x007f9854
    s3dPickObjectOnScreen = 0;   // 0x007f9858
    s3dRaySegmentHitsWorldSolid = 0;   // 0x007f985c
    s3dSetCameraActorYon = 0;   // 0x007f9860
    _imp__s3dSetDMSpriteConstantAmbient = 0;   // 0x007f9864
    s3dSetDMSpriteMaterialPalette = 0;   // 0x007f9868
    s3dSetDynamicLOD = 0;   // 0x007f986c
    s3dSetMaterialPaletteEntry = 0;   // 0x007f9870
    s3dSetMaterialPaletteEntryTint = 0;   // 0x007f9874
    s3dSetPrecalcLighting = 0;   // 0x007f9878
    s3dSetStringSpriteMaxScaleFactor = 0;   // 0x007f987c
    s3dSetStringSpriteTint = 0;   // 0x007f9880
    s3dSetStringSpriteYonClip = 0;   // 0x007f9884
    s3dSetWorldSpecialAmbient = 0;   // 0x007f9888
    t3dAddDirectionalLightToRegion = 0;   // 0x007f988c
    t3dAngleArcTangentFloat = 0;   // 0x007f9890
    t3dBindParticleCloudSpawn = 0;   // 0x007f9894
    t3dBindPointLightToDMSprite = 0;   // 0x007f9898
    t3dCalculateAccurateCoefficientsFromHeadingPitchRoll = 0;   // 0x007f989c
    t3dChangeDeviceResolution = 0;   // 0x007f98a0
    t3dCleanUpLibrary = 0;   // 0x007f98a4
    t3dClearDisplayBuffers = 0;   // 0x007f98a8
    t3dClearRenderToBlack = 0;   // 0x007f98ac
    t3dCreate3DSprite = 0;   // 0x007f98b0
    t3dCreateActorEx = 0;   // 0x007f98b4
    t3dCreateCamera = 0;   // 0x007f98b8
    t3dCreateDirectionalLight = 0;   // 0x007f98bc
    t3dCreateHierarchicalSprite = 0;   // 0x007f98c0
    t3dCreateLight = 0;   // 0x007f98c4
    t3dCreatePalette = 0;   // 0x007f98c8
    _imp__t3dCreateParticleCloud = 0;   // 0x007f98cc
    t3dCreatePointLightEx = 0;   // 0x007f98d0
    t3dCreateRenderContext = 0;   // 0x007f98d4
    t3dCreateSphere = 0;   // 0x007f98d8
    t3dCreateWorld = 0;   // 0x007f98dc
    t3dDagFadeToNewTrack = 0;   // 0x007f98e0
    t3dDagHasPendingTrack = 0;   // 0x007f98e4
    _imp__t3dCreateFont = 0;   // 0x007f9910
    t3dGetCharWidths = 0;   // 0x007f9914
    t3dDestroyFont = 0;   // 0x007f9918
    _imp__t3dDeferTextA = 0;   // 0x007f991c
    t3dDeferTextW = 0;   // 0x007f9920
    t3dDeferTextOnOverlayW = 0;   // 0x007f9924
    t3dDeferRectC = 0;   // 0x007f9900
    t3dDeferQuadC = 0;   // 0x007f9904
    t3dDeferQuadTexC = 0;   // 0x007f9908
    t3dDeferLineC = 0;   // 0x007f98fc
    t3dDeferRect = 0;   // 0x007f98f0
    _imp__t3dDeferQuad = 0;   // 0x007f98f4
    t3dDeferQuadTex = 0;   // 0x007f98f8
    _imp__t3dDeferLine = 0;   // 0x007f98ec
    t3dDefer2DQuad = 0;   // 0x007f98e8
    t3dClearDeferred2DItems = 0;   // 0x007f990c
    t3dSetRadialFloraObjectList = 0;   // 0x007f9928
    t3dSetRadialFloraCenter = 0;   // 0x007f992c
    t3dSetRadialFloraRadius = 0;   // 0x007f9930
    _imp__t3dDefineAI = 0;   // 0x007f9934
    t3dDefineBMInfo = 0;   // 0x007f9938
    _imp__t3dDefineLight = 0;   // 0x007f9944
    t3dDestroy3DSprite = 0;   // 0x007f9948
    t3dDestroyActor = 0;   // 0x007f994c
    t3dDestroyCamera = 0;   // 0x007f9950
    t3dDestroyHierarchicalSprite = 0;   // 0x007f9954
    t3dDestroyPalette = 0;   // 0x007f9958
    _imp__t3dDestroyParticleCloud = 0;   // 0x007f995c
    t3dDestroyPointLight = 0;   // 0x007f9960
    t3dDestroyRenderContext = 0;   // 0x007f9964
    t3dDestroySphere = 0;   // 0x007f9968
    t3dDestroyVolume = 0;   // 0x007f996c
    t3dDestroyWorld = 0;   // 0x007f9970
    t3dDeviceSupportsResolution = 0;   // 0x007f9974
    t3dDuplicateHierarchicalSprite = 0;   // 0x007f9978
    t3dEnableAutoMipMapping = 0;   // 0x007f997c
    t3dEnumDevices = 0;   // 0x007f9980
    t3dFastFileFinish = 0;   // 0x007f9984
    t3dFastFileInit = 0;   // 0x007f9988
    t3dFloatCosine = 0;   // 0x007f998c
    t3dFloatFastCosine = 0;   // 0x007f9990
    t3dFloatFastSine = 0;   // 0x007f9994
    t3dFloatSine = 0;   // 0x007f9998
    t3dFloatSqrt = 0;   // 0x007f999c
    t3dFlushWorld = 0;   // 0x007f99a0
    t3dFPSEnable = 0;   // 0x007f99a4
    t3dFreeMemory = 0;   // 0x007f99a8
    t3dFreeReferenceList = 0;   // 0x007f99ac
    t3dGetActorCollisionVolume = 0;   // 0x007f99b0
    t3dGetActorCollisionVolumeType = 0;   // 0x007f99b4
    t3dGetActorDefinition = 0;   // 0x007f99b8
    t3dGetActorDefinitionDefaultInstance = 0;   // 0x007f99bc
    t3dGetActorDefinitionNumActions = 0;   // 0x007f99c0
    t3dGetActorDefinitionNumLevelsOfDetail = 0;   // 0x007f99c4
    t3dGetActorLocation = 0;   // 0x007f99c8
    t3dGetActorSprite = 0;   // 0x007f99cc
    t3dGetActorUserData = 0;   // 0x007f99d0
    t3dGetCameraLocation = 0;   // 0x007f99d4
    t3dGetCameraRenderBufferHeight = 0;   // 0x007f99d8
    t3dGetCameraRenderBufferWidth = 0;   // 0x007f99dc
    t3dGetCameraYon = 0;   // 0x007f99e0
    t3dGetCPUName = 0;   // 0x007f99e4
    t3dGetCPUSpeed = 0;   // 0x007f99e8
    t3dGetCurrentDagFrameTransform = 0;   // 0x007f99ec
    t3dGetCurrentDagObjectToWorldTransform = 0;   // 0x007f99f0
    _imp__t3dGetDagNumCycles = 0;   // 0x007f99f4
    _imp__t3dGetDagPendingNumCycles = 0;   // 0x007f99f8
    _imp__t3dGetDagSprite = 0;   // 0x007f99fc
    _imp__t3dGetDagTrack = 0;   // 0x007f9a00
    t3dGetHierarchicalSpriteCollisionVolume = 0;   // 0x007f9a04
    _imp__t3dGetHierarchicalSpriteDagByIndex = 0;   // 0x007f9a08
    _imp__t3dGetHierarchicalSpriteDagByName = 0;   // 0x007f9a0c
    t3dGetHierarchicalSpriteDefinition = 0;   // 0x007f9a10
    t3dGetHierarchicalSpriteDefinitionBoundingRadius = 0;   // 0x007f9a14
    t3dGetHierarchicalSpriteDefinitionDefaultInstance = 0;   // 0x007f9a18
    t3dGetHierarchicalSpriteDefinitionNumDags = 0;   // 0x007f9a1c
    _imp__t3dGetObjectTag = 0;   // 0x007f9a20
    _imp__t3dGetPointerFromDictionary = 0;   // 0x007f9a24
    t3dGetPointLightXYZ = 0;   // 0x007f9a28
    _imp__t3dGetRegionFromWorldAndXYZ = 0;   // 0x007f9a2c
    t3dGetRegionNumberFromWorldAndXYZ = 0;   // 0x007f9a30
    t3dGetScaledActorBoundingRadius = 0;   // 0x007f9a34
    t3dGetSphereRadius = 0;   // 0x007f9a38
    t3dGetTrackDefaultUpdateInterval = 0;   // 0x007f9a3c
    _imp__t3dGetTrackDefinition = 0;   // 0x007f9a40
    _imp__t3dGetTrackDefinitionTransformation = 0;   // 0x007f9a44
    _imp__t3dGetTrackNumFrames = 0;   // 0x007f9a48
    t3dGetWorldNumRegions = 0;   // 0x007f9a4c
    t3dGetWorldTime = 0;   // 0x007f9a50
    t3dGetZonesContainingWorldXYZPosition = 0;   // 0x007f9a54
    t3dGetZoneUserData = 0;   // 0x007f9a58
    t3dHierarchicalSpriteUpdateAllTransformations = 0;   // 0x007f9a5c
    t3dInitializeDevice = 0;   // 0x007f9a60
    t3dSetCensorship = 0;   // 0x007f9a64
    t3dInitializeLibrary = 0;   // 0x007f9a68
    t3dInitReferenceList = 0;   // 0x007f9a6c
    t3dInitSky = 0;   // 0x007f9a70
    t3dIsActorInvisible = 0;   // 0x007f9a74
    t3dIsHierarchicalSpriteValid = 0;   // 0x007f9a78
    t3dOverlayApply = 0;   // 0x007f9a7c
    t3dOverlayClear = 0;   // 0x007f9a80
    t3dOverlayClearArea = 0;   // 0x007f9a84
    t3dOverlayCreate = 0;   // 0x007f9a88
    t3dOverlayDestroy = 0;   // 0x007f9a8c
    t3dOverlayLock = 0;   // 0x007f9a90
    t3dOverlayOpen = 0;   // 0x007f9a94
    t3dOverlayUnlock = 0;   // 0x007f9a98
    t3dParseReadWorldWithPalette = 0;   // 0x007f9a9c
    t3dReinitializeDevice = 0;   // 0x007f9aa0
    t3dReleaseDevice = 0;   // 0x007f9aa4
    t3dRenderPartialScene = 0;   // 0x007f9aa8
    t3dRestartDagFromThisTime = 0;   // 0x007f9aac
    t3dScreenCapture = 0;   // 0x007f9ab0
    t3dSet2DSpriteCurrentFrame = 0;   // 0x007f9ab4
    t3dSetActorBoundingRadius = 0;   // 0x007f9ab8
    _imp__t3dSetActorCollisionVolume = 0;   // 0x007f9abc
    _imp__t3dSetActorInvisible = 0;   // 0x007f9ac0
    _imp__t3dSetActorLocation = 0;   // 0x007f9ac4
    t3dSetActorScaleFactor = 0;   // 0x007f9ac8
    _imp__t3dSetActorSprite = 0;   // 0x007f9acc
    t3dSetActorSurfacePitchType = 0;   // 0x007f9ad0
    t3dSetActorUserData = 0;   // 0x007f9ad4
    t3dSetBlitSpriteTint = 0;   // 0x007f9ad8
    t3dSetCameraAssociatedActor = 0;   // 0x007f9adc
    t3dSetCameraLens = 0;   // 0x007f9ae0
    _imp__t3dSetCameraLocation = 0;   // 0x007f9ae4
    t3dSetCameraRenderWindow = 0;   // 0x007f9ae8
    t3dSetColorKey = 0;   // 0x007f9aec
    t3dSetCurrentDagFrameTransformation = 0;   // 0x007f9af0
    _imp__t3dSetDagInterpolate = 0;   // 0x007f9af4
    _imp__t3dSetDagOneCycle = 0;   // 0x007f9af8
    t3dSetDagPendingInterpolate = 0;   // 0x007f9afc
    t3dSetDagPendingOneCycle = 0;   // 0x007f9b00
    t3dSetDagPendingReverse = 0;   // 0x007f9b04
    t3dSetDagPendingSpeed = 0;   // 0x007f9b08
    t3dSetDagReverse = 0;   // 0x007f9b0c
    t3dSetDagSpeed = 0;   // 0x007f9b10
    t3dGetDagDynamic = 0;   // 0x007f9b18
    _imp__t3dSetDagDynamic = 0;   // 0x007f9b1c
    t3dSetDagSprite = 0;   // 0x007f9b14
    t3dSetDagTrack = 0;   // 0x007f9b20
    t3dSetDirectionalLightDynamicSceneInfluenceFlag = 0;   // 0x007f9b24
    t3dSetDirectionalLightNormal = 0;   // 0x007f9b28
    t3dSetDirectionalLightStaticSceneInfluenceFlag = 0;   // 0x007f9b2c
    t3dSetFog = 0;   // 0x007f9b30
    t3dSetGammaLevel = 0;   // 0x007f9b34
    t3dSetHierarchicalSpriteDefinitionBoundingRadius = 0;   // 0x007f9b38
    t3dSetHierarchicalSpriteUserFrameControl = 0;   // 0x007f9b3c
    _imp__t3dSetLightDefinitionColorIntensityList = 0;   // 0x007f9b40
    t3dSetPCloudBlitsprite = 0;   // 0x007f9b44
    t3dSetPCloudColor = 0;   // 0x007f9b48
    t3dSetPCloudDensityMultiplier = 0;   // 0x007f9b4c
    t3dSetPCloudDensityMultiplierAndRecalc = 0;   // 0x007f9b50
    t3dSetPCloudDuration = 0;   // 0x007f9b54
    t3dSetPCloudGravity = 0;   // 0x007f9b58
    t3dSetPCloudSpawnAngle = 0;   // 0x007f9b5c
    t3dSetPCloudSpawnLifespan = 0;   // 0x007f9b60
    t3dSetPCloudSpawnNormal = 0;   // 0x007f9b64
    t3dSetPCloudSpawnRadius = 0;   // 0x007f9b68
    t3dSetPCloudSpawnRate = 0;   // 0x007f9b6c
    t3dSetPCloudSpawnScale = 0;   // 0x007f9b70
    t3dSetPCloudSpawnVelocity = 0;   // 0x007f9b74
    t3dSetPointLightDynamicSceneInfluenceFlag = 0;   // 0x007f9b78
    t3dSetPointLightRadiusOfInfluence = 0;   // 0x007f9b7c
    t3dSetPointLightStaticSceneInfluenceFlag = 0;   // 0x007f9b80
    t3dSetPointLightXYZ = 0;   // 0x007f9b84
    t3dSetRainColor = 0;   // 0x007f9b88
    t3dSetRenderContextMMXEnabled = 0;   // 0x007f9b8c
    t3dSetRenderContextRGBModel = 0;   // 0x007f9b90
    t3dSetRenderContextTransparentPen = 0;   // 0x007f9b94
    _imp__t3dSetRenderContextUserDefinedRenderMethod = 0;   // 0x007f9b98
    t3dSetRenderContextZBuffering = 0;   // 0x007f9b9c
    t3dSetSky = 0;   // 0x007f9ba0
    t3dSetSkyDualLayer = 0;   // 0x007f9ba4
    _imp__t3dSetTrackDefinitionTransformation = 0;   // 0x007f9ba8
    t3dSetWorldKeepTexturePalettes = 0;   // 0x007f9bac
    t3dSetWorldTime = 0;   // 0x007f9bb0
    t3dStopPCloudAndAutoDestroy = 0;   // 0x007f9bb4
    t3dSwitchMode = 0;   // 0x007f9bb8
    t3dTranslateZonesToRegionEnvironmentFlags = 0;   // 0x007f9bbc
    _imp__t3dUndefineBMInfo = 0;   // 0x007f9bc0
    t3dUndefineParticleCloud = 0;   // 0x007f9bc4
    t3dUpdateDisplay = 0;   // 0x007f9bc8
    t3dUpdateTouchedRegions = 0;   // 0x007f9bcc
    t3dSetDebugRenderFlags = 0;   // 0x007f9bd0
    t3dSaveCachedWorld = 0;   // 0x007f9bd4
    t3dLoadCachedWorld = 0;   // 0x007f9bd8
    t3dWorldLoadOptimization = 0;   // 0x007f9bdc
    t3dGetModeCount = 0;   // 0x007f9be0
    t3dGetModeInfo = 0;   // 0x007f9be4
    t3dSetMode = 0;   // 0x007f9be8
    t3dInitFontManager = 0;   // 0x007f9bec
    t3dDestroyFontManager = 0;   // 0x007f9bf0
    t3dSetCurrentLanguage = 0;   // 0x007f9bf4
    t3dDeferCachedTextW = 0;   // 0x007f9bf8
    t3dGetCachedTextExtentW = 0;   // 0x007f9bfc
    t3dGetCachedFontWidth = 0;   // 0x007f9c00
    t3dGetCachedFontName = 0;   // 0x007f9c04
    t3dGetCachedFontHeight = 0;   // 0x007f9c08
    t3dGetCachedFontKerning = 0;   // 0x007f9c0c
    t3dCachedFontFillIndexArray = 0;   // 0x007f9c10
    t3dParticleSystemCreate = 0;   // 0x007f9c14
    t3dParticleSystemDestroy = 0;   // 0x007f9c18
    t3dParticleSystemAddEmitterDef = 0;   // 0x007f9c1c
    t3dParticleSystemCondenseEmitterDef = 0;   // 0x007f9c20
    t3dParticleSystemAppendEmitterDefDataFile = 0;   // 0x007f9c24
    t3dParticleSystemSaveEmitterDefDataFile = 0;   // 0x007f9c28
    t3dParticleSystemReleaseTexture = 0;   // 0x007f9c2c
    _imp__t3dParticleSystemCreateEmitter = 0;   // 0x007f9c30
    t3dParticleSystemReplaceEmitterBinding = 0;   // 0x007f9c34
    t3dParticleSystemDestroyEmitter = 0;   // 0x007f9c38
    t3dParticleSystemDestroyBoundEmitters = 0;   // 0x007f9c3c
    t3dParticleSystemDestroyTaggedEmitters = 0;   // 0x007f9c40
    t3dParticleSystemEmitterDefCount = 0;   // 0x007f9c44
    _imp__t3dParticleSystemEmitterDefData = 0;   // 0x007f9c48
    t3dParticleSystemSetNearClipPlane = 0;   // 0x007f9c4c
    t3dShareBMInfo = 0;   // 0x007f993c
    t3dUnshareBMInfo = 0;   // 0x007f9940
    g_0x007f97d0 = 0;
}
