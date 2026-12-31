#define EQGFX_DX8_NO_DECLARATIONS   // this file writes the slots as raw ints (GetProcAddress results, 0)
#include "EQGfx_Dx8.h"   // t3dGetCameraLocation, s3dGetWorldVisibleActorList, t3dGetActorLocation, t3dFloatFastCosine, t3dFloatFastSine, t3dSetPointLightXYZ, t3dStopPCloudAndAutoDestroy, t3dSetRainColor, t3dUpdateDisplay, s3dSetCameraActorYon, t3dDeviceSupportsResolution, t3dSetCameraLens, t3dClearRenderToBlack, t3dSetFog, t3dSetActorUserData, t3dCreateLight, t3dCreatePointLightEx, t3dSetPointLightStaticSceneInfluenceFlag, t3dSetPointLightDynamicSceneInfluenceFlag, t3dDestroyPointLight, s3dPickObjectOnScreen, t3dIsActorInvisible, t3dGetActorDefinitionDefaultInstance, t3dGetActorSprite, t3dComputeActorDefinitionBoundingRadius, t3dCreateSphere, t3dCreateActorEx, t3dSet2DSpriteCurrentFrame, t3dDestroySphere, t3dSetActorBoundingRadius, t3dUpdateTouchedRegions, t3dDestroyActor, t3dGetActorDefinition, t3dGetActorDefinitionNumActions, t3dGetActorDefinitionNumLevelsOfDetail, t3dGetHierarchicalSpriteDefinition, t3dGetHierarchicalSpriteDefinitionDefaultInstance, t3dGetHierarchicalSpriteCollisionVolume, t3dDuplicateHierarchicalSprite, t3dGetActorCollisionVolumeType, t3dGetActorCollisionVolume, t3dDestroyVolume, s3dDetachSkinFromHierarchicalSprite, s3dDuplicateDMSprite, s3dSetDMSpriteMaterialPalette, s3dAttachSkinToHierarchicalSprite, t3dSetDagSprite, s3dCreateDMSprite, t3dCreateHierarchicalSprite, t3dGetHierarchicalSpriteDefinitionBoundingRadius, t3dSetHierarchicalSpriteDefinitionBoundingRadius, t3dDestroyHierarchicalSprite, s3dDestroyDMSprite, s3dCreateStringSprite, s3dSetStringSpriteMaxScaleFactor, s3dSetStringSpriteYonClip, s3dSetStringSpriteTint, s3dDestroyStringSprite, t3dBindParticleCloudSpawn, t3dSetSkyDualLayer, t3dFloatSine, t3dFloatCosine, t3dSetDirectionalLightNormal, t3dFloatSqrt, t3dSetRadialFloraCenter, t3dSetRadialFloraRadius, t3dSetRadialFloraObjectList, t3dFastFileInit, t3dDefineBMInfo, t3dFastFileFinish, s3dSetPrecalcLighting, s3dGetActorScaledAmbient, s3dSetWorldSpecialAmbient, t3dHierarchicalSpriteUpdateAllTransformations, t3dGetCurrentDagObjectToWorldTransform, t3dSetBlitSpriteTint, t3dGetActorUserData, t3dGetZonesContainingWorldXYZPosition, t3dGetZoneUserData, t3dGetPointLightXYZ, t3dIsHierarchicalSpriteValid, t3dGetHierarchicalSpriteDefinitionNumDags, t3dGetTrackDefaultUpdateInterval, t3dDagHasPendingTrack, t3dSetDagSpeed, t3dSetDagReverse, t3dSetDagPendingSpeed, t3dSetDagPendingReverse, t3dGetWorldTime, t3dDagFadeToNewTrack, t3dSetDagPendingOneCycle, t3dSetDagPendingInterpolate, t3dSetDagTrack, t3dRestartDagFromThisTime, t3dGetDagDynamic, t3dGetCurrentDagFrameTransform, t3dSetCurrentDagFrameTransformation, t3dAngleArcTangentFloat, s3dCollideActorWithWorld, s3dCollideActorWithWorldAlongUnitDirection, t3dGetSphereRadius, t3dGetScaledActorBoundingRadius, t3dParticleSystemDestroyTaggedEmitters, t3dSetPCloudBlitsprite, t3dSetPCloudGravity, t3dSetPCloudSpawnNormal, t3dSetPCloudSpawnRadius, t3dSetPCloudSpawnAngle, t3dSetPCloudSpawnLifespan, t3dSetPCloudSpawnVelocity, t3dSetPCloudSpawnRate, t3dSetPCloudSpawnScale, t3dSetPCloudColor, t3dSetPCloudDuration, t3dClearDisplayBuffers, t3dOverlayCreate, t3dOverlayDestroy, GetDetailPaletteInfo, GetCpuSpeed2, GetCpuSpeed3, s3dCollideRaySegmentWithWorld, s3dCreateFontTexture, s3dDestroyFontTexture, s3dDisableActorDupRemoval, s3dEnableActorDupRemoval, s3dGetDMSpriteDefinition, s3dGetMaterialPaletteEntry, s3dGetNumObsoleteObjects, s3dParsePatchLighting, s3dRaySegmentHitsWorldSolid, s3dSetDynamicLOD, s3dSetMaterialPaletteEntry, s3dSetMaterialPaletteEntryTint, t3dAddDirectionalLightToRegion, t3dBindPointLightToDMSprite, t3dCalculateAccurateCoefficientsFromHeadingPitchRoll, t3dChangeDeviceResolution, t3dCleanUpLibrary, t3dCreate3DSprite, t3dCreateCamera, t3dCreateDirectionalLight, t3dCreatePalette, t3dCreateRenderContext, t3dCreateWorld, t3dGetCharWidths, t3dDestroyFont, t3dDeferTextW, t3dDeferTextOnOverlayW, t3dDeferRectC, t3dDeferQuadC, t3dDeferQuadTexC, t3dDeferLineC, t3dDeferRect, t3dDeferQuadTex, t3dDefer2DQuad, t3dClearDeferred2DItems, t3dDestroy3DSprite, t3dDestroyCamera, t3dDestroyPalette, t3dDestroyRenderContext, t3dDestroyWorld, t3dEnableAutoMipMapping, t3dEnumDevices, t3dFlushWorld, t3dFPSEnable, t3dFreeMemory, t3dFreeReferenceList, t3dGetCameraRenderBufferHeight, t3dGetCameraRenderBufferWidth, t3dGetCameraYon, t3dGetCPUName, t3dGetCPUSpeed, t3dGetRegionNumberFromWorldAndXYZ, t3dGetWorldNumRegions, t3dInitializeDevice, t3dSetCensorship, t3dInitializeLibrary, t3dInitReferenceList, t3dInitSky, t3dOverlayApply, t3dOverlayClear, t3dOverlayClearArea, t3dOverlayLock, t3dOverlayOpen, t3dOverlayUnlock, t3dParseReadWorldWithPalette, t3dReinitializeDevice, t3dReleaseDevice, t3dRenderPartialScene, t3dScreenCapture, t3dSetActorScaleFactor, t3dSetActorSurfacePitchType, t3dSetCameraAssociatedActor, t3dSetCameraRenderWindow, t3dSetColorKey, t3dSetDirectionalLightDynamicSceneInfluenceFlag, t3dSetDirectionalLightStaticSceneInfluenceFlag, t3dSetGammaLevel, t3dSetHierarchicalSpriteUserFrameControl, t3dSetPCloudDensityMultiplier, t3dSetPCloudDensityMultiplierAndRecalc, t3dSetPointLightRadiusOfInfluence, t3dSetRenderContextMMXEnabled, t3dSetRenderContextRGBModel, t3dSetRenderContextTransparentPen, t3dSetRenderContextZBuffering, t3dSetSky, t3dSetWorldKeepTexturePalettes, t3dSetWorldTime, t3dSwitchMode, t3dTranslateZonesToRegionEnvironmentFlags, t3dUndefineParticleCloud, t3dSetDebugRenderFlags, t3dSaveCachedWorld, t3dLoadCachedWorld, t3dWorldLoadOptimization, t3dGetModeCount, t3dGetModeInfo, t3dSetMode, t3dInitFontManager, t3dDestroyFontManager, t3dSetCurrentLanguage, t3dDeferCachedTextW, t3dGetCachedTextExtentW, t3dGetCachedFontWidth, t3dGetCachedFontName, t3dGetCachedFontHeight, t3dGetCachedFontKerning, t3dCachedFontFillIndexArray, t3dParticleSystemCreate, t3dParticleSystemDestroy, t3dParticleSystemAddEmitterDef, t3dParticleSystemCondenseEmitterDef, t3dParticleSystemAppendEmitterDefDataFile, t3dParticleSystemSaveEmitterDefDataFile, t3dParticleSystemReleaseTexture, t3dParticleSystemReplaceEmitterBinding, t3dParticleSystemDestroyEmitter, t3dParticleSystemDestroyBoundEmitters, t3dParticleSystemEmitterDefCount, t3dParticleSystemSetNearClipPlane, t3dShareBMInfo, t3dUnshareBMInfo, g_hGfxDLL, GetDataAddresses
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
void Init_EQGfx_Dx8_turnoff();   // definer's C++ declaration; 0x005493e8
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(dllimport) void __cdecl g_0x007f97d4(void*, void*);
extern "C" __declspec(dllimport) int __stdcall LoadLibraryA(char*); // 0x005e3120 LoadLibraryA
extern "C" __declspec(dllimport) int __stdcall GetProcAddress(int, const char*); // 0x005e3124 GetProcAddress
extern "C" __declspec(dllimport) int __stdcall GetLastError(void); // 0x005e314c GetLastError
extern "C" int _imp__g_0x007f97d4;  // C name of __imp__g_0x007f97d4, the symbol the dllimport files use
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
extern "C" int g_0x007f9860;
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
extern int g_0x007f9c50; // best guess: EQ_POINTER_GRAPHICS_DLL
extern "C" int g_0x007f95d0;
extern "C" int g_0x007f97d0;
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

// 0x0054999c Init_EQGfx_Dx8
int __cdecl Init_EQGfx_Dx8(char* dllName) {   // 0x0054999c
    Init_EQGfx_Dx8_turnoff();   // 0x005493e8
    g_hGfxDLL = (int)LoadLibraryA(dllName); // 0x007f9c50; 0x005e3120
    if (g_hGfxDLL) {   // 0x007f9c50
        int (__stdcall *pGP)(int, const char *) = GetProcAddress; // 0x005e3124
        _imp__GetDataAddresses = (int)pGP(g_hGfxDLL, "GetDataAddresses");   // 0x007f97d4; 0x007f9c50; 0x0061a324
        if (!_imp__GetDataAddresses) { fdebug("GFXDLL: Unable to GetProcAddress for GetDataAddresses\n"); return -1; }   // 0x00564b10; 0x007f97d4; 0x0061a2ec
        GetDataAddresses((void*)&g_0x007f97d0, (void*)&g_0x007f95d0);   // 0x007f97d4
        if (g_0x007f97d0 == 0) {
            fdebug("Invalid graphics DLL version %s\n", dllName);   // 0x00564b10; 0x0061a2c8
            return -2;
        }
        fdebug("Loaded %s %s\n", dllName, (void*)&g_0x007f95d0);   // 0x00564b10; 0x0061a2b8
        GetDetailPaletteInfo = pGP(g_hGfxDLL, "GetDetailPaletteInfo");   // 0x007f97d8; 0x007f9c50; 0x0061a2a0
        if (!GetDetailPaletteInfo) { fdebug("GFXDLL: Unable to GetProcAddress for GetDetailPaletteInfo\n"); return -1; }   // 0x00564b10; 0x007f97d8; 0x0061a264
        t3dSetRadialFloraObjectList = pGP(g_hGfxDLL, "t3dSetRadialFloraObjectList");   // 0x007f9928; 0x007f9c50; 0x0061a248
        if (!t3dSetRadialFloraObjectList) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRadialFloraObjectList\n"); return -1; }   // 0x00564b10; 0x007f9928; 0x0061a204
        t3dSetRadialFloraCenter = pGP(g_hGfxDLL, "t3dSetRadialFloraCenter");   // 0x007f992c; 0x007f9c50; 0x0061a1ec
        if (!t3dSetRadialFloraCenter) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRadialFloraCenter\n"); return -1; }   // 0x00564b10; 0x007f992c; 0x0061a1ac
        t3dSetRadialFloraRadius = pGP(g_hGfxDLL, "t3dSetRadialFloraRadius");   // 0x007f9930; 0x007f9c50; 0x0061a194
        if (!t3dSetRadialFloraRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRadialFloraRadius\n"); return -1; }   // 0x00564b10; 0x007f9930; 0x0061a154
        t3dDeferRect = pGP(g_hGfxDLL, "t3dDeferRect");   // 0x007f98f0; 0x007f9c50; 0x0061a144
        if (!t3dDeferRect) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferRect\n"); return -1; }   // 0x00564b10; 0x007f98f0; 0x0061a110
        _imp__t3dDeferQuad = pGP(g_hGfxDLL, "t3dDeferQuad");   // 0x007f98f4; 0x007f9c50; 0x0061a100
        if (!_imp__t3dDeferQuad) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferQuad\n"); return -1; }   // 0x00564b10; 0x007f98f4; 0x0061a0cc
        t3dDeferQuadTex = pGP(g_hGfxDLL, "t3dDeferQuadTex");   // 0x007f98f8; 0x007f9c50; 0x0061a0bc
        if (!t3dDeferQuadTex) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferQuadTex\n"); return -1; }   // 0x00564b10; 0x007f98f8; 0x0061a084
        t3dDeferLineC = pGP(g_hGfxDLL, "t3dDeferLineC");   // 0x007f98fc; 0x007f9c50; 0x0061a074
        if (!t3dDeferLineC) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferLineC\n"); return -1; }   // 0x00564b10; 0x007f98fc; 0x0061a040
        t3dDeferRectC = pGP(g_hGfxDLL, "t3dDeferRectC");   // 0x007f9900; 0x007f9c50; 0x0061a030
        if (!t3dDeferRectC) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferRectC\n"); return -1; }   // 0x00564b10; 0x007f9900; 0x00619ffc
        t3dDeferQuadC = pGP(g_hGfxDLL, "t3dDeferQuadC");   // 0x007f9904; 0x007f9c50; 0x00619fec
        if (!t3dDeferQuadC) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferQuadC\n"); return -1; }   // 0x00564b10; 0x007f9904; 0x00619fb8
        t3dDeferQuadTexC = pGP(g_hGfxDLL, "t3dDeferQuadTexC");   // 0x007f9908; 0x007f9c50; 0x00619fa4
        if (!t3dDeferQuadTexC) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferQuadTexC\n"); return -1; }   // 0x00564b10; 0x007f9908; 0x00619f6c
        t3dClearDeferred2DItems = pGP(g_hGfxDLL, "t3dClearDeferred2DItems");   // 0x007f990c; 0x007f9c50; 0x00619f54
        if (!t3dClearDeferred2DItems) { fdebug("GFXDLL: Unable to GetProcAddress for t3dClearDeferred2DItems\n"); return -1; }   // 0x00564b10; 0x007f990c; 0x00619f14
        _imp__t3dCreateFont = pGP(g_hGfxDLL, "t3dCreateFont");   // 0x007f9910; 0x007f9c50; 0x00619f04
        if (!_imp__t3dCreateFont) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateFont\n"); return -1; }   // 0x00564b10; 0x007f9910; 0x00619ed0
        t3dGetCharWidths = pGP(g_hGfxDLL, "t3dGetCharWidths");   // 0x007f9914; 0x007f9c50; 0x00619ebc
        if (!t3dGetCharWidths) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCharWidths\n"); return -1; }   // 0x00564b10; 0x007f9914; 0x00619e84
        t3dDestroyFont = pGP(g_hGfxDLL, "t3dDestroyFont");   // 0x007f9918; 0x007f9c50; 0x00619e74
        if (!t3dDestroyFont) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyFont\n"); return -1; }   // 0x00564b10; 0x007f9918; 0x00619e3c
        _imp__t3dDeferTextA = pGP(g_hGfxDLL, "t3dDeferTextA");   // 0x007f991c; 0x007f9c50; 0x00619e2c
        if (!_imp__t3dDeferTextA) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferTextA\n"); return -1; }   // 0x00564b10; 0x007f991c; 0x00619df8
        t3dDeferTextW = pGP(g_hGfxDLL, "t3dDeferTextW");   // 0x007f9920; 0x007f9c50; 0x00619de8
        if (!t3dDeferTextW) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferTextW\n"); return -1; }   // 0x00564b10; 0x007f9920; 0x00619db4
        t3dDeferTextOnOverlayW = pGP(g_hGfxDLL, "t3dDeferTextOnOverlayW");   // 0x007f9924; 0x007f9c50; 0x00619d9c
        if (!t3dDeferTextOnOverlayW) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferTextOnOverlayW\n"); return -1; }   // 0x00564b10; 0x007f9924; 0x00619d5c
        t3dSetDebugRenderFlags = pGP(g_hGfxDLL, "t3dSetDebugRenderFlags");   // 0x007f9bd0; 0x007f9c50; 0x00619d44
        if (!t3dSetDebugRenderFlags) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDebugRenderFlags\n"); return -1; }   // 0x00564b10; 0x007f9bd0; 0x00619d04
        t3dSetPCloudDensityMultiplierAndRecalc = pGP(g_hGfxDLL, "t3dSetPCloudDensityMultiplierAndRecalc");   // 0x007f9b50; 0x007f9c50; 0x00619cdc
        if (!t3dSetPCloudDensityMultiplierAndRecalc) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudDensityMultiplierAndRecalc\n"); return -1; }   // 0x00564b10; 0x007f9b50; 0x00619c8c
        t3dSaveCachedWorld = pGP(g_hGfxDLL, "t3dSaveCachedWorld");   // 0x007f9bd4; 0x007f9c50; 0x00619c78
        if (!t3dSaveCachedWorld) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSaveCachedWorld\n"); return -1; }   // 0x00564b10; 0x007f9bd4; 0x00619c3c
        t3dLoadCachedWorld = pGP(g_hGfxDLL, "t3dLoadCachedWorld");   // 0x007f9bd8; 0x007f9c50; 0x00619c28
        if (!t3dLoadCachedWorld) { fdebug("GFXDLL: Unable to GetProcAddress for t3dLoadCachedWorld\n"); return -1; }   // 0x00564b10; 0x007f9bd8; 0x00619bec
        t3dWorldLoadOptimization = pGP(g_hGfxDLL, "t3dWorldLoadOptimization");   // 0x007f9bdc; 0x007f9c50; 0x00619bd0
        if (!t3dWorldLoadOptimization) { fdebug("GFXDLL: Unable to GetProcAddress for t3dWorldLoadOptimization\n"); return -1; }   // 0x00564b10; 0x007f9bdc; 0x00619b90
        t3dGetModeCount = pGP(g_hGfxDLL, "t3dGetModeCount");   // 0x007f9be0; 0x007f9c50; 0x00619b80
        if (!t3dGetModeCount) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetModeCount\n"); return -1; }   // 0x00564b10; 0x007f9be0; 0x00619b48
        t3dGetModeInfo = pGP(g_hGfxDLL, "t3dGetModeInfo");   // 0x007f9be4; 0x007f9c50; 0x00619b38
        if (!t3dGetModeInfo) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetModeInfo\n"); return -1; }   // 0x00564b10; 0x007f9be4; 0x00619b00
        t3dSetMode = pGP(g_hGfxDLL, "t3dSetMode");   // 0x007f9be8; 0x007f9c50; 0x00619af4
        if (!t3dSetMode) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetMode\n"); return -1; }   // 0x00564b10; 0x007f9be8; 0x00619ac0
        t3dInitFontManager = pGP(g_hGfxDLL, "t3dInitFontManager");   // 0x007f9bec; 0x007f9c50; 0x00619aac
        if (!t3dInitFontManager) { fdebug("GFXDLL: Unable to GetProcAddress for t3dInitFontManager\n"); return -1; }   // 0x00564b10; 0x007f9bec; 0x00619a70
        t3dDestroyFontManager = pGP(g_hGfxDLL, "t3dDestroyFontManager");   // 0x007f9bf0; 0x007f9c50; 0x00619a58
        if (!t3dDestroyFontManager) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyFontManager\n"); return -1; }   // 0x00564b10; 0x007f9bf0; 0x00619a1c
        t3dSetCurrentLanguage = pGP(g_hGfxDLL, "t3dSetCurrentLanguage");   // 0x007f9bf4; 0x007f9c50; 0x00619a04
        if (!t3dSetCurrentLanguage) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCurrentLanguage\n"); return -1; }   // 0x00564b10; 0x007f9bf4; 0x006199c8
        t3dDeferCachedTextW = pGP(g_hGfxDLL, "t3dDeferCachedTextW");   // 0x007f9bf8; 0x007f9c50; 0x006199b4
        if (!t3dDeferCachedTextW) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferCachedTextW\n"); return -1; }   // 0x00564b10; 0x007f9bf8; 0x00619978
        t3dGetCachedTextExtentW = pGP(g_hGfxDLL, "t3dGetCachedTextExtentW");   // 0x007f9bfc; 0x007f9c50; 0x00619960
        if (!t3dGetCachedTextExtentW) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCachedTextExtentW\n"); return -1; }   // 0x00564b10; 0x007f9bfc; 0x00619920
        t3dGetCachedFontWidth = pGP(g_hGfxDLL, "t3dGetCachedFontWidth");   // 0x007f9c00; 0x007f9c50; 0x00619908
        if (!t3dGetCachedFontWidth) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCachedFontWidth\n"); return -1; }   // 0x00564b10; 0x007f9c00; 0x006198cc
        t3dGetCachedFontName = pGP(g_hGfxDLL, "t3dGetCachedFontName");   // 0x007f9c04; 0x007f9c50; 0x006198b4
        if (!t3dGetCachedFontName) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCachedFontName\n"); return -1; }   // 0x00564b10; 0x007f9c04; 0x00619878
        t3dGetCachedFontHeight = pGP(g_hGfxDLL, "t3dGetCachedFontHeight");   // 0x007f9c08; 0x007f9c50; 0x00619860
        if (!t3dGetCachedFontHeight) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCachedFontHeight\n"); return -1; }   // 0x00564b10; 0x007f9c08; 0x00619820
        t3dGetCachedFontKerning = pGP(g_hGfxDLL, "t3dGetCachedFontKerning");   // 0x007f9c0c; 0x007f9c50; 0x00619808
        if (!t3dGetCachedFontKerning) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCachedFontKerning\n"); return -1; }   // 0x00564b10; 0x007f9c0c; 0x006197c8
        t3dCachedFontFillIndexArray = pGP(g_hGfxDLL, "t3dCachedFontFillIndexArray");   // 0x007f9c10; 0x007f9c50; 0x006197ac
        if (!t3dCachedFontFillIndexArray) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCachedFontFillIndexArray\n"); return -1; }   // 0x00564b10; 0x007f9c10; 0x00619768
        t3dParticleSystemCreate = pGP(g_hGfxDLL, "t3dParticleSystemCreate");   // 0x007f9c14; 0x007f9c50; 0x00619750
        if (!t3dParticleSystemCreate) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemCreate\n"); return -1; }   // 0x00564b10; 0x007f9c14; 0x00619710
        t3dParticleSystemDestroy = pGP(g_hGfxDLL, "t3dParticleSystemDestroy");   // 0x007f9c18; 0x007f9c50; 0x006196f4
        if (!t3dParticleSystemDestroy) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemDestroy\n"); return -1; }   // 0x00564b10; 0x007f9c18; 0x006196b4
        t3dParticleSystemAddEmitterDef = pGP(g_hGfxDLL, "t3dParticleSystemAddEmitterDef");   // 0x007f9c1c; 0x007f9c50; 0x00619694
        if (!t3dParticleSystemAddEmitterDef) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemAddEmitterDef\n"); return -1; }   // 0x00564b10; 0x007f9c1c; 0x0061964c
        t3dParticleSystemCondenseEmitterDef = pGP(g_hGfxDLL, "t3dParticleSystemCondenseEmitterDef");   // 0x007f9c20; 0x007f9c50; 0x00619628
        if (!t3dParticleSystemCondenseEmitterDef) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemCondenseEmitterDef\n"); return -1; }   // 0x00564b10; 0x007f9c20; 0x006195dc
        t3dParticleSystemAppendEmitterDefDataFile = pGP(g_hGfxDLL, "t3dParticleSystemAppendEmitterDefDataFile");   // 0x007f9c24; 0x007f9c50; 0x006195b0
        if (!t3dParticleSystemAppendEmitterDefDataFile) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemAppendEmitterDefDataFile\n"); return -1; }   // 0x00564b10; 0x007f9c24; 0x00619560
        t3dParticleSystemSaveEmitterDefDataFile = pGP(g_hGfxDLL, "t3dParticleSystemSaveEmitterDefDataFile");   // 0x007f9c28; 0x007f9c50; 0x00619538
        if (!t3dParticleSystemSaveEmitterDefDataFile) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemSaveEmitterDefDataFile\n"); return -1; }   // 0x00564b10; 0x007f9c28; 0x006194e8
        t3dParticleSystemReleaseTexture = pGP(g_hGfxDLL, "t3dParticleSystemReleaseTexture");   // 0x007f9c2c; 0x007f9c50; 0x006194c8
        if (!t3dParticleSystemReleaseTexture) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemReleaseTexture\n"); return -1; }   // 0x00564b10; 0x007f9c2c; 0x00619480
        _imp__t3dParticleSystemCreateEmitter = pGP(g_hGfxDLL, "t3dParticleSystemCreateEmitter");   // 0x007f9c30; 0x007f9c50; 0x00619460
        if (!_imp__t3dParticleSystemCreateEmitter) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemCreateEmitter\n"); return -1; }   // 0x00564b10; 0x007f9c30; 0x00619418
        t3dParticleSystemReplaceEmitterBinding = pGP(g_hGfxDLL, "t3dParticleSystemReplaceEmitterBinding");   // 0x007f9c34; 0x007f9c50; 0x006193f0
        if (!t3dParticleSystemReplaceEmitterBinding) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemReplaceEmitterBinding\n"); return -1; }   // 0x00564b10; 0x007f9c34; 0x006193a0
        t3dParticleSystemDestroyEmitter = pGP(g_hGfxDLL, "t3dParticleSystemDestroyEmitter");   // 0x007f9c38; 0x007f9c50; 0x00619380
        if (!t3dParticleSystemDestroyEmitter) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemDestroyEmitter\n"); return -1; }   // 0x00564b10; 0x007f9c38; 0x00619338
        t3dParticleSystemDestroyBoundEmitters = pGP(g_hGfxDLL, "t3dParticleSystemDestroyBoundEmitters");   // 0x007f9c3c; 0x007f9c50; 0x00619310
        if (!t3dParticleSystemDestroyBoundEmitters) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemDestroyBoundEmitters\n"); return -1; }   // 0x00564b10; 0x007f9c3c; 0x006192c4
        t3dParticleSystemDestroyTaggedEmitters = pGP(g_hGfxDLL, "t3dParticleSystemDestroyTaggedEmitters");   // 0x007f9c40; 0x007f9c50; 0x0061929c
        if (!t3dParticleSystemDestroyTaggedEmitters) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemDestroyTaggedEmitters\n"); return -1; }   // 0x00564b10; 0x007f9c40; 0x0061924c
        t3dParticleSystemEmitterDefCount = pGP(g_hGfxDLL, "t3dParticleSystemEmitterDefCount");   // 0x007f9c44; 0x007f9c50; 0x00619228
        if (!t3dParticleSystemEmitterDefCount) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemEmitterDefCount\n"); return -1; }   // 0x00564b10; 0x007f9c44; 0x006191e0
        _imp__t3dParticleSystemEmitterDefData = pGP(g_hGfxDLL, "t3dParticleSystemEmitterDefData");   // 0x007f9c48; 0x007f9c50; 0x006191c0
        if (!_imp__t3dParticleSystemEmitterDefData) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemEmitterDefData\n"); return -1; }   // 0x00564b10; 0x007f9c48; 0x00619178
        t3dParticleSystemSetNearClipPlane = pGP(g_hGfxDLL, "t3dParticleSystemSetNearClipPlane");   // 0x007f9c4c; 0x007f9c50; 0x00619154
        if (!t3dParticleSystemSetNearClipPlane) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParticleSystemSetNearClipPlane\n"); return -1; }   // 0x00564b10; 0x007f9c4c; 0x0061910c
        _imp__t3dDeferLine = pGP(g_hGfxDLL, "t3dDeferLine");   // 0x007f98ec; 0x007f9c50; 0x006190fc
        if (!_imp__t3dDeferLine) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeferLine\n"); return -1; }   // 0x00564b10; 0x007f98ec; 0x006190c8
        t3dComputeActorDefinitionBoundingRadius = pGP(g_hGfxDLL, "_t3dComputeActorDefinitionBoundingRadius");   // 0x007f97dc; 0x007f9c50; 0x0061909c
        if (!t3dComputeActorDefinitionBoundingRadius) { fdebug("GFXDLL: Unable to GetProcAddress for _t3dComputeActorDefinitionBoundingRadius\n"); return -1; }   // 0x00564b10; 0x007f97dc; 0x0061904c
        _imp__t3dDefineParticleCloud = pGP(g_hGfxDLL, "_t3dDefineParticleCloud");   // 0x007f97e0; 0x007f9c50; 0x00619034
        if (!_imp__t3dDefineParticleCloud) { fdebug("GFXDLL: Unable to GetProcAddress for _t3dDefineParticleCloud\n"); return -1; }   // 0x00564b10; 0x007f97e0; 0x00618ff4
        GetCpuSpeed2 = pGP(g_hGfxDLL, "GetCpuSpeed2");   // 0x007f97e4; 0x007f9c50; 0x00618fe4
        if (!GetCpuSpeed2) { fdebug("GFXDLL: Unable to GetProcAddress for GetCpuSpeed2\n"); return -1; }   // 0x00564b10; 0x007f97e4; 0x00618fb0
        GetCpuSpeed3 = pGP(g_hGfxDLL, "GetCpuSpeed3");   // 0x007f97e8; 0x007f9c50; 0x00618fa0
        if (!GetCpuSpeed3) { fdebug("GFXDLL: Unable to GetProcAddress for GetCpuSpeed3\n"); return -1; }   // 0x00564b10; 0x007f97e8; 0x00618f6c
        s3dAttachSkinToHierarchicalSprite = pGP(g_hGfxDLL, "s3dAttachSkinToHierarchicalSprite");   // 0x007f97ec; 0x007f9c50; 0x00618f48
        if (!s3dAttachSkinToHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dAttachSkinToHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f97ec; 0x00618f00
        s3dCollideActorWithWorld = pGP(g_hGfxDLL, "s3dCollideActorWithWorld");   // 0x007f97f0; 0x007f9c50; 0x00618ee4
        if (!s3dCollideActorWithWorld) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCollideActorWithWorld\n"); return -1; }   // 0x00564b10; 0x007f97f0; 0x00618ea4
        s3dCollideActorWithWorldAlongUnitDirection = pGP(g_hGfxDLL, "s3dCollideActorWithWorldAlongUnitDirection");   // 0x007f97f4; 0x007f9c50; 0x00618e78
        if (!s3dCollideActorWithWorldAlongUnitDirection) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCollideActorWithWorldAlongUnitDirection\n"); return -1; }   // 0x00564b10; 0x007f97f4; 0x00618e24
        _imp__s3dCollideSphereWithWorld = pGP(g_hGfxDLL, "s3dCollideSphereWithWorld");   // 0x007f97f8; 0x007f9c50; 0x00618e08
        if (!_imp__s3dCollideSphereWithWorld) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCollideSphereWithWorld\n"); return -1; }   // 0x00564b10; 0x007f97f8; 0x00618dc8
        s3dCollideRaySegmentWithWorld = pGP(g_hGfxDLL, "s3dCollideRaySegmentWithWorld");   // 0x007f97fc; 0x007f9c50; 0x00618da8
        if (!s3dCollideRaySegmentWithWorld) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCollideRaySegmentWithWorld\n"); return -1; }   // 0x00564b10; 0x007f97fc; 0x00618d64
        s3dCreateDMSprite = pGP(g_hGfxDLL, "s3dCreateDMSprite");   // 0x007f9800; 0x007f9c50; 0x00618d50
        if (!s3dCreateDMSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCreateDMSprite\n"); return -1; }   // 0x00564b10; 0x007f9800; 0x00618d18
        s3dCreateFontTexture = pGP(g_hGfxDLL, "s3dCreateFontTexture");   // 0x007f9804; 0x007f9c50; 0x00618d00
        if (!s3dCreateFontTexture) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCreateFontTexture\n"); return -1; }   // 0x00564b10; 0x007f9804; 0x00618cc4
        s3dCreateStringSprite = pGP(g_hGfxDLL, "s3dCreateStringSprite");   // 0x007f9808; 0x007f9c50; 0x00618cac
        if (!s3dCreateStringSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dCreateStringSprite\n"); return -1; }   // 0x00564b10; 0x007f9808; 0x00618c70
        s3dDestroyDMSprite = pGP(g_hGfxDLL, "s3dDestroyDMSprite");   // 0x007f980c; 0x007f9c50; 0x00618c5c
        if (!s3dDestroyDMSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDestroyDMSprite\n"); return -1; }   // 0x00564b10; 0x007f980c; 0x00618c20
        s3dDestroyFontTexture = pGP(g_hGfxDLL, "s3dDestroyFontTexture");   // 0x007f9810; 0x007f9c50; 0x00618c08
        if (!s3dDestroyFontTexture) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDestroyFontTexture\n"); return -1; }   // 0x00564b10; 0x007f9810; 0x00618bcc
        s3dDestroyStringSprite = pGP(g_hGfxDLL, "s3dDestroyStringSprite");   // 0x007f9814; 0x007f9c50; 0x00618bb4
        if (!s3dDestroyStringSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDestroyStringSprite\n"); return -1; }   // 0x00564b10; 0x007f9814; 0x00618b74
        s3dDetachSkinFromHierarchicalSprite = pGP(g_hGfxDLL, "s3dDetachSkinFromHierarchicalSprite");   // 0x007f9818; 0x007f9c50; 0x00618b50
        if (!s3dDetachSkinFromHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDetachSkinFromHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f9818; 0x00618b04
        s3dDisableActorDupRemoval = pGP(g_hGfxDLL, "s3dDisableActorDupRemoval");   // 0x007f981c; 0x007f9c50; 0x00618ae8
        if (!s3dDisableActorDupRemoval) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDisableActorDupRemoval\n"); return -1; }   // 0x00564b10; 0x007f981c; 0x00618aa8
        s3dDuplicateDMSprite = pGP(g_hGfxDLL, "s3dDuplicateDMSprite");   // 0x007f9820; 0x007f9c50; 0x00618a90
        if (!s3dDuplicateDMSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDuplicateDMSprite\n"); return -1; }   // 0x00564b10; 0x007f9820; 0x00618a54
        _imp__s3dDuplicateMaterialPalette = pGP(g_hGfxDLL, "s3dDuplicateMaterialPalette");   // 0x007f9824; 0x007f9c50; 0x00618a38
        if (!_imp__s3dDuplicateMaterialPalette) { fdebug("GFXDLL: Unable to GetProcAddress for s3dDuplicateMaterialPalette\n"); return -1; }   // 0x00564b10; 0x007f9824; 0x006189f4
        s3dEnableActorDupRemoval = pGP(g_hGfxDLL, "s3dEnableActorDupRemoval");   // 0x007f9828; 0x007f9c50; 0x006189d8
        if (!s3dEnableActorDupRemoval) { fdebug("GFXDLL: Unable to GetProcAddress for s3dEnableActorDupRemoval\n"); return -1; }   // 0x00564b10; 0x007f9828; 0x00618998
        s3dGetActorScaledAmbient = pGP(g_hGfxDLL, "s3dGetActorScaledAmbient");   // 0x007f982c; 0x007f9c50; 0x0061897c
        if (!s3dGetActorScaledAmbient) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetActorScaledAmbient\n"); return -1; }   // 0x00564b10; 0x007f982c; 0x0061893c
        s3dGetDMSpriteDefinition = pGP(g_hGfxDLL, "s3dGetDMSpriteDefinition");   // 0x007f9830; 0x007f9c50; 0x00618920
        if (!s3dGetDMSpriteDefinition) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetDMSpriteDefinition\n"); return -1; }   // 0x00564b10; 0x007f9830; 0x006188e0
        _imp__s3dGetDMSpriteMaterialPalette = pGP(g_hGfxDLL, "s3dGetDMSpriteMaterialPalette");   // 0x007f9834; 0x007f9c50; 0x006188c0
        if (!_imp__s3dGetDMSpriteMaterialPalette) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetDMSpriteMaterialPalette\n"); return -1; }   // 0x00564b10; 0x007f9834; 0x0061887c
        s3dGetMaterialPaletteEntry = pGP(g_hGfxDLL, "s3dGetMaterialPaletteEntry");   // 0x007f9838; 0x007f9c50; 0x00618860
        if (!s3dGetMaterialPaletteEntry) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetMaterialPaletteEntry\n"); return -1; }   // 0x00564b10; 0x007f9838; 0x0061881c
        _imp__s3dGetNumMaterialPaletteEntries = pGP(g_hGfxDLL, "s3dGetNumMaterialPaletteEntries");   // 0x007f983c; 0x007f9c50; 0x006187fc
        if (!_imp__s3dGetNumMaterialPaletteEntries) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetNumMaterialPaletteEntries\n"); return -1; }   // 0x00564b10; 0x007f983c; 0x006187b4
        s3dGetNumObsoleteObjects = pGP(g_hGfxDLL, "s3dGetNumObsoleteObjects");   // 0x007f9840; 0x007f9c50; 0x00618798
        if (!s3dGetNumObsoleteObjects) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetNumObsoleteObjects\n"); return -1; }   // 0x00564b10; 0x007f9840; 0x00618758
        _imp__s3dGetNumSkinsAttachedToHierarchicalSprite = pGP(g_hGfxDLL, "s3dGetNumSkinsAttachedToHierarchicalSprite");   // 0x007f9844; 0x007f9c50; 0x0061872c
        if (!_imp__s3dGetNumSkinsAttachedToHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetNumSkinsAttachedToHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f9844; 0x006186d8
        _imp__s3dGetSkinAttachedToHierarchicalSprite = pGP(g_hGfxDLL, "s3dGetSkinAttachedToHierarchicalSprite");   // 0x007f9848; 0x007f9c50; 0x006186b0
        if (!_imp__s3dGetSkinAttachedToHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetSkinAttachedToHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f9848; 0x00618660
        _imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex = pGP(g_hGfxDLL, "s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex");   // 0x007f984c; 0x007f9c50; 0x00618624
        if (!_imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex\n"); return -1; }   // 0x00564b10; 0x007f984c; 0x006185c0
        s3dGetWorldVisibleActorList = pGP(g_hGfxDLL, "s3dGetWorldVisibleActorList");   // 0x007f9850; 0x007f9c50; 0x006185a4
        if (!s3dGetWorldVisibleActorList) { fdebug("GFXDLL: Unable to GetProcAddress for s3dGetWorldVisibleActorList\n"); return -1; }   // 0x00564b10; 0x007f9850; 0x00618560
        s3dParsePatchLighting = pGP(g_hGfxDLL, "s3dParsePatchLighting");   // 0x007f9854; 0x007f9c50; 0x00618548
        if (!s3dParsePatchLighting) { fdebug("GFXDLL: Unable to GetProcAddress for s3dParsePatchLighting\n"); return -1; }   // 0x00564b10; 0x007f9854; 0x0061850c
        s3dPickObjectOnScreen = pGP(g_hGfxDLL, "s3dPickObjectOnScreen");   // 0x007f9858; 0x007f9c50; 0x006184f4
        if (!s3dPickObjectOnScreen) { fdebug("GFXDLL: Unable to GetProcAddress for s3dPickObjectOnScreen\n"); return -1; }   // 0x00564b10; 0x007f9858; 0x006184b8
        s3dRaySegmentHitsWorldSolid = pGP(g_hGfxDLL, "s3dRaySegmentHitsWorldSolid");   // 0x007f985c; 0x007f9c50; 0x0061849c
        if (!s3dRaySegmentHitsWorldSolid) { fdebug("GFXDLL: Unable to GetProcAddress for s3dRaySegmentHitsWorldSolid\n"); return -1; }   // 0x00564b10; 0x007f985c; 0x00618458
        s3dSetCameraActorYon = pGP(g_hGfxDLL, "s3dSetCameraActorYon");   // 0x007f9860; 0x007f9c50; 0x00618440
        if (!s3dSetCameraActorYon) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetCameraActorYon\n"); return -1; }   // 0x00564b10; 0x007f9860; 0x00618404
        _imp__s3dSetDMSpriteConstantAmbient = pGP(g_hGfxDLL, "s3dSetDMSpriteConstantAmbient");   // 0x007f9864; 0x007f9c50; 0x006183e4
        if (!_imp__s3dSetDMSpriteConstantAmbient) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetDMSpriteConstantAmbient\n"); return -1; }   // 0x00564b10; 0x007f9864; 0x006183a0
        s3dSetDMSpriteMaterialPalette = pGP(g_hGfxDLL, "s3dSetDMSpriteMaterialPalette");   // 0x007f9868; 0x007f9c50; 0x00618380
        if (!s3dSetDMSpriteMaterialPalette) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetDMSpriteMaterialPalette\n"); return -1; }   // 0x00564b10; 0x007f9868; 0x0061833c
        s3dSetDynamicLOD = pGP(g_hGfxDLL, "s3dSetDynamicLOD");   // 0x007f986c; 0x007f9c50; 0x00618328
        if (!s3dSetDynamicLOD) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetDynamicLOD\n"); return -1; }   // 0x00564b10; 0x007f986c; 0x006182f0
        s3dSetMaterialPaletteEntry = pGP(g_hGfxDLL, "s3dSetMaterialPaletteEntry");   // 0x007f9870; 0x007f9c50; 0x006182d4
        if (!s3dSetMaterialPaletteEntry) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetMaterialPaletteEntry\n"); return -1; }   // 0x00564b10; 0x007f9870; 0x00618290
        s3dSetMaterialPaletteEntryTint = pGP(g_hGfxDLL, "s3dSetMaterialPaletteEntryTint");   // 0x007f9874; 0x007f9c50; 0x00618270
        if (!s3dSetMaterialPaletteEntryTint) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetMaterialPaletteEntryTint\n"); return -1; }   // 0x00564b10; 0x007f9874; 0x00618228
        s3dSetPrecalcLighting = pGP(g_hGfxDLL, "s3dSetPrecalcLighting");   // 0x007f9878; 0x007f9c50; 0x00618210
        if (!s3dSetPrecalcLighting) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetPrecalcLighting\n"); return -1; }   // 0x00564b10; 0x007f9878; 0x006181d4
        s3dSetStringSpriteMaxScaleFactor = pGP(g_hGfxDLL, "s3dSetStringSpriteMaxScaleFactor");   // 0x007f987c; 0x007f9c50; 0x006181b0
        if (!s3dSetStringSpriteMaxScaleFactor) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetStringSpriteMaxScaleFactor\n"); return -1; }   // 0x00564b10; 0x007f987c; 0x00618168
        s3dSetStringSpriteTint = pGP(g_hGfxDLL, "s3dSetStringSpriteTint");   // 0x007f9880; 0x007f9c50; 0x00618150
        if (!s3dSetStringSpriteTint) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetStringSpriteTint\n"); return -1; }   // 0x00564b10; 0x007f9880; 0x00618110
        s3dSetStringSpriteYonClip = pGP(g_hGfxDLL, "s3dSetStringSpriteYonClip");   // 0x007f9884; 0x007f9c50; 0x006180f4
        if (!s3dSetStringSpriteYonClip) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetStringSpriteYonClip\n"); return -1; }   // 0x00564b10; 0x007f9884; 0x006180b4
        s3dSetWorldSpecialAmbient = pGP(g_hGfxDLL, "s3dSetWorldSpecialAmbient");   // 0x007f9888; 0x007f9c50; 0x00618098
        if (!s3dSetWorldSpecialAmbient) { fdebug("GFXDLL: Unable to GetProcAddress for s3dSetWorldSpecialAmbient\n"); return -1; }   // 0x00564b10; 0x007f9888; 0x00618058
        t3dAddDirectionalLightToRegion = pGP(g_hGfxDLL, "t3dAddDirectionalLightToRegion");   // 0x007f988c; 0x007f9c50; 0x00618038
        if (!t3dAddDirectionalLightToRegion) { fdebug("GFXDLL: Unable to GetProcAddress for t3dAddDirectionalLightToRegion\n"); return -1; }   // 0x00564b10; 0x007f988c; 0x00617ff0
        t3dAngleArcTangentFloat = pGP(g_hGfxDLL, "t3dAngleArcTangentFloat");   // 0x007f9890; 0x007f9c50; 0x00617fd8
        if (!t3dAngleArcTangentFloat) { fdebug("GFXDLL: Unable to GetProcAddress for t3dAngleArcTangentFloat\n"); return -1; }   // 0x00564b10; 0x007f9890; 0x00617f98
        t3dBindParticleCloudSpawn = pGP(g_hGfxDLL, "t3dBindParticleCloudSpawn");   // 0x007f9894; 0x007f9c50; 0x00617f7c
        if (!t3dBindParticleCloudSpawn) { fdebug("GFXDLL: Unable to GetProcAddress for t3dBindParticleCloudSpawn\n"); return -1; }   // 0x00564b10; 0x007f9894; 0x00617f3c
        t3dBindPointLightToDMSprite = pGP(g_hGfxDLL, "t3dBindPointLightToDMSprite");   // 0x007f9898; 0x007f9c50; 0x00617f20
        if (!t3dBindPointLightToDMSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dBindPointLightToDMSprite\n"); return -1; }   // 0x00564b10; 0x007f9898; 0x00617edc
        t3dCalculateAccurateCoefficientsFromHeadingPitchRoll = pGP(g_hGfxDLL, "t3dCalculateAccurateCoefficientsFromHeadingPitchRoll");   // 0x007f989c; 0x007f9c50; 0x00617ea4
        if (!t3dCalculateAccurateCoefficientsFromHeadingPitchRoll) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCalculateAccurateCoefficientsFromHeadingPitchRoll\n"); return -1; }   // 0x00564b10; 0x007f989c; 0x00617e48
        t3dChangeDeviceResolution = pGP(g_hGfxDLL, "t3dChangeDeviceResolution");   // 0x007f98a0; 0x007f9c50; 0x00617e2c
        if (!t3dChangeDeviceResolution) { fdebug("GFXDLL: Unable to GetProcAddress for t3dChangeDeviceResolution\n"); return -1; }   // 0x00564b10; 0x007f98a0; 0x00617dec
        t3dCleanUpLibrary = pGP(g_hGfxDLL, "t3dCleanUpLibrary");   // 0x007f98a4; 0x007f9c50; 0x00617dd8
        if (!t3dCleanUpLibrary) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCleanUpLibrary\n"); return -1; }   // 0x00564b10; 0x007f98a4; 0x00617da0
        t3dClearDisplayBuffers = pGP(g_hGfxDLL, "t3dClearDisplayBuffers");   // 0x007f98a8; 0x007f9c50; 0x00617d88
        if (!t3dClearDisplayBuffers) { fdebug("GFXDLL: Unable to GetProcAddress for t3dClearDisplayBuffers\n"); return -1; }   // 0x00564b10; 0x007f98a8; 0x00617d48
        t3dClearRenderToBlack = pGP(g_hGfxDLL, "t3dClearRenderToBlack");   // 0x007f98ac; 0x007f9c50; 0x00617d30
        if (!t3dClearRenderToBlack) { fdebug("GFXDLL: Unable to GetProcAddress for t3dClearRenderToBlack\n"); return -1; }   // 0x00564b10; 0x007f98ac; 0x00617cf4
        t3dCreate3DSprite = pGP(g_hGfxDLL, "t3dCreate3DSprite");   // 0x007f98b0; 0x007f9c50; 0x00617ce0
        if (!t3dCreate3DSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreate3DSprite\n"); return -1; }   // 0x00564b10; 0x007f98b0; 0x00617ca8
        t3dCreateActorEx = pGP(g_hGfxDLL, "t3dCreateActorEx");   // 0x007f98b4; 0x007f9c50; 0x00617c94
        if (!t3dCreateActorEx) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateActorEx\n"); return -1; }   // 0x00564b10; 0x007f98b4; 0x00617c5c
        t3dCreateCamera = pGP(g_hGfxDLL, "t3dCreateCamera");   // 0x007f98b8; 0x007f9c50; 0x00617c4c
        if (!t3dCreateCamera) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateCamera\n"); return -1; }   // 0x00564b10; 0x007f98b8; 0x00617c14
        t3dCreateDirectionalLight = pGP(g_hGfxDLL, "t3dCreateDirectionalLight");   // 0x007f98bc; 0x007f9c50; 0x00617bf8
        if (!t3dCreateDirectionalLight) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateDirectionalLight\n"); return -1; }   // 0x00564b10; 0x007f98bc; 0x00617bb8
        t3dCreateHierarchicalSprite = pGP(g_hGfxDLL, "t3dCreateHierarchicalSprite");   // 0x007f98c0; 0x007f9c50; 0x00617b9c
        if (!t3dCreateHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f98c0; 0x00617b58
        t3dCreateLight = pGP(g_hGfxDLL, "t3dCreateLight");   // 0x007f98c4; 0x007f9c50; 0x00617b48
        if (!t3dCreateLight) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateLight\n"); return -1; }   // 0x00564b10; 0x007f98c4; 0x00617b10
        t3dCreatePalette = pGP(g_hGfxDLL, "t3dCreatePalette");   // 0x007f98c8; 0x007f9c50; 0x00617afc
        if (!t3dCreatePalette) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreatePalette\n"); return -1; }   // 0x00564b10; 0x007f98c8; 0x00617ac4
        _imp__t3dCreateParticleCloud = pGP(g_hGfxDLL, "t3dCreateParticleCloud");   // 0x007f98cc; 0x007f9c50; 0x00617aac
        if (!_imp__t3dCreateParticleCloud) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateParticleCloud\n"); return -1; }   // 0x00564b10; 0x007f98cc; 0x00617a6c
        t3dCreatePointLightEx = pGP(g_hGfxDLL, "t3dCreatePointLightEx");   // 0x007f98d0; 0x007f9c50; 0x00617a54
        if (!t3dCreatePointLightEx) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreatePointLightEx\n"); return -1; }   // 0x00564b10; 0x007f98d0; 0x00617a18
        t3dCreateRenderContext = pGP(g_hGfxDLL, "t3dCreateRenderContext");   // 0x007f98d4; 0x007f9c50; 0x00617a00
        if (!t3dCreateRenderContext) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateRenderContext\n"); return -1; }   // 0x00564b10; 0x007f98d4; 0x006179c0
        t3dCreateSphere = pGP(g_hGfxDLL, "t3dCreateSphere");   // 0x007f98d8; 0x007f9c50; 0x006179b0
        if (!t3dCreateSphere) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateSphere\n"); return -1; }   // 0x00564b10; 0x007f98d8; 0x00617978
        t3dCreateWorld = pGP(g_hGfxDLL, "t3dCreateWorld");   // 0x007f98dc; 0x007f9c50; 0x00617968
        if (!t3dCreateWorld) { fdebug("GFXDLL: Unable to GetProcAddress for t3dCreateWorld\n"); return -1; }   // 0x00564b10; 0x007f98dc; 0x00617930
        t3dDagFadeToNewTrack = pGP(g_hGfxDLL, "t3dDagFadeToNewTrack");   // 0x007f98e0; 0x007f9c50; 0x00617918
        if (!t3dDagFadeToNewTrack) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDagFadeToNewTrack\n"); return -1; }   // 0x00564b10; 0x007f98e0; 0x006178dc
        t3dDagHasPendingTrack = pGP(g_hGfxDLL, "t3dDagHasPendingTrack");   // 0x007f98e4; 0x007f9c50; 0x006178c4
        if (!t3dDagHasPendingTrack) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDagHasPendingTrack\n"); return -1; }   // 0x00564b10; 0x007f98e4; 0x00617888
        t3dDefer2DQuad = pGP(g_hGfxDLL, "t3dDefer2DQuad");   // 0x007f98e8; 0x007f9c50; 0x00617878
        if (!t3dDefer2DQuad) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDefer2DQuad\n"); return -1; }   // 0x00564b10; 0x007f98e8; 0x00617840
        _imp__t3dDefineAI = pGP(g_hGfxDLL, "t3dDefineAI");   // 0x007f9934; 0x007f9c50; 0x00617834
        if (!_imp__t3dDefineAI) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDefineAI\n"); return -1; }   // 0x00564b10; 0x007f9934; 0x00617800
        t3dDefineBMInfo = pGP(g_hGfxDLL, "t3dDefineBMInfo");   // 0x007f9938; 0x007f9c50; 0x006177f0
        if (!t3dDefineBMInfo) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDefineBMInfo\n"); return -1; }   // 0x00564b10; 0x007f9938; 0x006177b8
        t3dShareBMInfo = pGP(g_hGfxDLL, "t3dShareBMInfo");   // 0x007f993c; 0x007f9c50; 0x006177a8
        if (!t3dShareBMInfo) { fdebug("GFXDLL: Unable to GetProcAddress for t3dShareBMInfo\n"); return -1; }   // 0x00564b10; 0x007f993c; 0x00617770
        t3dUnshareBMInfo = pGP(g_hGfxDLL, "t3dUnshareBMInfo");   // 0x007f9940; 0x007f9c50; 0x0061775c
        if (!t3dUnshareBMInfo) { fdebug("GFXDLL: Unable to GetProcAddress for t3dUnshareBMInfo\n"); return -1; }   // 0x00564b10; 0x007f9940; 0x00617724
        _imp__t3dDefineLight = pGP(g_hGfxDLL, "t3dDefineLight");   // 0x007f9944; 0x007f9c50; 0x00617714
        if (!_imp__t3dDefineLight) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDefineLight\n"); return -1; }   // 0x00564b10; 0x007f9944; 0x006176dc
        t3dDestroy3DSprite = pGP(g_hGfxDLL, "t3dDestroy3DSprite");   // 0x007f9948; 0x007f9c50; 0x006176c8
        if (!t3dDestroy3DSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroy3DSprite\n"); return -1; }   // 0x00564b10; 0x007f9948; 0x0061768c
        t3dDestroyActor = pGP(g_hGfxDLL, "t3dDestroyActor");   // 0x007f994c; 0x007f9c50; 0x0061767c
        if (!t3dDestroyActor) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyActor\n"); return -1; }   // 0x00564b10; 0x007f994c; 0x00617644
        t3dDestroyCamera = pGP(g_hGfxDLL, "t3dDestroyCamera");   // 0x007f9950; 0x007f9c50; 0x00617630
        if (!t3dDestroyCamera) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyCamera\n"); return -1; }   // 0x00564b10; 0x007f9950; 0x006175f8
        t3dDestroyHierarchicalSprite = pGP(g_hGfxDLL, "t3dDestroyHierarchicalSprite");   // 0x007f9954; 0x007f9c50; 0x006175d8
        if (!t3dDestroyHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f9954; 0x00617594
        t3dDestroyPalette = pGP(g_hGfxDLL, "t3dDestroyPalette");   // 0x007f9958; 0x007f9c50; 0x00617580
        if (!t3dDestroyPalette) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyPalette\n"); return -1; }   // 0x00564b10; 0x007f9958; 0x00617548
        _imp__t3dDestroyParticleCloud = pGP(g_hGfxDLL, "t3dDestroyParticleCloud");   // 0x007f995c; 0x007f9c50; 0x00617530
        if (!_imp__t3dDestroyParticleCloud) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyParticleCloud\n"); return -1; }   // 0x00564b10; 0x007f995c; 0x006174f0
        t3dDestroyPointLight = pGP(g_hGfxDLL, "t3dDestroyPointLight");   // 0x007f9960; 0x007f9c50; 0x006174d8
        if (!t3dDestroyPointLight) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyPointLight\n"); return -1; }   // 0x00564b10; 0x007f9960; 0x0061749c
        t3dDestroyRenderContext = pGP(g_hGfxDLL, "t3dDestroyRenderContext");   // 0x007f9964; 0x007f9c50; 0x00617484
        if (!t3dDestroyRenderContext) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyRenderContext\n"); return -1; }   // 0x00564b10; 0x007f9964; 0x00617444
        t3dDestroySphere = pGP(g_hGfxDLL, "t3dDestroySphere");   // 0x007f9968; 0x007f9c50; 0x00617430
        if (!t3dDestroySphere) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroySphere\n"); return -1; }   // 0x00564b10; 0x007f9968; 0x006173f8
        t3dDestroyVolume = pGP(g_hGfxDLL, "t3dDestroyVolume");   // 0x007f996c; 0x007f9c50; 0x006173e4
        if (!t3dDestroyVolume) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyVolume\n"); return -1; }   // 0x00564b10; 0x007f996c; 0x006173ac
        t3dDestroyWorld = pGP(g_hGfxDLL, "t3dDestroyWorld");   // 0x007f9970; 0x007f9c50; 0x0061739c
        if (!t3dDestroyWorld) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDestroyWorld\n"); return -1; }   // 0x00564b10; 0x007f9970; 0x00617364
        t3dDeviceSupportsResolution = pGP(g_hGfxDLL, "t3dDeviceSupportsResolution");   // 0x007f9974; 0x007f9c50; 0x00617348
        if (!t3dDeviceSupportsResolution) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDeviceSupportsResolution\n"); return -1; }   // 0x00564b10; 0x007f9974; 0x00617304
        t3dDuplicateHierarchicalSprite = pGP(g_hGfxDLL, "t3dDuplicateHierarchicalSprite");   // 0x007f9978; 0x007f9c50; 0x006172e4
        if (!t3dDuplicateHierarchicalSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dDuplicateHierarchicalSprite\n"); return -1; }   // 0x00564b10; 0x007f9978; 0x0061729c
        t3dEnableAutoMipMapping = pGP(g_hGfxDLL, "t3dEnableAutoMipMapping");   // 0x007f997c; 0x007f9c50; 0x00617284
        if (!t3dEnableAutoMipMapping) { fdebug("GFXDLL: Unable to GetProcAddress for t3dEnableAutoMipMapping\n"); return -1; }   // 0x00564b10; 0x007f997c; 0x00617244
        t3dEnumDevices = pGP(g_hGfxDLL, "t3dEnumDevices");   // 0x007f9980; 0x007f9c50; 0x00617234
        if (!t3dEnumDevices) { fdebug("GFXDLL: Unable to GetProcAddress for t3dEnumDevices\n"); return -1; }   // 0x00564b10; 0x007f9980; 0x006171fc
        t3dFastFileFinish = pGP(g_hGfxDLL, "t3dFastFileFinish");   // 0x007f9984; 0x007f9c50; 0x006171e8
        if (!t3dFastFileFinish) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFastFileFinish\n"); return -1; }   // 0x00564b10; 0x007f9984; 0x006171b0
        t3dFastFileInit = pGP(g_hGfxDLL, "t3dFastFileInit");   // 0x007f9988; 0x007f9c50; 0x006171a0
        if (!t3dFastFileInit) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFastFileInit\n"); return -1; }   // 0x00564b10; 0x007f9988; 0x00617168
        t3dFloatCosine = pGP(g_hGfxDLL, "t3dFloatCosine");   // 0x007f998c; 0x007f9c50; 0x00617158
        if (!t3dFloatCosine) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFloatCosine\n"); return -1; }   // 0x00564b10; 0x007f998c; 0x00617120
        t3dFloatFastCosine = pGP(g_hGfxDLL, "t3dFloatFastCosine");   // 0x007f9990; 0x007f9c50; 0x0061710c
        if (!t3dFloatFastCosine) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFloatFastCosine\n"); return -1; }   // 0x00564b10; 0x007f9990; 0x006170d0
        t3dFloatFastSine = pGP(g_hGfxDLL, "t3dFloatFastSine");   // 0x007f9994; 0x007f9c50; 0x006170bc
        if (!t3dFloatFastSine) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFloatFastSine\n"); return -1; }   // 0x00564b10; 0x007f9994; 0x00617084
        t3dFloatSine = pGP(g_hGfxDLL, "t3dFloatSine");   // 0x007f9998; 0x007f9c50; 0x00617074
        if (!t3dFloatSine) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFloatSine\n"); return -1; }   // 0x00564b10; 0x007f9998; 0x00617040
        t3dFloatSqrt = pGP(g_hGfxDLL, "t3dFloatSqrt");   // 0x007f999c; 0x007f9c50; 0x00617030
        if (!t3dFloatSqrt) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFloatSqrt\n"); return -1; }   // 0x00564b10; 0x007f999c; 0x00616ffc
        t3dFlushWorld = pGP(g_hGfxDLL, "t3dFlushWorld");   // 0x007f99a0; 0x007f9c50; 0x00616fec
        if (!t3dFlushWorld) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFlushWorld\n"); return -1; }   // 0x00564b10; 0x007f99a0; 0x00616fb8
        t3dFPSEnable = pGP(g_hGfxDLL, "t3dFPSEnable");   // 0x007f99a4; 0x007f9c50; 0x00616fa8
        if (!t3dFPSEnable) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFPSEnable\n"); return -1; }   // 0x00564b10; 0x007f99a4; 0x00616f74
        t3dFreeMemory = pGP(g_hGfxDLL, "t3dFreeMemory");   // 0x007f99a8; 0x007f9c50; 0x00616f64
        if (!t3dFreeMemory) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFreeMemory\n"); return -1; }   // 0x00564b10; 0x007f99a8; 0x00616f30
        t3dFreeReferenceList = pGP(g_hGfxDLL, "t3dFreeReferenceList");   // 0x007f99ac; 0x007f9c50; 0x00616f18
        if (!t3dFreeReferenceList) { fdebug("GFXDLL: Unable to GetProcAddress for t3dFreeReferenceList\n"); return -1; }   // 0x00564b10; 0x007f99ac; 0x00616edc
        t3dGetActorCollisionVolume = pGP(g_hGfxDLL, "t3dGetActorCollisionVolume");   // 0x007f99b0; 0x007f9c50; 0x00616ec0
        if (!t3dGetActorCollisionVolume) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorCollisionVolume\n"); return -1; }   // 0x00564b10; 0x007f99b0; 0x00616e7c
        t3dGetActorCollisionVolumeType = pGP(g_hGfxDLL, "t3dGetActorCollisionVolumeType");   // 0x007f99b4; 0x007f9c50; 0x00616e5c
        if (!t3dGetActorCollisionVolumeType) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorCollisionVolumeType\n"); return -1; }   // 0x00564b10; 0x007f99b4; 0x00616e14
        t3dGetActorDefinition = pGP(g_hGfxDLL, "t3dGetActorDefinition");   // 0x007f99b8; 0x007f9c50; 0x00616dfc
        if (!t3dGetActorDefinition) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorDefinition\n"); return -1; }   // 0x00564b10; 0x007f99b8; 0x00616dc0
        t3dGetActorDefinitionDefaultInstance = pGP(g_hGfxDLL, "t3dGetActorDefinitionDefaultInstance");   // 0x007f99bc; 0x007f9c50; 0x00616d98
        if (!t3dGetActorDefinitionDefaultInstance) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorDefinitionDefaultInstance\n"); return -1; }   // 0x00564b10; 0x007f99bc; 0x00616d4c
        t3dGetActorDefinitionNumActions = pGP(g_hGfxDLL, "t3dGetActorDefinitionNumActions");   // 0x007f99c0; 0x007f9c50; 0x00616d2c
        if (!t3dGetActorDefinitionNumActions) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorDefinitionNumActions\n"); return -1; }   // 0x00564b10; 0x007f99c0; 0x00616ce4
        t3dGetActorDefinitionNumLevelsOfDetail = pGP(g_hGfxDLL, "t3dGetActorDefinitionNumLevelsOfDetail");   // 0x007f99c4; 0x007f9c50; 0x00616cbc
        if (!t3dGetActorDefinitionNumLevelsOfDetail) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorDefinitionNumLevelsOfDetail\n"); return -1; }   // 0x00564b10; 0x007f99c4; 0x00616c6c
        t3dGetActorLocation = pGP(g_hGfxDLL, "t3dGetActorLocation");   // 0x007f99c8; 0x007f9c50; 0x00616c58
        if (!t3dGetActorLocation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorLocation\n"); return -1; }   // 0x00564b10; 0x007f99c8; 0x00616c1c
        t3dGetActorSprite = pGP(g_hGfxDLL, "t3dGetActorSprite");   // 0x007f99cc; 0x007f9c50; 0x00616c08
        if (!t3dGetActorSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorSprite\n"); return -1; }   // 0x00564b10; 0x007f99cc; 0x00616bd0
        t3dGetActorUserData = pGP(g_hGfxDLL, "t3dGetActorUserData");   // 0x007f99d0; 0x007f9c50; 0x00616bbc
        if (!t3dGetActorUserData) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetActorUserData\n"); return -1; }   // 0x00564b10; 0x007f99d0; 0x00616b80
        t3dGetCameraLocation = pGP(g_hGfxDLL, "t3dGetCameraLocation");   // 0x007f99d4; 0x007f9c50; 0x00616b68
        if (!t3dGetCameraLocation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCameraLocation\n"); return -1; }   // 0x00564b10; 0x007f99d4; 0x00616b2c
        t3dGetCameraRenderBufferHeight = pGP(g_hGfxDLL, "t3dGetCameraRenderBufferHeight");   // 0x007f99d8; 0x007f9c50; 0x00616b0c
        if (!t3dGetCameraRenderBufferHeight) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCameraRenderBufferHeight\n"); return -1; }   // 0x00564b10; 0x007f99d8; 0x00616ac4
        t3dGetCameraRenderBufferWidth = pGP(g_hGfxDLL, "t3dGetCameraRenderBufferWidth");   // 0x007f99dc; 0x007f9c50; 0x00616aa4
        if (!t3dGetCameraRenderBufferWidth) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCameraRenderBufferWidth\n"); return -1; }   // 0x00564b10; 0x007f99dc; 0x00616a60
        t3dGetCameraYon = pGP(g_hGfxDLL, "t3dGetCameraYon");   // 0x007f99e0; 0x007f9c50; 0x00616a50
        if (!t3dGetCameraYon) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCameraYon\n"); return -1; }   // 0x00564b10; 0x007f99e0; 0x00616a18
        t3dGetCPUName = pGP(g_hGfxDLL, "t3dGetCPUName");   // 0x007f99e4; 0x007f9c50; 0x00616a08
        if (!t3dGetCPUName) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCPUName\n"); return -1; }   // 0x00564b10; 0x007f99e4; 0x006169d4
        t3dGetCPUSpeed = pGP(g_hGfxDLL, "t3dGetCPUSpeed");   // 0x007f99e8; 0x007f9c50; 0x006169c4
        if (!t3dGetCPUSpeed) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCPUSpeed\n"); return -1; }   // 0x00564b10; 0x007f99e8; 0x0061698c
        t3dGetCurrentDagFrameTransform = pGP(g_hGfxDLL, "t3dGetCurrentDagFrameTransform");   // 0x007f99ec; 0x007f9c50; 0x0061696c
        if (!t3dGetCurrentDagFrameTransform) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCurrentDagFrameTransform\n"); return -1; }   // 0x00564b10; 0x007f99ec; 0x00616924
        t3dGetCurrentDagObjectToWorldTransform = pGP(g_hGfxDLL, "t3dGetCurrentDagObjectToWorldTransform");   // 0x007f99f0; 0x007f9c50; 0x006168fc
        if (!t3dGetCurrentDagObjectToWorldTransform) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCurrentDagObjectToWorldTransform\n"); return -1; }   // 0x00564b10; 0x007f99f0; 0x006168ac
        _imp__t3dGetDagNumCycles = pGP(g_hGfxDLL, "t3dGetDagNumCycles");   // 0x007f99f4; 0x007f9c50; 0x00616898
        if (!_imp__t3dGetDagNumCycles) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetDagNumCycles\n"); return -1; }   // 0x00564b10; 0x007f99f4; 0x0061685c
        _imp__t3dGetDagPendingNumCycles = pGP(g_hGfxDLL, "t3dGetDagPendingNumCycles");   // 0x007f99f8; 0x007f9c50; 0x00616840
        if (!_imp__t3dGetDagPendingNumCycles) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetDagPendingNumCycles\n"); return -1; }   // 0x00564b10; 0x007f99f8; 0x00616800
        _imp__t3dGetDagSprite = pGP(g_hGfxDLL, "t3dGetDagSprite");   // 0x007f99fc; 0x007f9c50; 0x006167f0
        if (!_imp__t3dGetDagSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetDagSprite\n"); return -1; }   // 0x00564b10; 0x007f99fc; 0x006167b8
        _imp__t3dGetDagTrack = pGP(g_hGfxDLL, "t3dGetDagTrack");   // 0x007f9a00; 0x007f9c50; 0x006167a8
        if (!_imp__t3dGetDagTrack) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetDagTrack\n"); return -1; }   // 0x00564b10; 0x007f9a00; 0x00616770
        t3dGetHierarchicalSpriteCollisionVolume = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteCollisionVolume");   // 0x007f9a04; 0x007f9c50; 0x00616748
        if (!t3dGetHierarchicalSpriteCollisionVolume) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteCollisionVolume\n"); return -1; }   // 0x00564b10; 0x007f9a04; 0x006166f8
        _imp__t3dGetHierarchicalSpriteDagByIndex = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteDagByIndex");   // 0x007f9a08; 0x007f9c50; 0x006166d4
        if (!_imp__t3dGetHierarchicalSpriteDagByIndex) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteDagByIndex\n"); return -1; }   // 0x00564b10; 0x007f9a08; 0x00616688
        _imp__t3dGetHierarchicalSpriteDagByName = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteDagByName");   // 0x007f9a0c; 0x007f9c50; 0x00616664
        if (!_imp__t3dGetHierarchicalSpriteDagByName) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteDagByName\n"); return -1; }   // 0x00564b10; 0x007f9a0c; 0x0061661c
        t3dGetHierarchicalSpriteDefinition = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteDefinition");   // 0x007f9a10; 0x007f9c50; 0x006165f8
        if (!t3dGetHierarchicalSpriteDefinition) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteDefinition\n"); return -1; }   // 0x00564b10; 0x007f9a10; 0x006165ac
        t3dGetHierarchicalSpriteDefinitionBoundingRadius = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteDefinitionBoundingRadius");   // 0x007f9a14; 0x007f9c50; 0x00616578
        if (!t3dGetHierarchicalSpriteDefinitionBoundingRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteDefinitionBoundingRadius\n"); return -1; }   // 0x00564b10; 0x007f9a14; 0x00616520
        t3dGetHierarchicalSpriteDefinitionDefaultInstance = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteDefinitionDefaultInstance");   // 0x007f9a18; 0x007f9c50; 0x006164ec
        if (!t3dGetHierarchicalSpriteDefinitionDefaultInstance) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteDefinitionDefaultInstance\n"); return -1; }   // 0x00564b10; 0x007f9a18; 0x00616494
        t3dGetHierarchicalSpriteDefinitionNumDags = pGP(g_hGfxDLL, "t3dGetHierarchicalSpriteDefinitionNumDags");   // 0x007f9a1c; 0x007f9c50; 0x00616468
        if (!t3dGetHierarchicalSpriteDefinitionNumDags) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetHierarchicalSpriteDefinitionNumDags\n"); return -1; }   // 0x00564b10; 0x007f9a1c; 0x00616418
        _imp__t3dGetObjectTag = pGP(g_hGfxDLL, "t3dGetObjectTag");   // 0x007f9a20; 0x007f9c50; 0x00616408
        if (!_imp__t3dGetObjectTag) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetObjectTag\n"); return -1; }   // 0x00564b10; 0x007f9a20; 0x006163d0
        _imp__t3dGetPointerFromDictionary = pGP(g_hGfxDLL, "t3dGetPointerFromDictionary");   // 0x007f9a24; 0x007f9c50; 0x006163b4
        if (!_imp__t3dGetPointerFromDictionary) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetPointerFromDictionary\n"); return -1; }   // 0x00564b10; 0x007f9a24; 0x00616370
        t3dGetPointLightXYZ = pGP(g_hGfxDLL, "t3dGetPointLightXYZ");   // 0x007f9a28; 0x007f9c50; 0x0061635c
        if (!t3dGetPointLightXYZ) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetPointLightXYZ\n"); return -1; }   // 0x00564b10; 0x007f9a28; 0x00616320
        _imp__t3dGetRegionFromWorldAndXYZ = pGP(g_hGfxDLL, "t3dGetRegionFromWorldAndXYZ");   // 0x007f9a2c; 0x007f9c50; 0x00616304
        if (!_imp__t3dGetRegionFromWorldAndXYZ) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetRegionFromWorldAndXYZ\n"); return -1; }   // 0x00564b10; 0x007f9a2c; 0x006162c0
        t3dGetRegionNumberFromWorldAndXYZ = pGP(g_hGfxDLL, "t3dGetRegionNumberFromWorldAndXYZ");   // 0x007f9a30; 0x007f9c50; 0x0061629c
        if (!t3dGetRegionNumberFromWorldAndXYZ) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetRegionNumberFromWorldAndXYZ\n"); return -1; }   // 0x00564b10; 0x007f9a30; 0x00616254
        t3dGetScaledActorBoundingRadius = pGP(g_hGfxDLL, "t3dGetScaledActorBoundingRadius");   // 0x007f9a34; 0x007f9c50; 0x00616234
        if (!t3dGetScaledActorBoundingRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetScaledActorBoundingRadius\n"); return -1; }   // 0x00564b10; 0x007f9a34; 0x006161ec
        t3dGetSphereRadius = pGP(g_hGfxDLL, "t3dGetSphereRadius");   // 0x007f9a38; 0x007f9c50; 0x006161d8
        if (!t3dGetSphereRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetSphereRadius\n"); return -1; }   // 0x00564b10; 0x007f9a38; 0x0061619c
        t3dGetTrackDefaultUpdateInterval = pGP(g_hGfxDLL, "t3dGetTrackDefaultUpdateInterval");   // 0x007f9a3c; 0x007f9c50; 0x00616178
        if (!t3dGetTrackDefaultUpdateInterval) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetTrackDefaultUpdateInterval\n"); return -1; }   // 0x00564b10; 0x007f9a3c; 0x00616130
        _imp__t3dGetTrackDefinition = pGP(g_hGfxDLL, "t3dGetTrackDefinition");   // 0x007f9a40; 0x007f9c50; 0x00616118
        if (!_imp__t3dGetTrackDefinition) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetTrackDefinition\n"); return -1; }   // 0x00564b10; 0x007f9a40; 0x006160dc
        _imp__t3dGetTrackDefinitionTransformation = pGP(g_hGfxDLL, "t3dGetTrackDefinitionTransformation");   // 0x007f9a44; 0x007f9c50; 0x006160b8
        if (!_imp__t3dGetTrackDefinitionTransformation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetTrackDefinitionTransformation\n"); return -1; }   // 0x00564b10; 0x007f9a44; 0x0061606c
        _imp__t3dGetTrackNumFrames = pGP(g_hGfxDLL, "t3dGetTrackNumFrames");   // 0x007f9a48; 0x007f9c50; 0x00616054
        if (!_imp__t3dGetTrackNumFrames) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetTrackNumFrames\n"); return -1; }   // 0x00564b10; 0x007f9a48; 0x00616018
        t3dGetWorldNumRegions = pGP(g_hGfxDLL, "t3dGetWorldNumRegions");   // 0x007f9a4c; 0x007f9c50; 0x00616000
        if (!t3dGetWorldNumRegions) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetWorldNumRegions\n"); return -1; }   // 0x00564b10; 0x007f9a4c; 0x00615fc4
        t3dGetWorldTime = pGP(g_hGfxDLL, "t3dGetWorldTime");   // 0x007f9a50; 0x007f9c50; 0x00615fb4
        if (!t3dGetWorldTime) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetWorldTime\n"); return -1; }   // 0x00564b10; 0x007f9a50; 0x00615f7c
        t3dGetZonesContainingWorldXYZPosition = pGP(g_hGfxDLL, "t3dGetZonesContainingWorldXYZPosition");   // 0x007f9a54; 0x007f9c50; 0x00615f54
        if (!t3dGetZonesContainingWorldXYZPosition) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetZonesContainingWorldXYZPosition\n"); return -1; }   // 0x00564b10; 0x007f9a54; 0x00615f08
        t3dGetZoneUserData = pGP(g_hGfxDLL, "t3dGetZoneUserData");   // 0x007f9a58; 0x007f9c50; 0x00615ef4
        if (!t3dGetZoneUserData) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetZoneUserData\n"); return -1; }   // 0x00564b10; 0x007f9a58; 0x00615eb8
        t3dHierarchicalSpriteUpdateAllTransformations = pGP(g_hGfxDLL, "t3dHierarchicalSpriteUpdateAllTransformations");   // 0x007f9a5c; 0x007f9c50; 0x00615e88
        if (!t3dHierarchicalSpriteUpdateAllTransformations) { fdebug("GFXDLL: Unable to GetProcAddress for t3dHierarchicalSpriteUpdateAllTransformations\n"); return -1; }   // 0x00564b10; 0x007f9a5c; 0x00615e34
        t3dInitializeDevice = pGP(g_hGfxDLL, "t3dInitializeDevice");   // 0x007f9a60; 0x007f9c50; 0x00615e20
        if (!t3dInitializeDevice) { fdebug("GFXDLL: Unable to GetProcAddress for t3dInitializeDevice\n"); return -1; }   // 0x00564b10; 0x007f9a60; 0x00615de4
        t3dSetCensorship = pGP(g_hGfxDLL, "t3dSetCensorship");   // 0x007f9a64; 0x007f9c50; 0x00615dd0
        if (!t3dSetCensorship) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCensorship\n"); return -1; }   // 0x00564b10; 0x007f9a64; 0x00615d98
        t3dInitializeLibrary = pGP(g_hGfxDLL, "t3dInitializeLibrary");   // 0x007f9a68; 0x007f9c50; 0x00615d80
        if (!t3dInitializeLibrary) { fdebug("GFXDLL: Unable to GetProcAddress for t3dInitializeLibrary\n"); return -1; }   // 0x00564b10; 0x007f9a68; 0x00615d44
        t3dInitReferenceList = pGP(g_hGfxDLL, "t3dInitReferenceList");   // 0x007f9a6c; 0x007f9c50; 0x00615d2c
        if (!t3dInitReferenceList) { fdebug("GFXDLL: Unable to GetProcAddress for t3dInitReferenceList\n"); return -1; }   // 0x00564b10; 0x007f9a6c; 0x00615cf0
        t3dInitSky = pGP(g_hGfxDLL, "t3dInitSky");   // 0x007f9a70; 0x007f9c50; 0x00615ce4
        if (!t3dInitSky) { fdebug("GFXDLL: Unable to GetProcAddress for t3dInitSky\n"); return -1; }   // 0x00564b10; 0x007f9a70; 0x00615cb0
        t3dIsActorInvisible = pGP(g_hGfxDLL, "t3dIsActorInvisible");   // 0x007f9a74; 0x007f9c50; 0x00615c9c
        if (!t3dIsActorInvisible) { fdebug("GFXDLL: Unable to GetProcAddress for t3dIsActorInvisible\n"); return -1; }   // 0x00564b10; 0x007f9a74; 0x00615c60
        t3dIsHierarchicalSpriteValid = pGP(g_hGfxDLL, "t3dIsHierarchicalSpriteValid");   // 0x007f9a78; 0x007f9c50; 0x00615c40
        if (!t3dIsHierarchicalSpriteValid) { fdebug("GFXDLL: Unable to GetProcAddress for t3dIsHierarchicalSpriteValid\n"); return -1; }   // 0x00564b10; 0x007f9a78; 0x00615bfc
        t3dOverlayApply = pGP(g_hGfxDLL, "t3dOverlayApply");   // 0x007f9a7c; 0x007f9c50; 0x00615bec
        if (!t3dOverlayApply) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayApply\n"); return -1; }   // 0x00564b10; 0x007f9a7c; 0x00615bb4
        t3dOverlayClear = pGP(g_hGfxDLL, "t3dOverlayClear");   // 0x007f9a80; 0x007f9c50; 0x00615ba4
        if (!t3dOverlayClear) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayClear\n"); return -1; }   // 0x00564b10; 0x007f9a80; 0x00615b6c
        t3dOverlayClearArea = pGP(g_hGfxDLL, "t3dOverlayClearArea");   // 0x007f9a84; 0x007f9c50; 0x00615b58
        if (!t3dOverlayClearArea) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayClearArea\n"); return -1; }   // 0x00564b10; 0x007f9a84; 0x00615b1c
        t3dOverlayCreate = pGP(g_hGfxDLL, "t3dOverlayCreate");   // 0x007f9a88; 0x007f9c50; 0x00615b08
        if (!t3dOverlayCreate) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayCreate\n"); return -1; }   // 0x00564b10; 0x007f9a88; 0x00615ad0
        t3dOverlayDestroy = pGP(g_hGfxDLL, "t3dOverlayDestroy");   // 0x007f9a8c; 0x007f9c50; 0x00615abc
        if (!t3dOverlayDestroy) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayDestroy\n"); return -1; }   // 0x00564b10; 0x007f9a8c; 0x00615a84
        t3dOverlayLock = pGP(g_hGfxDLL, "t3dOverlayLock");   // 0x007f9a90; 0x007f9c50; 0x00615a74
        if (!t3dOverlayLock) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayLock\n"); return -1; }   // 0x00564b10; 0x007f9a90; 0x00615a3c
        t3dOverlayOpen = pGP(g_hGfxDLL, "t3dOverlayOpen");   // 0x007f9a94; 0x007f9c50; 0x00615a2c
        if (!t3dOverlayOpen) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayOpen\n"); return -1; }   // 0x00564b10; 0x007f9a94; 0x006159f4
        t3dOverlayUnlock = pGP(g_hGfxDLL, "t3dOverlayUnlock");   // 0x007f9a98; 0x007f9c50; 0x006159e0
        if (!t3dOverlayUnlock) { fdebug("GFXDLL: Unable to GetProcAddress for t3dOverlayUnlock\n"); return -1; }   // 0x00564b10; 0x007f9a98; 0x006159a8
        t3dParseReadWorldWithPalette = pGP(g_hGfxDLL, "t3dParseReadWorldWithPalette");   // 0x007f9a9c; 0x007f9c50; 0x00615988
        if (!t3dParseReadWorldWithPalette) { fdebug("GFXDLL: Unable to GetProcAddress for t3dParseReadWorldWithPalette\n"); return -1; }   // 0x00564b10; 0x007f9a9c; 0x00615944
        t3dReinitializeDevice = pGP(g_hGfxDLL, "t3dReinitializeDevice");   // 0x007f9aa0; 0x007f9c50; 0x0061592c
        if (!t3dReinitializeDevice) { fdebug("GFXDLL: Unable to GetProcAddress for t3dReinitializeDevice\n"); return -1; }   // 0x00564b10; 0x007f9aa0; 0x006158f0
        t3dReleaseDevice = pGP(g_hGfxDLL, "t3dReleaseDevice");   // 0x007f9aa4; 0x007f9c50; 0x006158dc
        if (!t3dReleaseDevice) { fdebug("GFXDLL: Unable to GetProcAddress for t3dReleaseDevice\n"); return -1; }   // 0x00564b10; 0x007f9aa4; 0x006158a4
        t3dRenderPartialScene = pGP(g_hGfxDLL, "t3dRenderPartialScene");   // 0x007f9aa8; 0x007f9c50; 0x0061588c
        if (!t3dRenderPartialScene) { fdebug("GFXDLL: Unable to GetProcAddress for t3dRenderPartialScene\n"); return -1; }   // 0x00564b10; 0x007f9aa8; 0x00615850
        t3dRestartDagFromThisTime = pGP(g_hGfxDLL, "t3dRestartDagFromThisTime");   // 0x007f9aac; 0x007f9c50; 0x00615834
        if (!t3dRestartDagFromThisTime) { fdebug("GFXDLL: Unable to GetProcAddress for t3dRestartDagFromThisTime\n"); return -1; }   // 0x00564b10; 0x007f9aac; 0x006157f4
        t3dScreenCapture = pGP(g_hGfxDLL, "t3dScreenCapture");   // 0x007f9ab0; 0x007f9c50; 0x006157e0
        if (!t3dScreenCapture) { fdebug("GFXDLL: Unable to GetProcAddress for t3dScreenCapture\n"); return -1; }   // 0x00564b10; 0x007f9ab0; 0x006157a8
        t3dSet2DSpriteCurrentFrame = pGP(g_hGfxDLL, "t3dSet2DSpriteCurrentFrame");   // 0x007f9ab4; 0x007f9c50; 0x0061578c
        if (!t3dSet2DSpriteCurrentFrame) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSet2DSpriteCurrentFrame\n"); return -1; }   // 0x00564b10; 0x007f9ab4; 0x00615748
        t3dSetActorBoundingRadius = pGP(g_hGfxDLL, "t3dSetActorBoundingRadius");   // 0x007f9ab8; 0x007f9c50; 0x0061572c
        if (!t3dSetActorBoundingRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorBoundingRadius\n"); return -1; }   // 0x00564b10; 0x007f9ab8; 0x006156ec
        _imp__t3dSetActorCollisionVolume = pGP(g_hGfxDLL, "t3dSetActorCollisionVolume");   // 0x007f9abc; 0x007f9c50; 0x006156d0
        if (!_imp__t3dSetActorCollisionVolume) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorCollisionVolume\n"); return -1; }   // 0x00564b10; 0x007f9abc; 0x0061568c
        _imp__t3dSetActorInvisible = pGP(g_hGfxDLL, "t3dSetActorInvisible");   // 0x007f9ac0; 0x007f9c50; 0x00615674
        if (!_imp__t3dSetActorInvisible) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorInvisible\n"); return -1; }   // 0x00564b10; 0x007f9ac0; 0x00615638
        _imp__t3dSetActorLocation = pGP(g_hGfxDLL, "t3dSetActorLocation");   // 0x007f9ac4; 0x007f9c50; 0x00615624
        if (!_imp__t3dSetActorLocation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorLocation\n"); return -1; }   // 0x00564b10; 0x007f9ac4; 0x006155e8
        t3dSetActorScaleFactor = pGP(g_hGfxDLL, "t3dSetActorScaleFactor");   // 0x007f9ac8; 0x007f9c50; 0x006155d0
        if (!t3dSetActorScaleFactor) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorScaleFactor\n"); return -1; }   // 0x00564b10; 0x007f9ac8; 0x00615590
        _imp__t3dSetActorSprite = pGP(g_hGfxDLL, "t3dSetActorSprite");   // 0x007f9acc; 0x007f9c50; 0x0061557c
        if (!_imp__t3dSetActorSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorSprite\n"); return -1; }   // 0x00564b10; 0x007f9acc; 0x00615544
        t3dSetActorSurfacePitchType = pGP(g_hGfxDLL, "t3dSetActorSurfacePitchType");   // 0x007f9ad0; 0x007f9c50; 0x00615528
        if (!t3dSetActorSurfacePitchType) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorSurfacePitchType\n"); return -1; }   // 0x00564b10; 0x007f9ad0; 0x006154e4
        t3dSetActorUserData = pGP(g_hGfxDLL, "t3dSetActorUserData");   // 0x007f9ad4; 0x007f9c50; 0x006154d0
        if (!t3dSetActorUserData) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetActorUserData\n"); return -1; }   // 0x00564b10; 0x007f9ad4; 0x00615494
        t3dSetBlitSpriteTint = pGP(g_hGfxDLL, "t3dSetBlitSpriteTint");   // 0x007f9ad8; 0x007f9c50; 0x0061547c
        if (!t3dSetBlitSpriteTint) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetBlitSpriteTint\n"); return -1; }   // 0x00564b10; 0x007f9ad8; 0x00615440
        t3dSetCameraAssociatedActor = pGP(g_hGfxDLL, "t3dSetCameraAssociatedActor");   // 0x007f9adc; 0x007f9c50; 0x00615424
        if (!t3dSetCameraAssociatedActor) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCameraAssociatedActor\n"); return -1; }   // 0x00564b10; 0x007f9adc; 0x006153e0
        t3dSetCameraLens = pGP(g_hGfxDLL, "t3dSetCameraLens");   // 0x007f9ae0; 0x007f9c50; 0x006153cc
        if (!t3dSetCameraLens) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCameraLens\n"); return -1; }   // 0x00564b10; 0x007f9ae0; 0x00615394
        _imp__t3dSetCameraLocation = pGP(g_hGfxDLL, "t3dSetCameraLocation");   // 0x007f9ae4; 0x007f9c50; 0x0061537c
        if (!_imp__t3dSetCameraLocation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCameraLocation\n"); return -1; }   // 0x00564b10; 0x007f9ae4; 0x00615340
        t3dSetCameraRenderWindow = pGP(g_hGfxDLL, "t3dSetCameraRenderWindow");   // 0x007f9ae8; 0x007f9c50; 0x00615324
        if (!t3dSetCameraRenderWindow) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCameraRenderWindow\n"); return -1; }   // 0x00564b10; 0x007f9ae8; 0x006152e4
        t3dSetColorKey = pGP(g_hGfxDLL, "t3dSetColorKey");   // 0x007f9aec; 0x007f9c50; 0x006152d4
        if (!t3dSetColorKey) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetColorKey\n"); return -1; }   // 0x00564b10; 0x007f9aec; 0x0061529c
        t3dSetCurrentDagFrameTransformation = pGP(g_hGfxDLL, "t3dSetCurrentDagFrameTransformation");   // 0x007f9af0; 0x007f9c50; 0x00615278
        if (!t3dSetCurrentDagFrameTransformation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetCurrentDagFrameTransformation\n"); return -1; }   // 0x00564b10; 0x007f9af0; 0x0061522c
        _imp__t3dSetDagInterpolate = pGP(g_hGfxDLL, "t3dSetDagInterpolate");   // 0x007f9af4; 0x007f9c50; 0x00615214
        if (!_imp__t3dSetDagInterpolate) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagInterpolate\n"); return -1; }   // 0x00564b10; 0x007f9af4; 0x006151d8
        _imp__t3dSetDagOneCycle = pGP(g_hGfxDLL, "t3dSetDagOneCycle");   // 0x007f9af8; 0x007f9c50; 0x006151c4
        if (!_imp__t3dSetDagOneCycle) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagOneCycle\n"); return -1; }   // 0x00564b10; 0x007f9af8; 0x0061518c
        t3dSetDagPendingInterpolate = pGP(g_hGfxDLL, "t3dSetDagPendingInterpolate");   // 0x007f9afc; 0x007f9c50; 0x00615170
        if (!t3dSetDagPendingInterpolate) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagPendingInterpolate\n"); return -1; }   // 0x00564b10; 0x007f9afc; 0x0061512c
        t3dSetDagPendingOneCycle = pGP(g_hGfxDLL, "t3dSetDagPendingOneCycle");   // 0x007f9b00; 0x007f9c50; 0x00615110
        if (!t3dSetDagPendingOneCycle) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagPendingOneCycle\n"); return -1; }   // 0x00564b10; 0x007f9b00; 0x006150d0
        t3dSetDagPendingReverse = pGP(g_hGfxDLL, "t3dSetDagPendingReverse");   // 0x007f9b04; 0x007f9c50; 0x006150b8
        if (!t3dSetDagPendingReverse) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagPendingReverse\n"); return -1; }   // 0x00564b10; 0x007f9b04; 0x00615078
        t3dSetDagPendingSpeed = pGP(g_hGfxDLL, "t3dSetDagPendingSpeed");   // 0x007f9b08; 0x007f9c50; 0x00615060
        if (!t3dSetDagPendingSpeed) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagPendingSpeed\n"); return -1; }   // 0x00564b10; 0x007f9b08; 0x00615024
        t3dSetDagReverse = pGP(g_hGfxDLL, "t3dSetDagReverse");   // 0x007f9b0c; 0x007f9c50; 0x00615010
        if (!t3dSetDagReverse) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagReverse\n"); return -1; }   // 0x00564b10; 0x007f9b0c; 0x00614fd8
        t3dSetDagSpeed = pGP(g_hGfxDLL, "t3dSetDagSpeed");   // 0x007f9b10; 0x007f9c50; 0x00614fc8
        if (!t3dSetDagSpeed) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagSpeed\n"); return -1; }   // 0x00564b10; 0x007f9b10; 0x00614f90
        t3dGetCurrentDagFrameTransform = pGP(g_hGfxDLL, "t3dGetCurrentDagFrameTransform");   // 0x007f99ec; 0x007f9c50; 0x0061696c
        if (!t3dGetCurrentDagFrameTransform) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetCurrentDagFrameTransform\n"); return -1; }   // 0x00564b10; 0x007f99ec; 0x00616924
        t3dGetDagDynamic = pGP(g_hGfxDLL, "t3dGetDagDynamic");   // 0x007f9b18; 0x007f9c50; 0x00614f7c
        if (!t3dGetDagDynamic) { fdebug("GFXDLL: Unable to GetProcAddress for t3dGetDagDynamic\n"); return -1; }   // 0x00564b10; 0x007f9b18; 0x00614f44
        _imp__t3dSetDagDynamic = pGP(g_hGfxDLL, "t3dSetDagDynamic");   // 0x007f9b1c; 0x007f9c50; 0x00614f30
        if (!_imp__t3dSetDagDynamic) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagDynamic\n"); return -1; }   // 0x00564b10; 0x007f9b1c; 0x00614ef8
        t3dSetDagSprite = pGP(g_hGfxDLL, "t3dSetDagSprite");   // 0x007f9b14; 0x007f9c50; 0x00614ee8
        if (!t3dSetDagSprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagSprite\n"); return -1; }   // 0x00564b10; 0x007f9b14; 0x00614eb0
        t3dSetDagTrack = pGP(g_hGfxDLL, "t3dSetDagTrack");   // 0x007f9b20; 0x007f9c50; 0x00614ea0
        if (!t3dSetDagTrack) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDagTrack\n"); return -1; }   // 0x00564b10; 0x007f9b20; 0x00614e68
        t3dSetDirectionalLightDynamicSceneInfluenceFlag = pGP(g_hGfxDLL, "t3dSetDirectionalLightDynamicSceneInfluenceFlag");   // 0x007f9b24; 0x007f9c50; 0x00614e38
        if (!t3dSetDirectionalLightDynamicSceneInfluenceFlag) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDirectionalLightDynamicSceneInfluenceFlag\n"); return -1; }   // 0x00564b10; 0x007f9b24; 0x00614de0
        t3dSetDirectionalLightNormal = pGP(g_hGfxDLL, "t3dSetDirectionalLightNormal");   // 0x007f9b28; 0x007f9c50; 0x00614dc0
        if (!t3dSetDirectionalLightNormal) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDirectionalLightNormal\n"); return -1; }   // 0x00564b10; 0x007f9b28; 0x00614d7c
        t3dSetDirectionalLightStaticSceneInfluenceFlag = pGP(g_hGfxDLL, "t3dSetDirectionalLightStaticSceneInfluenceFlag");   // 0x007f9b2c; 0x007f9c50; 0x00614d4c
        if (!t3dSetDirectionalLightStaticSceneInfluenceFlag) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetDirectionalLightStaticSceneInfluenceFlag\n"); return -1; }   // 0x00564b10; 0x007f9b2c; 0x00614cf4
        t3dSetFog = pGP(g_hGfxDLL, "t3dSetFog");   // 0x007f9b30; 0x007f9c50; 0x00614ce8
        if (!t3dSetFog) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetFog\n"); return -1; }   // 0x00564b10; 0x007f9b30; 0x00614cb8
        t3dSetGammaLevel = pGP(g_hGfxDLL, "t3dSetGammaLevel");   // 0x007f9b34; 0x007f9c50; 0x00614ca4
        if (!t3dSetGammaLevel) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetGammaLevel\n"); return -1; }   // 0x00564b10; 0x007f9b34; 0x00614c6c
        t3dSetHierarchicalSpriteDefinitionBoundingRadius = pGP(g_hGfxDLL, "t3dSetHierarchicalSpriteDefinitionBoundingRadius");   // 0x007f9b38; 0x007f9c50; 0x00614c38
        if (!t3dSetHierarchicalSpriteDefinitionBoundingRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetHierarchicalSpriteDefinitionBoundingRadius\n"); return -1; }   // 0x00564b10; 0x007f9b38; 0x00614be0
        t3dSetHierarchicalSpriteUserFrameControl = pGP(g_hGfxDLL, "t3dSetHierarchicalSpriteUserFrameControl");   // 0x007f9b3c; 0x007f9c50; 0x00614bb4
        if (!t3dSetHierarchicalSpriteUserFrameControl) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetHierarchicalSpriteUserFrameControl\n"); return -1; }   // 0x00564b10; 0x007f9b3c; 0x00614b64
        _imp__t3dSetLightDefinitionColorIntensityList = pGP(g_hGfxDLL, "t3dSetLightDefinitionColorIntensityList");   // 0x007f9b40; 0x007f9c50; 0x00614b3c
        if (!_imp__t3dSetLightDefinitionColorIntensityList) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetLightDefinitionColorIntensityList\n"); return -1; }   // 0x00564b10; 0x007f9b40; 0x00614aec
        t3dSetPCloudBlitsprite = pGP(g_hGfxDLL, "t3dSetPCloudBlitsprite");   // 0x007f9b44; 0x007f9c50; 0x00614ad4
        if (!t3dSetPCloudBlitsprite) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudBlitsprite\n"); return -1; }   // 0x00564b10; 0x007f9b44; 0x00614a94
        t3dSetPCloudColor = pGP(g_hGfxDLL, "t3dSetPCloudColor");   // 0x007f9b48; 0x007f9c50; 0x00614a80
        if (!t3dSetPCloudColor) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudColor\n"); return -1; }   // 0x00564b10; 0x007f9b48; 0x00614a48
        t3dSetPCloudDensityMultiplier = pGP(g_hGfxDLL, "t3dSetPCloudDensityMultiplier");   // 0x007f9b4c; 0x007f9c50; 0x00614a28
        if (!t3dSetPCloudDensityMultiplier) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudDensityMultiplier\n"); return -1; }   // 0x00564b10; 0x007f9b4c; 0x006149e4
        t3dSetPCloudDuration = pGP(g_hGfxDLL, "t3dSetPCloudDuration");   // 0x007f9b54; 0x007f9c50; 0x006149cc
        if (!t3dSetPCloudDuration) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudDuration\n"); return -1; }   // 0x00564b10; 0x007f9b54; 0x00614990
        t3dSetPCloudDuration = pGP(g_hGfxDLL, "t3dSetPCloudDuration");   // 0x007f9b54; 0x007f9c50; 0x006149cc
        if (!t3dSetPCloudDuration) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudDuration\n"); return -1; }   // 0x00564b10; 0x007f9b54; 0x00614990
        t3dSetPCloudGravity = pGP(g_hGfxDLL, "t3dSetPCloudGravity");   // 0x007f9b58; 0x007f9c50; 0x0061497c
        if (!t3dSetPCloudGravity) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudGravity\n"); return -1; }   // 0x00564b10; 0x007f9b58; 0x00614940
        t3dSetPCloudSpawnAngle = pGP(g_hGfxDLL, "t3dSetPCloudSpawnAngle");   // 0x007f9b5c; 0x007f9c50; 0x00614928
        if (!t3dSetPCloudSpawnAngle) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnAngle\n"); return -1; }   // 0x00564b10; 0x007f9b5c; 0x006148e8
        t3dSetPCloudSpawnLifespan = pGP(g_hGfxDLL, "t3dSetPCloudSpawnLifespan");   // 0x007f9b60; 0x007f9c50; 0x006148cc
        if (!t3dSetPCloudSpawnLifespan) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnLifespan\n"); return -1; }   // 0x00564b10; 0x007f9b60; 0x0061488c
        t3dSetPCloudSpawnNormal = pGP(g_hGfxDLL, "t3dSetPCloudSpawnNormal");   // 0x007f9b64; 0x007f9c50; 0x00614874
        if (!t3dSetPCloudSpawnNormal) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnNormal\n"); return -1; }   // 0x00564b10; 0x007f9b64; 0x00614834
        t3dSetPCloudSpawnRadius = pGP(g_hGfxDLL, "t3dSetPCloudSpawnRadius");   // 0x007f9b68; 0x007f9c50; 0x0061481c
        if (!t3dSetPCloudSpawnRadius) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnRadius\n"); return -1; }   // 0x00564b10; 0x007f9b68; 0x006147dc
        t3dSetPCloudSpawnRate = pGP(g_hGfxDLL, "t3dSetPCloudSpawnRate");   // 0x007f9b6c; 0x007f9c50; 0x006147c4
        if (!t3dSetPCloudSpawnRate) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnRate\n"); return -1; }   // 0x00564b10; 0x007f9b6c; 0x00614788
        t3dSetPCloudSpawnScale = pGP(g_hGfxDLL, "t3dSetPCloudSpawnScale");   // 0x007f9b70; 0x007f9c50; 0x00614770
        if (!t3dSetPCloudSpawnScale) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnScale\n"); return -1; }   // 0x00564b10; 0x007f9b70; 0x00614730
        t3dSetPCloudSpawnVelocity = pGP(g_hGfxDLL, "t3dSetPCloudSpawnVelocity");   // 0x007f9b74; 0x007f9c50; 0x00614714
        if (!t3dSetPCloudSpawnVelocity) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPCloudSpawnVelocity\n"); return -1; }   // 0x00564b10; 0x007f9b74; 0x006146d4
        t3dSetPointLightDynamicSceneInfluenceFlag = pGP(g_hGfxDLL, "t3dSetPointLightDynamicSceneInfluenceFlag");   // 0x007f9b78; 0x007f9c50; 0x006146a8
        if (!t3dSetPointLightDynamicSceneInfluenceFlag) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPointLightDynamicSceneInfluenceFlag\n"); return -1; }   // 0x00564b10; 0x007f9b78; 0x00614658
        t3dSetPointLightRadiusOfInfluence = pGP(g_hGfxDLL, "t3dSetPointLightRadiusOfInfluence");   // 0x007f9b7c; 0x007f9c50; 0x00614634
        if (!t3dSetPointLightRadiusOfInfluence) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPointLightRadiusOfInfluence\n"); return -1; }   // 0x00564b10; 0x007f9b7c; 0x006145ec
        t3dSetPointLightStaticSceneInfluenceFlag = pGP(g_hGfxDLL, "t3dSetPointLightStaticSceneInfluenceFlag");   // 0x007f9b80; 0x007f9c50; 0x006145c0
        if (!t3dSetPointLightStaticSceneInfluenceFlag) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPointLightStaticSceneInfluenceFlag\n"); return -1; }   // 0x00564b10; 0x007f9b80; 0x00614570
        t3dSetPointLightXYZ = pGP(g_hGfxDLL, "t3dSetPointLightXYZ");   // 0x007f9b84; 0x007f9c50; 0x0061455c
        if (!t3dSetPointLightXYZ) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetPointLightXYZ\n"); return -1; }   // 0x00564b10; 0x007f9b84; 0x00614520
        t3dSetRainColor = pGP(g_hGfxDLL, "t3dSetRainColor");   // 0x007f9b88; 0x007f9c50; 0x00614510
        if (!t3dSetRainColor) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRainColor\n"); return -1; }   // 0x00564b10; 0x007f9b88; 0x006144d8
        t3dSetRenderContextMMXEnabled = pGP(g_hGfxDLL, "t3dSetRenderContextMMXEnabled");   // 0x007f9b8c; 0x007f9c50; 0x006144b8
        if (!t3dSetRenderContextMMXEnabled) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRenderContextMMXEnabled\n"); return -1; }   // 0x00564b10; 0x007f9b8c; 0x00614474
        t3dSetRenderContextRGBModel = pGP(g_hGfxDLL, "t3dSetRenderContextRGBModel");   // 0x007f9b90; 0x007f9c50; 0x00614458
        if (!t3dSetRenderContextRGBModel) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRenderContextRGBModel\n"); return -1; }   // 0x00564b10; 0x007f9b90; 0x00614414
        t3dSetRenderContextTransparentPen = pGP(g_hGfxDLL, "t3dSetRenderContextTransparentPen");   // 0x007f9b94; 0x007f9c50; 0x006143f0
        if (!t3dSetRenderContextTransparentPen) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRenderContextTransparentPen\n"); return -1; }   // 0x00564b10; 0x007f9b94; 0x006143a8
        _imp__t3dSetRenderContextUserDefinedRenderMethod = pGP(g_hGfxDLL, "t3dSetRenderContextUserDefinedRenderMethod");   // 0x007f9b98; 0x007f9c50; 0x0061437c
        if (!_imp__t3dSetRenderContextUserDefinedRenderMethod) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRenderContextUserDefinedRenderMethod\n"); return -1; }   // 0x00564b10; 0x007f9b98; 0x00614328
        t3dSetRenderContextZBuffering = pGP(g_hGfxDLL, "t3dSetRenderContextZBuffering");   // 0x007f9b9c; 0x007f9c50; 0x00614308
        if (!t3dSetRenderContextZBuffering) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetRenderContextZBuffering\n"); return -1; }   // 0x00564b10; 0x007f9b9c; 0x006142c4
        t3dSetSky = pGP(g_hGfxDLL, "t3dSetSky");   // 0x007f9ba0; 0x007f9c50; 0x006142b8
        if (!t3dSetSky) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetSky\n"); return -1; }   // 0x00564b10; 0x007f9ba0; 0x00614288
        t3dSetSkyDualLayer = pGP(g_hGfxDLL, "t3dSetSkyDualLayer");   // 0x007f9ba4; 0x007f9c50; 0x00614274
        if (!t3dSetSkyDualLayer) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetSkyDualLayer\n"); return -1; }   // 0x00564b10; 0x007f9ba4; 0x00614238
        _imp__t3dSetTrackDefinitionTransformation = pGP(g_hGfxDLL, "t3dSetTrackDefinitionTransformation");   // 0x007f9ba8; 0x007f9c50; 0x00614214
        if (!_imp__t3dSetTrackDefinitionTransformation) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetTrackDefinitionTransformation\n"); return -1; }   // 0x00564b10; 0x007f9ba8; 0x006141c8
        t3dSetWorldKeepTexturePalettes = pGP(g_hGfxDLL, "t3dSetWorldKeepTexturePalettes");   // 0x007f9bac; 0x007f9c50; 0x006141a8
        if (!t3dSetWorldKeepTexturePalettes) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetWorldKeepTexturePalettes\n"); return -1; }   // 0x00564b10; 0x007f9bac; 0x00614160
        t3dSetWorldTime = pGP(g_hGfxDLL, "t3dSetWorldTime");   // 0x007f9bb0; 0x007f9c50; 0x00614150
        if (!t3dSetWorldTime) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSetWorldTime\n"); return -1; }   // 0x00564b10; 0x007f9bb0; 0x00614118
        t3dStopPCloudAndAutoDestroy = pGP(g_hGfxDLL, "t3dStopPCloudAndAutoDestroy");   // 0x007f9bb4; 0x007f9c50; 0x006140fc
        if (!t3dStopPCloudAndAutoDestroy) { fdebug("GFXDLL: Unable to GetProcAddress for t3dStopPCloudAndAutoDestroy\n"); return -1; }   // 0x00564b10; 0x007f9bb4; 0x006140b8
        t3dSwitchMode = pGP(g_hGfxDLL, "t3dSwitchMode");   // 0x007f9bb8; 0x007f9c50; 0x006140a8
        if (!t3dSwitchMode) { fdebug("GFXDLL: Unable to GetProcAddress for t3dSwitchMode\n"); return -1; }   // 0x00564b10; 0x007f9bb8; 0x00614074
        t3dTranslateZonesToRegionEnvironmentFlags = pGP(g_hGfxDLL, "t3dTranslateZonesToRegionEnvironmentFlags");   // 0x007f9bbc; 0x007f9c50; 0x00614048
        if (!t3dTranslateZonesToRegionEnvironmentFlags) { fdebug("GFXDLL: Unable to GetProcAddress for t3dTranslateZonesToRegionEnvironmentFlags\n"); return -1; }   // 0x00564b10; 0x007f9bbc; 0x00613ff8
        _imp__t3dUndefineBMInfo = pGP(g_hGfxDLL, "t3dUndefineBMInfo");   // 0x007f9bc0; 0x007f9c50; 0x00613fe4
        if (!_imp__t3dUndefineBMInfo) { fdebug("GFXDLL: Unable to GetProcAddress for t3dUndefineBMInfo\n"); return -1; }   // 0x00564b10; 0x007f9bc0; 0x00613fac
        t3dUndefineParticleCloud = pGP(g_hGfxDLL, "t3dUndefineParticleCloud");   // 0x007f9bc4; 0x007f9c50; 0x00613f90
        if (!t3dUndefineParticleCloud) { fdebug("GFXDLL: Unable to GetProcAddress for t3dUndefineParticleCloud\n"); return -1; }   // 0x00564b10; 0x007f9bc4; 0x00613f50
        t3dUpdateDisplay = pGP(g_hGfxDLL, "t3dUpdateDisplay");   // 0x007f9bc8; 0x007f9c50; 0x00613f3c
        if (!t3dUpdateDisplay) { fdebug("GFXDLL: Unable to GetProcAddress for t3dUpdateDisplay\n"); return -1; }   // 0x00564b10; 0x007f9bc8; 0x00613f04
        t3dUpdateTouchedRegions = pGP(g_hGfxDLL, "t3dUpdateTouchedRegions");   // 0x007f9bcc; 0x007f9c50; 0x00613eec
        if (!t3dUpdateTouchedRegions) { fdebug("GFXDLL: Unable to GetProcAddress for t3dUpdateTouchedRegions\n"); return -1; }   // 0x00564b10; 0x007f9bcc; 0x00613eac
        return 0;
    }
    fdebug("Unable to load %s (%d)\n", dllName, GetLastError()); // 0x00564b10; 0x005e314c; 0x00613e94
    return -1;
}
