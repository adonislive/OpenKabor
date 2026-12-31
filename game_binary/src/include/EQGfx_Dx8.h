// EQGfx_Dx8.h -- the graphics DLL's exports, by name. WinMain reads the DLL's file name from the ini key
// "UseGfxDLL" (default "EQGfx_Dx8.DLL", the strings at 0x0062631c / 0x0062632c in EQ_Character_data.cpp) and passes it to
// Init_EQGfx_Dx8 (0x0054999c). That function loads the DLL into g_hGfxDLL with LoadLibraryA and fills each pointer below
// with GetProcAddress(g_hGfxDLL, "<export name>"), reporting "GFXDLL: Unable to GetProcAddress for <name>" when one is
// missing; Init_EQGfx_Dx8_turnoff (0x005493e8) sets them back to 0.
// Names: each pointer is named for the export name the loader asks for (the strings are in CEverQuest_data.cpp). Two are
// exported with a leading '_' (_t3dComputeActorDefinitionBoundingRadius, _t3dDefineParticleCloud) and are named
// without it. 254 of the 287 names are also symbols in Mac's eqmac.exe (with C's leading '_', such as _t3dCreateWorld).
// The pointers are #define aliases: the link names stay g_0x..., so no link fact changes, and their declarations
// are at the end, one per pointer. "import slot": the loader writes the pointer as _imp__g_0x... and its callers
// declare it as an extern "C" __declspec(dllimport) function. At the end are the two records t3dSetRadialFloraObjectList
// takes and the colour t3dDeferLine / t3dDeferQuad take. Adding or removing a type here can renumber the compiler's $T names in every includer (rdplib.h's note);
// src/link_facts/scope_tables.txt pins some of them.
#ifndef EQGFX_DX8_H
#define EQGFX_DX8_H

// The DLL's module handle: Init_EQGfx_Dx8's LoadLibraryA result. Named from the ini key "UseGfxDLL" and the "GFXDLL:"
// messages; no name for it in Zeal, MMOBUGS or Mac's symbols.
#define g_hGfxDLL                                                    g_0x007f9c50   // 0x007F9C50  int

// The exports, in address order.
#define GetDataAddresses                                             g_0x007f97d4   // 0x007F97D4  import slot
#define GetDetailPaletteInfo                                         g_0x007f97d8   // 0x007F97D8
#define t3dComputeActorDefinitionBoundingRadius                      g_0x007f97dc   // 0x007F97DC  (export name _t3dComputeActorDefinitionBoundingRadius)
#define t3dDefineParticleCloud                                       g_0x007f97e0   // 0x007F97E0  import slot  (export name _t3dDefineParticleCloud)
#define GetCpuSpeed2                                                 g_0x007f97e4   // 0x007F97E4
#define GetCpuSpeed3                                                 g_0x007f97e8   // 0x007F97E8
#define s3dAttachSkinToHierarchicalSprite                            g_0x007f97ec   // 0x007F97EC
#define s3dCollideActorWithWorld                                     g_0x007f97f0   // 0x007F97F0
#define s3dCollideActorWithWorldAlongUnitDirection                   g_0x007f97f4   // 0x007F97F4
#define s3dCollideSphereWithWorld                                    g_0x007f97f8   // 0x007F97F8  import slot
#define s3dCollideRaySegmentWithWorld                                g_0x007f97fc   // 0x007F97FC
#define s3dCreateDMSprite                                            g_0x007f9800   // 0x007F9800
#define s3dCreateFontTexture                                         g_0x007f9804   // 0x007F9804
#define s3dCreateStringSprite                                        g_0x007f9808   // 0x007F9808
#define s3dDestroyDMSprite                                           g_0x007f980c   // 0x007F980C
#define s3dDestroyFontTexture                                        g_0x007f9810   // 0x007F9810
#define s3dDestroyStringSprite                                       g_0x007f9814   // 0x007F9814
#define s3dDetachSkinFromHierarchicalSprite                          g_0x007f9818   // 0x007F9818
#define s3dDisableActorDupRemoval                                    g_0x007f981c   // 0x007F981C
#define s3dDuplicateDMSprite                                         g_0x007f9820   // 0x007F9820
#define s3dDuplicateMaterialPalette                                  g_0x007f9824   // 0x007F9824  import slot
#define s3dEnableActorDupRemoval                                     g_0x007f9828   // 0x007F9828
#define s3dGetActorScaledAmbient                                     g_0x007f982c   // 0x007F982C
#define s3dGetDMSpriteDefinition                                     g_0x007f9830   // 0x007F9830
#define s3dGetDMSpriteMaterialPalette                                g_0x007f9834   // 0x007F9834  import slot
#define s3dGetMaterialPaletteEntry                                   g_0x007f9838   // 0x007F9838
#define s3dGetNumMaterialPaletteEntries                              g_0x007f983c   // 0x007F983C  import slot
#define s3dGetNumObsoleteObjects                                     g_0x007f9840   // 0x007F9840
#define s3dGetNumSkinsAttachedToHierarchicalSprite                   g_0x007f9844   // 0x007F9844  import slot
#define s3dGetSkinAttachedToHierarchicalSprite                       g_0x007f9848   // 0x007F9848  import slot
#define s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex  g_0x007f984c   // 0x007F984C  import slot
#define s3dGetWorldVisibleActorList                                  g_0x007f9850   // 0x007F9850
#define s3dParsePatchLighting                                        g_0x007f9854   // 0x007F9854
#define s3dPickObjectOnScreen                                        g_0x007f9858   // 0x007F9858
#define s3dRaySegmentHitsWorldSolid                                  g_0x007f985c   // 0x007F985C
#define s3dSetCameraActorYon                                         g_0x007f9860   // 0x007F9860
#define s3dSetDMSpriteConstantAmbient                                g_0x007f9864   // 0x007F9864  import slot
#define s3dSetDMSpriteMaterialPalette                                g_0x007f9868   // 0x007F9868
#define s3dSetDynamicLOD                                             g_0x007f986c   // 0x007F986C
#define s3dSetMaterialPaletteEntry                                   g_0x007f9870   // 0x007F9870
#define s3dSetMaterialPaletteEntryTint                               g_0x007f9874   // 0x007F9874
#define s3dSetPrecalcLighting                                        g_0x007f9878   // 0x007F9878
#define s3dSetStringSpriteMaxScaleFactor                             g_0x007f987c   // 0x007F987C
#define s3dSetStringSpriteTint                                       g_0x007f9880   // 0x007F9880
#define s3dSetStringSpriteYonClip                                    g_0x007f9884   // 0x007F9884
#define s3dSetWorldSpecialAmbient                                    g_0x007f9888   // 0x007F9888
#define t3dAddDirectionalLightToRegion                               g_0x007f988c   // 0x007F988C
#define t3dAngleArcTangentFloat                                      g_0x007f9890   // 0x007F9890
#define t3dBindParticleCloudSpawn                                    g_0x007f9894   // 0x007F9894
#define t3dBindPointLightToDMSprite                                  g_0x007f9898   // 0x007F9898
#define t3dCalculateAccurateCoefficientsFromHeadingPitchRoll         g_0x007f989c   // 0x007F989C
#define t3dChangeDeviceResolution                                    g_0x007f98a0   // 0x007F98A0
#define t3dCleanUpLibrary                                            g_0x007f98a4   // 0x007F98A4
#define t3dClearDisplayBuffers                                       g_0x007f98a8   // 0x007F98A8
#define t3dClearRenderToBlack                                        g_0x007f98ac   // 0x007F98AC
#define t3dCreate3DSprite                                            g_0x007f98b0   // 0x007F98B0
#define t3dCreateActorEx                                             g_0x007f98b4   // 0x007F98B4
#define t3dCreateCamera                                              g_0x007f98b8   // 0x007F98B8
#define t3dCreateDirectionalLight                                    g_0x007f98bc   // 0x007F98BC
#define t3dCreateHierarchicalSprite                                  g_0x007f98c0   // 0x007F98C0
#define t3dCreateLight                                               g_0x007f98c4   // 0x007F98C4
#define t3dCreatePalette                                             g_0x007f98c8   // 0x007F98C8
#define t3dCreateParticleCloud                                       g_0x007f98cc   // 0x007F98CC  import slot
#define t3dCreatePointLightEx                                        g_0x007f98d0   // 0x007F98D0
#define t3dCreateRenderContext                                       g_0x007f98d4   // 0x007F98D4
#define t3dCreateSphere                                              g_0x007f98d8   // 0x007F98D8
#define t3dCreateWorld                                               g_0x007f98dc   // 0x007F98DC
#define t3dDagFadeToNewTrack                                         g_0x007f98e0   // 0x007F98E0
#define t3dDagHasPendingTrack                                        g_0x007f98e4   // 0x007F98E4
#define t3dDefer2DQuad                                               g_0x007f98e8   // 0x007F98E8
#define t3dDeferLine                                                 g_0x007f98ec   // 0x007F98EC  import slot
#define t3dDeferRect                                                 g_0x007f98f0   // 0x007F98F0
#define t3dDeferQuad                                                 g_0x007f98f4   // 0x007F98F4  import slot
#define t3dDeferQuadTex                                              g_0x007f98f8   // 0x007F98F8
#define t3dDeferLineC                                                g_0x007f98fc   // 0x007F98FC
#define t3dDeferRectC                                                g_0x007f9900   // 0x007F9900
#define t3dDeferQuadC                                                g_0x007f9904   // 0x007F9904
#define t3dDeferQuadTexC                                             g_0x007f9908   // 0x007F9908
#define t3dClearDeferred2DItems                                      g_0x007f990c   // 0x007F990C
#define t3dCreateFont                                                g_0x007f9910   // 0x007F9910  import slot
#define t3dGetCharWidths                                             g_0x007f9914   // 0x007F9914
#define t3dDestroyFont                                               g_0x007f9918   // 0x007F9918
#define t3dDeferTextA                                                g_0x007f991c   // 0x007F991C  import slot
#define t3dDeferTextW                                                g_0x007f9920   // 0x007F9920
#define t3dDeferTextOnOverlayW                                       g_0x007f9924   // 0x007F9924
#define t3dSetRadialFloraObjectList                                  g_0x007f9928   // 0x007F9928
#define t3dSetRadialFloraCenter                                      g_0x007f992c   // 0x007F992C
#define t3dSetRadialFloraRadius                                      g_0x007f9930   // 0x007F9930
#define t3dDefineAI                                                  g_0x007f9934   // 0x007F9934  import slot
#define t3dDefineBMInfo                                              g_0x007f9938   // 0x007F9938
#define t3dShareBMInfo                                               g_0x007f993c   // 0x007F993C
#define t3dUnshareBMInfo                                             g_0x007f9940   // 0x007F9940
#define t3dDefineLight                                               g_0x007f9944   // 0x007F9944  import slot
#define t3dDestroy3DSprite                                           g_0x007f9948   // 0x007F9948
#define t3dDestroyActor                                              g_0x007f994c   // 0x007F994C
#define t3dDestroyCamera                                             g_0x007f9950   // 0x007F9950
#define t3dDestroyHierarchicalSprite                                 g_0x007f9954   // 0x007F9954
#define t3dDestroyPalette                                            g_0x007f9958   // 0x007F9958
#define t3dDestroyParticleCloud                                      g_0x007f995c   // 0x007F995C  import slot
#define t3dDestroyPointLight                                         g_0x007f9960   // 0x007F9960
#define t3dDestroyRenderContext                                      g_0x007f9964   // 0x007F9964
#define t3dDestroySphere                                             g_0x007f9968   // 0x007F9968
#define t3dDestroyVolume                                             g_0x007f996c   // 0x007F996C
#define t3dDestroyWorld                                              g_0x007f9970   // 0x007F9970
#define t3dDeviceSupportsResolution                                  g_0x007f9974   // 0x007F9974
#define t3dDuplicateHierarchicalSprite                               g_0x007f9978   // 0x007F9978
#define t3dEnableAutoMipMapping                                      g_0x007f997c   // 0x007F997C
#define t3dEnumDevices                                               g_0x007f9980   // 0x007F9980
#define t3dFastFileFinish                                            g_0x007f9984   // 0x007F9984
#define t3dFastFileInit                                              g_0x007f9988   // 0x007F9988
#define t3dFloatCosine                                               g_0x007f998c   // 0x007F998C
#define t3dFloatFastCosine                                           g_0x007f9990   // 0x007F9990
#define t3dFloatFastSine                                             g_0x007f9994   // 0x007F9994
#define t3dFloatSine                                                 g_0x007f9998   // 0x007F9998
#define t3dFloatSqrt                                                 g_0x007f999c   // 0x007F999C
#define t3dFlushWorld                                                g_0x007f99a0   // 0x007F99A0
#define t3dFPSEnable                                                 g_0x007f99a4   // 0x007F99A4
#define t3dFreeMemory                                                g_0x007f99a8   // 0x007F99A8
#define t3dFreeReferenceList                                         g_0x007f99ac   // 0x007F99AC
#define t3dGetActorCollisionVolume                                   g_0x007f99b0   // 0x007F99B0
#define t3dGetActorCollisionVolumeType                               g_0x007f99b4   // 0x007F99B4
#define t3dGetActorDefinition                                        g_0x007f99b8   // 0x007F99B8
#define t3dGetActorDefinitionDefaultInstance                         g_0x007f99bc   // 0x007F99BC
#define t3dGetActorDefinitionNumActions                              g_0x007f99c0   // 0x007F99C0
#define t3dGetActorDefinitionNumLevelsOfDetail                       g_0x007f99c4   // 0x007F99C4
#define t3dGetActorLocation                                          g_0x007f99c8   // 0x007F99C8
#define t3dGetActorSprite                                            g_0x007f99cc   // 0x007F99CC
#define t3dGetActorUserData                                          g_0x007f99d0   // 0x007F99D0
#define t3dGetCameraLocation                                         g_0x007f99d4   // 0x007F99D4
#define t3dGetCameraRenderBufferHeight                               g_0x007f99d8   // 0x007F99D8
#define t3dGetCameraRenderBufferWidth                                g_0x007f99dc   // 0x007F99DC
#define t3dGetCameraYon                                              g_0x007f99e0   // 0x007F99E0
#define t3dGetCPUName                                                g_0x007f99e4   // 0x007F99E4
#define t3dGetCPUSpeed                                               g_0x007f99e8   // 0x007F99E8
#define t3dGetCurrentDagFrameTransform                               g_0x007f99ec   // 0x007F99EC
#define t3dGetCurrentDagObjectToWorldTransform                       g_0x007f99f0   // 0x007F99F0
#define t3dGetDagNumCycles                                           g_0x007f99f4   // 0x007F99F4  import slot
#define t3dGetDagPendingNumCycles                                    g_0x007f99f8   // 0x007F99F8  import slot
#define t3dGetDagSprite                                              g_0x007f99fc   // 0x007F99FC  import slot
#define t3dGetDagTrack                                               g_0x007f9a00   // 0x007F9A00  import slot
#define t3dGetHierarchicalSpriteCollisionVolume                      g_0x007f9a04   // 0x007F9A04
#define t3dGetHierarchicalSpriteDagByIndex                           g_0x007f9a08   // 0x007F9A08  import slot
#define t3dGetHierarchicalSpriteDagByName                            g_0x007f9a0c   // 0x007F9A0C  import slot
#define t3dGetHierarchicalSpriteDefinition                           g_0x007f9a10   // 0x007F9A10
#define t3dGetHierarchicalSpriteDefinitionBoundingRadius             g_0x007f9a14   // 0x007F9A14
#define t3dGetHierarchicalSpriteDefinitionDefaultInstance            g_0x007f9a18   // 0x007F9A18
#define t3dGetHierarchicalSpriteDefinitionNumDags                    g_0x007f9a1c   // 0x007F9A1C
#define t3dGetObjectTag                                              g_0x007f9a20   // 0x007F9A20  import slot
#define t3dGetPointerFromDictionary                                  g_0x007f9a24   // 0x007F9A24  import slot
#define t3dGetPointLightXYZ                                          g_0x007f9a28   // 0x007F9A28
#define t3dGetRegionFromWorldAndXYZ                                  g_0x007f9a2c   // 0x007F9A2C  import slot
#define t3dGetRegionNumberFromWorldAndXYZ                            g_0x007f9a30   // 0x007F9A30
#define t3dGetScaledActorBoundingRadius                              g_0x007f9a34   // 0x007F9A34
#define t3dGetSphereRadius                                           g_0x007f9a38   // 0x007F9A38
#define t3dGetTrackDefaultUpdateInterval                             g_0x007f9a3c   // 0x007F9A3C
#define t3dGetTrackDefinition                                        g_0x007f9a40   // 0x007F9A40  import slot
#define t3dGetTrackDefinitionTransformation                          g_0x007f9a44   // 0x007F9A44  import slot
#define t3dGetTrackNumFrames                                         g_0x007f9a48   // 0x007F9A48  import slot
#define t3dGetWorldNumRegions                                        g_0x007f9a4c   // 0x007F9A4C
#define t3dGetWorldTime                                              g_0x007f9a50   // 0x007F9A50
#define t3dGetZonesContainingWorldXYZPosition                        g_0x007f9a54   // 0x007F9A54
#define t3dGetZoneUserData                                           g_0x007f9a58   // 0x007F9A58
#define t3dHierarchicalSpriteUpdateAllTransformations                g_0x007f9a5c   // 0x007F9A5C
#define t3dInitializeDevice                                          g_0x007f9a60   // 0x007F9A60
#define t3dSetCensorship                                             g_0x007f9a64   // 0x007F9A64
#define t3dInitializeLibrary                                         g_0x007f9a68   // 0x007F9A68
#define t3dInitReferenceList                                         g_0x007f9a6c   // 0x007F9A6C
#define t3dInitSky                                                   g_0x007f9a70   // 0x007F9A70
#define t3dIsActorInvisible                                          g_0x007f9a74   // 0x007F9A74
#define t3dIsHierarchicalSpriteValid                                 g_0x007f9a78   // 0x007F9A78
#define t3dOverlayApply                                              g_0x007f9a7c   // 0x007F9A7C
#define t3dOverlayClear                                              g_0x007f9a80   // 0x007F9A80
#define t3dOverlayClearArea                                          g_0x007f9a84   // 0x007F9A84
#define t3dOverlayCreate                                             g_0x007f9a88   // 0x007F9A88
#define t3dOverlayDestroy                                            g_0x007f9a8c   // 0x007F9A8C
#define t3dOverlayLock                                               g_0x007f9a90   // 0x007F9A90
#define t3dOverlayOpen                                               g_0x007f9a94   // 0x007F9A94
#define t3dOverlayUnlock                                             g_0x007f9a98   // 0x007F9A98
#define t3dParseReadWorldWithPalette                                 g_0x007f9a9c   // 0x007F9A9C
#define t3dReinitializeDevice                                        g_0x007f9aa0   // 0x007F9AA0
#define t3dReleaseDevice                                             g_0x007f9aa4   // 0x007F9AA4
#define t3dRenderPartialScene                                        g_0x007f9aa8   // 0x007F9AA8
#define t3dRestartDagFromThisTime                                    g_0x007f9aac   // 0x007F9AAC
#define t3dScreenCapture                                             g_0x007f9ab0   // 0x007F9AB0
#define t3dSet2DSpriteCurrentFrame                                   g_0x007f9ab4   // 0x007F9AB4
#define t3dSetActorBoundingRadius                                    g_0x007f9ab8   // 0x007F9AB8
#define t3dSetActorCollisionVolume                                   g_0x007f9abc   // 0x007F9ABC  import slot
#define t3dSetActorInvisible                                         g_0x007f9ac0   // 0x007F9AC0  import slot
#define t3dSetActorLocation                                          g_0x007f9ac4   // 0x007F9AC4  import slot
#define t3dSetActorScaleFactor                                       g_0x007f9ac8   // 0x007F9AC8
#define t3dSetActorSprite                                            g_0x007f9acc   // 0x007F9ACC  import slot
#define t3dSetActorSurfacePitchType                                  g_0x007f9ad0   // 0x007F9AD0
#define t3dSetActorUserData                                          g_0x007f9ad4   // 0x007F9AD4
#define t3dSetBlitSpriteTint                                         g_0x007f9ad8   // 0x007F9AD8
#define t3dSetCameraAssociatedActor                                  g_0x007f9adc   // 0x007F9ADC
#define t3dSetCameraLens                                             g_0x007f9ae0   // 0x007F9AE0
#define t3dSetCameraLocation                                         g_0x007f9ae4   // 0x007F9AE4  import slot
#define t3dSetCameraRenderWindow                                     g_0x007f9ae8   // 0x007F9AE8
#define t3dSetColorKey                                               g_0x007f9aec   // 0x007F9AEC
#define t3dSetCurrentDagFrameTransformation                          g_0x007f9af0   // 0x007F9AF0
#define t3dSetDagInterpolate                                         g_0x007f9af4   // 0x007F9AF4  import slot
#define t3dSetDagOneCycle                                            g_0x007f9af8   // 0x007F9AF8  import slot
#define t3dSetDagPendingInterpolate                                  g_0x007f9afc   // 0x007F9AFC
#define t3dSetDagPendingOneCycle                                     g_0x007f9b00   // 0x007F9B00
#define t3dSetDagPendingReverse                                      g_0x007f9b04   // 0x007F9B04
#define t3dSetDagPendingSpeed                                        g_0x007f9b08   // 0x007F9B08
#define t3dSetDagReverse                                             g_0x007f9b0c   // 0x007F9B0C
#define t3dSetDagSpeed                                               g_0x007f9b10   // 0x007F9B10
#define t3dSetDagSprite                                              g_0x007f9b14   // 0x007F9B14
#define t3dGetDagDynamic                                             g_0x007f9b18   // 0x007F9B18
#define t3dSetDagDynamic                                             g_0x007f9b1c   // 0x007F9B1C  import slot
#define t3dSetDagTrack                                               g_0x007f9b20   // 0x007F9B20
#define t3dSetDirectionalLightDynamicSceneInfluenceFlag              g_0x007f9b24   // 0x007F9B24
#define t3dSetDirectionalLightNormal                                 g_0x007f9b28   // 0x007F9B28
#define t3dSetDirectionalLightStaticSceneInfluenceFlag               g_0x007f9b2c   // 0x007F9B2C
#define t3dSetFog                                                    g_0x007f9b30   // 0x007F9B30
#define t3dSetGammaLevel                                             g_0x007f9b34   // 0x007F9B34
#define t3dSetHierarchicalSpriteDefinitionBoundingRadius             g_0x007f9b38   // 0x007F9B38
#define t3dSetHierarchicalSpriteUserFrameControl                     g_0x007f9b3c   // 0x007F9B3C
#define t3dSetLightDefinitionColorIntensityList                      g_0x007f9b40   // 0x007F9B40  import slot
#define t3dSetPCloudBlitsprite                                       g_0x007f9b44   // 0x007F9B44
#define t3dSetPCloudColor                                            g_0x007f9b48   // 0x007F9B48
#define t3dSetPCloudDensityMultiplier                                g_0x007f9b4c   // 0x007F9B4C
#define t3dSetPCloudDensityMultiplierAndRecalc                       g_0x007f9b50   // 0x007F9B50
#define t3dSetPCloudDuration                                         g_0x007f9b54   // 0x007F9B54
#define t3dSetPCloudGravity                                          g_0x007f9b58   // 0x007F9B58
#define t3dSetPCloudSpawnAngle                                       g_0x007f9b5c   // 0x007F9B5C
#define t3dSetPCloudSpawnLifespan                                    g_0x007f9b60   // 0x007F9B60
#define t3dSetPCloudSpawnNormal                                      g_0x007f9b64   // 0x007F9B64
#define t3dSetPCloudSpawnRadius                                      g_0x007f9b68   // 0x007F9B68
#define t3dSetPCloudSpawnRate                                        g_0x007f9b6c   // 0x007F9B6C
#define t3dSetPCloudSpawnScale                                       g_0x007f9b70   // 0x007F9B70
#define t3dSetPCloudSpawnVelocity                                    g_0x007f9b74   // 0x007F9B74
#define t3dSetPointLightDynamicSceneInfluenceFlag                    g_0x007f9b78   // 0x007F9B78
#define t3dSetPointLightRadiusOfInfluence                            g_0x007f9b7c   // 0x007F9B7C
#define t3dSetPointLightStaticSceneInfluenceFlag                     g_0x007f9b80   // 0x007F9B80
#define t3dSetPointLightXYZ                                          g_0x007f9b84   // 0x007F9B84
#define t3dSetRainColor                                              g_0x007f9b88   // 0x007F9B88
#define t3dSetRenderContextMMXEnabled                                g_0x007f9b8c   // 0x007F9B8C
#define t3dSetRenderContextRGBModel                                  g_0x007f9b90   // 0x007F9B90
#define t3dSetRenderContextTransparentPen                            g_0x007f9b94   // 0x007F9B94
#define t3dSetRenderContextUserDefinedRenderMethod                   g_0x007f9b98   // 0x007F9B98  import slot
#define t3dSetRenderContextZBuffering                                g_0x007f9b9c   // 0x007F9B9C
#define t3dSetSky                                                    g_0x007f9ba0   // 0x007F9BA0
#define t3dSetSkyDualLayer                                           g_0x007f9ba4   // 0x007F9BA4
#define t3dSetTrackDefinitionTransformation                          g_0x007f9ba8   // 0x007F9BA8  import slot
#define t3dSetWorldKeepTexturePalettes                               g_0x007f9bac   // 0x007F9BAC
#define t3dSetWorldTime                                              g_0x007f9bb0   // 0x007F9BB0
#define t3dStopPCloudAndAutoDestroy                                  g_0x007f9bb4   // 0x007F9BB4
#define t3dSwitchMode                                                g_0x007f9bb8   // 0x007F9BB8
#define t3dTranslateZonesToRegionEnvironmentFlags                    g_0x007f9bbc   // 0x007F9BBC
#define t3dUndefineBMInfo                                            g_0x007f9bc0   // 0x007F9BC0  import slot
#define t3dUndefineParticleCloud                                     g_0x007f9bc4   // 0x007F9BC4
#define t3dUpdateDisplay                                             g_0x007f9bc8   // 0x007F9BC8
#define t3dUpdateTouchedRegions                                      g_0x007f9bcc   // 0x007F9BCC
#define t3dSetDebugRenderFlags                                       g_0x007f9bd0   // 0x007F9BD0
#define t3dSaveCachedWorld                                           g_0x007f9bd4   // 0x007F9BD4
#define t3dLoadCachedWorld                                           g_0x007f9bd8   // 0x007F9BD8
#define t3dWorldLoadOptimization                                     g_0x007f9bdc   // 0x007F9BDC
#define t3dGetModeCount                                              g_0x007f9be0   // 0x007F9BE0
#define t3dGetModeInfo                                               g_0x007f9be4   // 0x007F9BE4
#define t3dSetMode                                                   g_0x007f9be8   // 0x007F9BE8
#define t3dInitFontManager                                           g_0x007f9bec   // 0x007F9BEC
#define t3dDestroyFontManager                                        g_0x007f9bf0   // 0x007F9BF0
#define t3dSetCurrentLanguage                                        g_0x007f9bf4   // 0x007F9BF4
#define t3dDeferCachedTextW                                          g_0x007f9bf8   // 0x007F9BF8
#define t3dGetCachedTextExtentW                                      g_0x007f9bfc   // 0x007F9BFC
#define t3dGetCachedFontWidth                                        g_0x007f9c00   // 0x007F9C00
#define t3dGetCachedFontName                                         g_0x007f9c04   // 0x007F9C04
#define t3dGetCachedFontHeight                                       g_0x007f9c08   // 0x007F9C08
#define t3dGetCachedFontKerning                                      g_0x007f9c0c   // 0x007F9C0C
#define t3dCachedFontFillIndexArray                                  g_0x007f9c10   // 0x007F9C10
#define t3dParticleSystemCreate                                      g_0x007f9c14   // 0x007F9C14
#define t3dParticleSystemDestroy                                     g_0x007f9c18   // 0x007F9C18
#define t3dParticleSystemAddEmitterDef                               g_0x007f9c1c   // 0x007F9C1C
#define t3dParticleSystemCondenseEmitterDef                          g_0x007f9c20   // 0x007F9C20
#define t3dParticleSystemAppendEmitterDefDataFile                    g_0x007f9c24   // 0x007F9C24
#define t3dParticleSystemSaveEmitterDefDataFile                      g_0x007f9c28   // 0x007F9C28
#define t3dParticleSystemReleaseTexture                              g_0x007f9c2c   // 0x007F9C2C
#define t3dParticleSystemCreateEmitter                               g_0x007f9c30   // 0x007F9C30  import slot
#define t3dParticleSystemReplaceEmitterBinding                       g_0x007f9c34   // 0x007F9C34
#define t3dParticleSystemDestroyEmitter                              g_0x007f9c38   // 0x007F9C38
#define t3dParticleSystemDestroyBoundEmitters                        g_0x007f9c3c   // 0x007F9C3C
#define t3dParticleSystemDestroyTaggedEmitters                       g_0x007f9c40   // 0x007F9C40
#define t3dParticleSystemEmitterDefCount                             g_0x007f9c44   // 0x007F9C44
#define t3dParticleSystemEmitterDefData                              g_0x007f9c48   // 0x007F9C48  import slot
#define t3dParticleSystemSetNearClipPlane                            g_0x007f9c4c   // 0x007F9C4C

// The import slots by their own names: the loader writes these 44 pointers as _imp__g_0x... (callers that declare them
// as dllimport functions use the names above). _imp__<name> is the C spelling of the linker's __imp__<name>.
#define _imp__GetDataAddresses                                       _imp__g_0x007f97d4   // 0x007F97D4
#define _imp__t3dDefineParticleCloud                                 _imp__g_0x007f97e0   // 0x007F97E0
#define _imp__s3dCollideSphereWithWorld                              _imp__g_0x007f97f8   // 0x007F97F8
#define _imp__s3dDuplicateMaterialPalette                            _imp__g_0x007f9824   // 0x007F9824
#define _imp__s3dGetDMSpriteMaterialPalette                          _imp__g_0x007f9834   // 0x007F9834
#define _imp__s3dGetNumMaterialPaletteEntries                        _imp__g_0x007f983c   // 0x007F983C
#define _imp__s3dGetNumSkinsAttachedToHierarchicalSprite             _imp__g_0x007f9844   // 0x007F9844
#define _imp__s3dGetSkinAttachedToHierarchicalSprite                 _imp__g_0x007f9848   // 0x007F9848
#define _imp__s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex _imp__g_0x007f984c   // 0x007F984C
#define _imp__s3dSetDMSpriteConstantAmbient                          _imp__g_0x007f9864   // 0x007F9864
#define _imp__t3dCreateParticleCloud                                 _imp__g_0x007f98cc   // 0x007F98CC
#define _imp__t3dDeferLine                                           _imp__g_0x007f98ec   // 0x007F98EC
#define _imp__t3dDeferQuad                                           _imp__g_0x007f98f4   // 0x007F98F4
#define _imp__t3dCreateFont                                          _imp__g_0x007f9910   // 0x007F9910
#define _imp__t3dDeferTextA                                          _imp__g_0x007f991c   // 0x007F991C
#define _imp__t3dDefineAI                                            _imp__g_0x007f9934   // 0x007F9934
#define _imp__t3dDefineLight                                         _imp__g_0x007f9944   // 0x007F9944
#define _imp__t3dDestroyParticleCloud                                _imp__g_0x007f995c   // 0x007F995C
#define _imp__t3dGetDagNumCycles                                     _imp__g_0x007f99f4   // 0x007F99F4
#define _imp__t3dGetDagPendingNumCycles                              _imp__g_0x007f99f8   // 0x007F99F8
#define _imp__t3dGetDagSprite                                        _imp__g_0x007f99fc   // 0x007F99FC
#define _imp__t3dGetDagTrack                                         _imp__g_0x007f9a00   // 0x007F9A00
#define _imp__t3dGetHierarchicalSpriteDagByIndex                     _imp__g_0x007f9a08   // 0x007F9A08
#define _imp__t3dGetHierarchicalSpriteDagByName                      _imp__g_0x007f9a0c   // 0x007F9A0C
#define _imp__t3dGetObjectTag                                        _imp__g_0x007f9a20   // 0x007F9A20
#define _imp__t3dGetPointerFromDictionary                            _imp__g_0x007f9a24   // 0x007F9A24
#define _imp__t3dGetRegionFromWorldAndXYZ                            _imp__g_0x007f9a2c   // 0x007F9A2C
#define _imp__t3dGetTrackDefinition                                  _imp__g_0x007f9a40   // 0x007F9A40
#define _imp__t3dGetTrackDefinitionTransformation                    _imp__g_0x007f9a44   // 0x007F9A44
#define _imp__t3dGetTrackNumFrames                                   _imp__g_0x007f9a48   // 0x007F9A48
#define _imp__t3dSetActorCollisionVolume                             _imp__g_0x007f9abc   // 0x007F9ABC
#define _imp__t3dSetActorInvisible                                   _imp__g_0x007f9ac0   // 0x007F9AC0
#define _imp__t3dSetActorLocation                                    _imp__g_0x007f9ac4   // 0x007F9AC4
#define _imp__t3dSetActorSprite                                      _imp__g_0x007f9acc   // 0x007F9ACC
#define _imp__t3dSetCameraLocation                                   _imp__g_0x007f9ae4   // 0x007F9AE4
#define _imp__t3dSetDagInterpolate                                   _imp__g_0x007f9af4   // 0x007F9AF4
#define _imp__t3dSetDagOneCycle                                      _imp__g_0x007f9af8   // 0x007F9AF8
#define _imp__t3dSetDagDynamic                                       _imp__g_0x007f9b1c   // 0x007F9B1C
#define _imp__t3dSetLightDefinitionColorIntensityList                _imp__g_0x007f9b40   // 0x007F9B40
#define _imp__t3dSetRenderContextUserDefinedRenderMethod             _imp__g_0x007f9b98   // 0x007F9B98
#define _imp__t3dSetTrackDefinitionTransformation                    _imp__g_0x007f9ba8   // 0x007F9BA8
#define _imp__t3dUndefineBMInfo                                      _imp__g_0x007f9bc0   // 0x007F9BC0
#define _imp__t3dParticleSystemCreateEmitter                         _imp__g_0x007f9c30   // 0x007F9C30
#define _imp__t3dParticleSystemEmitterDefData                        _imp__g_0x007f9c48   // 0x007F9C48

// The records t3dSetRadialFloraObjectList (0x007F9928) takes. CDisplay::loadGrassObjects builds them in g_GrassObjects
// (EQMisc.h) from the zone's grass file records. Named from the export; the members as the loader fills them.
struct RadialFloraPoint { float x, y, z; };
struct RadialFloraObject {     // 0x34 bytes
    RadialFloraPoint a, b;     // +0x00, +0x0C  the file record's two points
    RadialFloraPoint c, d;     // +0x18, +0x24  the same two points, z raised by the record's height
    int n;                     // +0x30  the file record's number
};

// The colour t3dDeferLine and t3dDeferQuad take by value: a dword with blue in the low byte and alpha in the high one.
// Our code's name for it (EQ_LoadingS_draw). Passed as this struct, VC6 pushes it before the vertex address, as the
// original does; passed as an int it schedules that push later (measured).
struct ARGB { unsigned char b, g, r, a; };

// Each pointer's type, one declaration each: the form our callers use, settled from what they pass and use. An import
// slot is declared both ways its callers spell it: the dllimport function g_0x... and the slot _imp__g_0x... (one link
// name, __imp__g_0x...); a declaration a file does not use emits nothing. Not here: t3dDeferCachedTextW,
// t3dGetCachedTextExtentW and t3dParticleSystemCreateEmitter (they take CXStr / CXRect_d02 / Vec3 by value, types their
// callers define), and the pointers nothing calls. The loader and turnoff write the slots as raw ints and define
// EQGFX_DX8_NO_DECLARATIONS first.
#ifndef EQGFX_DX8_NO_DECLARATIONS
struct ReferenceList;
struct T3D_RGB;
extern "C" void (__cdecl *g_0x007f97dc)(int, float*);   // t3dComputeActorDefinitionBoundingRadius
extern "C" __declspec(dllimport) int __cdecl g_0x007f97e0(int, const char*, int, int, int, float, float*, int, int, int, int, float*, float*, float*, float, float, int, float, int, float, unsigned char*, int);   // t3dDefineParticleCloud
extern "C" int (__cdecl *_imp__g_0x007f97e0)(int, const char*, int, int, int, float, float*, int, int, int, int, float*, float*, float*, float, float, int, float, int, float, unsigned char*, int);   // t3dDefineParticleCloud: its slot
extern "C" int (__cdecl *g_0x007f97e4)();   // GetCpuSpeed2
extern "C" int (__cdecl *g_0x007f97e8)();   // GetCpuSpeed3
extern "C" int (__cdecl *g_0x007f97ec)(int, int, int);   // s3dAttachSkinToHierarchicalSprite
extern "C" int (__cdecl *g_0x007f97f0)(int, int, int, float*, int, int, void*, float*, float*, float*, int);   // s3dCollideActorWithWorld
extern "C" int (__cdecl *g_0x007f97f4)(int, int, int, float*, float, int, int, void*, float*, float*, void*);   // s3dCollideActorWithWorldAlongUnitDirection
extern "C" __declspec(dllimport) int __cdecl g_0x007f97f8(int, int, float*, float*, float, int, int, int, float*, float*, float*, int);   // s3dCollideSphereWithWorld
extern "C" int (__cdecl *_imp__g_0x007f97f8)(int, int, float*, float*, float, int, int, int, float*, float*, float*, int);   // s3dCollideSphereWithWorld: its slot
extern "C" int (__cdecl *g_0x007f9800)(int, int, int);   // s3dCreateDMSprite
extern "C" int (__cdecl *g_0x007f9804)(int, const char*, const char*, int, int, int);   // s3dCreateFontTexture
extern "C" int (__cdecl *g_0x007f9808)(int, int, int, char*, int);   // s3dCreateStringSprite
extern "C" int (__cdecl *g_0x007f980c)(int, int);   // s3dDestroyDMSprite
extern "C" int (__cdecl *g_0x007f9810)(int, int);   // s3dDestroyFontTexture
extern "C" void (__cdecl *g_0x007f9814)(int, int);   // s3dDestroyStringSprite
extern "C" int (__cdecl *g_0x007f9818)(int, int, int);   // s3dDetachSkinFromHierarchicalSprite
extern "C" void (__cdecl *g_0x007f981c)();   // s3dDisableActorDupRemoval
extern "C" int (__cdecl *g_0x007f9820)(int, int, int);   // s3dDuplicateDMSprite
extern "C" __declspec(dllimport) int __cdecl g_0x007f9824(int, int);   // s3dDuplicateMaterialPalette
extern "C" int (__cdecl *_imp__g_0x007f9824)(int, int);   // s3dDuplicateMaterialPalette: its slot
extern "C" void (__cdecl *g_0x007f9828)();   // s3dEnableActorDupRemoval
extern "C" float (__cdecl *g_0x007f982c)(int, int, int);   // s3dGetActorScaledAmbient
extern "C" int (__cdecl *g_0x007f9830)(int);   // s3dGetDMSpriteDefinition
extern "C" __declspec(dllimport) int __cdecl g_0x007f9834(int);   // s3dGetDMSpriteMaterialPalette
extern "C" int (__cdecl *_imp__g_0x007f9834)(int);   // s3dGetDMSpriteMaterialPalette: its slot
extern "C" int (__cdecl *g_0x007f9838)(int, int, int);   // s3dGetMaterialPaletteEntry
extern "C" __declspec(dllimport) int __cdecl g_0x007f983c(int, int);   // s3dGetNumMaterialPaletteEntries
extern "C" int (__cdecl *_imp__g_0x007f983c)(int, int);   // s3dGetNumMaterialPaletteEntries: its slot
extern "C" __declspec(dllimport) unsigned int __cdecl g_0x007f9844(int);   // s3dGetNumSkinsAttachedToHierarchicalSprite
extern "C" unsigned int (__cdecl *_imp__g_0x007f9844)(int);   // s3dGetNumSkinsAttachedToHierarchicalSprite: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f9848(int, int);   // s3dGetSkinAttachedToHierarchicalSprite
extern "C" int (__cdecl *_imp__g_0x007f9848)(int, int);   // s3dGetSkinAttachedToHierarchicalSprite: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f984c(int, int);   // s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex
extern "C" int (__cdecl *_imp__g_0x007f984c)(int, int);   // s3dGetSkinAttachedToHierarchicalSpriteLinkUpdatesToDAGIndex: its slot
extern "C" int (__cdecl *g_0x007f9850)(int, int, float*, float, int, ReferenceList*);   // s3dGetWorldVisibleActorList
extern "C" void (__cdecl *g_0x007f9854)(int, int);   // s3dParsePatchLighting
extern "C" int (__cdecl *g_0x007f9858)(int, int, int, int, int, int, int);   // s3dPickObjectOnScreen
extern "C" int (__cdecl *g_0x007f985c)(int, int, float*, float*, float*);   // s3dRaySegmentHitsWorldSolid
extern "C" void (__cdecl *g_0x007f9860)(int, float);   // s3dSetCameraActorYon
extern "C" __declspec(dllimport) void __cdecl g_0x007f9864(int, T3D_RGB*);   // s3dSetDMSpriteConstantAmbient
extern "C" void (__cdecl *_imp__g_0x007f9864)(int, T3D_RGB*);   // s3dSetDMSpriteConstantAmbient: its slot
extern "C" int (__cdecl *g_0x007f9868)(int, int);   // s3dSetDMSpriteMaterialPalette
extern "C" void (__cdecl *g_0x007f986c)(int, float, float);   // s3dSetDynamicLOD
extern "C" int (__cdecl *g_0x007f9870)(int, int, int, int);   // s3dSetMaterialPaletteEntry
extern "C" int (__cdecl *g_0x007f9874)(int, int, int, char*);   // s3dSetMaterialPaletteEntryTint
extern "C" void (__cdecl *g_0x007f9878)(int);   // s3dSetPrecalcLighting
extern "C" void (__cdecl *g_0x007f987c)(int, int, float);   // s3dSetStringSpriteMaxScaleFactor
extern "C" void (__cdecl *g_0x007f9880)(int, char*);   // s3dSetStringSpriteTint
extern "C" void (__cdecl *g_0x007f9884)(int, int, float);   // s3dSetStringSpriteYonClip
extern "C" void (__cdecl *g_0x007f9888)(int, unsigned char*);   // s3dSetWorldSpecialAmbient
extern "C" void (__cdecl *g_0x007f988c)(int, int, int);   // t3dAddDirectionalLightToRegion
extern "C" float (__cdecl *g_0x007f9890)(float, float, float*);   // t3dAngleArcTangentFloat
extern "C" void (__cdecl *g_0x007f9894)(int, int);   // t3dBindParticleCloudSpawn
extern "C" void (__cdecl *g_0x007f989c)(float, float, float, float*);   // t3dCalculateAccurateCoefficientsFromHeadingPitchRoll
extern "C" int (__cdecl *g_0x007f98a0)(int);   // t3dChangeDeviceResolution
extern "C" void (__cdecl *g_0x007f98a4)();   // t3dCleanUpLibrary
extern "C" void (__cdecl *g_0x007f98a8)(int);   // t3dClearDisplayBuffers
extern "C" void (__cdecl *g_0x007f98ac)(int);   // t3dClearRenderToBlack
extern "C" int (__cdecl *g_0x007f98b4)(int, int, int, float*, void*, int, float, float, int, int);   // t3dCreateActorEx
extern "C" int (__cdecl *g_0x007f98b8)();   // t3dCreateCamera
extern "C" int (__cdecl *g_0x007f98bc)(int, int, float*);   // t3dCreateDirectionalLight
extern "C" int (__cdecl *g_0x007f98c0)(int, int, int);   // t3dCreateHierarchicalSprite
extern "C" int (__cdecl *g_0x007f98c4)(int, int);   // t3dCreateLight
extern "C" int (__cdecl *g_0x007f98c8)(int, int, int, int);   // t3dCreatePalette
extern "C" __declspec(dllimport) int __cdecl g_0x007f98cc(int, int, float*, int, int);   // t3dCreateParticleCloud
extern "C" int (__cdecl *_imp__g_0x007f98cc)(int, int, float*, int, int);   // t3dCreateParticleCloud: its slot
extern "C" int (__cdecl *g_0x007f98d0)(int, int, float*, float, int);   // t3dCreatePointLightEx
extern "C" int (__cdecl *g_0x007f98d4)(int);   // t3dCreateRenderContext
extern "C" int (__cdecl *g_0x007f98d8)(float);   // t3dCreateSphere
extern "C" int (__cdecl *g_0x007f98dc)(int, int);   // t3dCreateWorld
extern "C" void (__cdecl *g_0x007f98e0)(int, int, int, int);   // t3dDagFadeToNewTrack
extern "C" int (__cdecl *g_0x007f98e4)(int);   // t3dDagHasPendingTrack
extern "C" void (__cdecl *g_0x007f98e8)(int, char*, float*);   // t3dDefer2DQuad
extern "C" __declspec(dllimport) void __cdecl g_0x007f98ec(float*, ARGB);   // t3dDeferLine
extern "C" void (__cdecl *_imp__g_0x007f98ec)(float*, ARGB);   // t3dDeferLine: its slot
extern "C" __declspec(dllimport) void __cdecl g_0x007f98f4(float*, ARGB);   // t3dDeferQuad
extern "C" void (__cdecl *_imp__g_0x007f98f4)(float*, ARGB);   // t3dDeferQuad: its slot
extern "C" void (__cdecl *g_0x007f9904)(float*, unsigned int*);   // t3dDeferQuadC
extern "C" int (__cdecl *g_0x007f9908)(int, float*, float*, int*);   // t3dDeferQuadTexC
extern "C" void (__cdecl *g_0x007f990c)();   // t3dClearDeferred2DItems
extern "C" __declspec(dllimport) int __cdecl g_0x007f9910(char*, int, int, int);   // t3dCreateFont
extern "C" int (__cdecl *_imp__g_0x007f9910)(char*, int, int, int);   // t3dCreateFont: its slot
extern "C" void (__cdecl *g_0x007f9918)(int);   // t3dDestroyFont
extern "C" __declspec(dllimport) int __cdecl g_0x007f991c(char*, int, float*, unsigned int, int);   // t3dDeferTextA
extern "C" int (__cdecl *_imp__g_0x007f991c)(char*, int, float*, unsigned int, int);   // t3dDeferTextA: its slot
extern "C" void (__cdecl *g_0x007f9928)(int, RadialFloraObject*, int);   // t3dSetRadialFloraObjectList
extern "C" void (__cdecl *g_0x007f992c)(float, float, float);   // t3dSetRadialFloraCenter
extern "C" void (__cdecl *g_0x007f9930)(float);   // t3dSetRadialFloraRadius
extern "C" __declspec(dllimport) int __cdecl g_0x007f9934(int, const char*, void*);   // t3dDefineAI
extern "C" int (__cdecl *_imp__g_0x007f9934)(int, const char*, void*);   // t3dDefineAI: its slot
extern "C" int (__cdecl *g_0x007f9938)(int, char*, char*, int);   // t3dDefineBMInfo
extern "C" __declspec(dllimport) int __cdecl g_0x007f9944(int, const char*, int, void*, int, int, int);   // t3dDefineLight
extern "C" int (__cdecl *_imp__g_0x007f9944)(int, const char*, int, void*, int, int, int);   // t3dDefineLight: its slot
extern "C" void (__cdecl *g_0x007f994c)(int, int);   // t3dDestroyActor
extern "C" void (__cdecl *g_0x007f9950)(int, int);   // t3dDestroyCamera
extern "C" int (__cdecl *g_0x007f9954)(int, int);   // t3dDestroyHierarchicalSprite
extern "C" void (__cdecl *g_0x007f9958)(int, int);   // t3dDestroyPalette
extern "C" __declspec(dllimport) void __cdecl g_0x007f995c(int, int*);   // t3dDestroyParticleCloud
extern "C" void (__cdecl *_imp__g_0x007f995c)(int, int*);   // t3dDestroyParticleCloud: its slot
extern "C" void (__cdecl *g_0x007f9960)(int, int);   // t3dDestroyPointLight
extern "C" void (__cdecl *g_0x007f9964)(int, int);   // t3dDestroyRenderContext
extern "C" void (__cdecl *g_0x007f9968)(int);   // t3dDestroySphere
extern "C" int (__cdecl *g_0x007f996c)(int, int);   // t3dDestroyVolume
extern "C" void (__cdecl *g_0x007f9970)(int);   // t3dDestroyWorld
extern "C" int (__cdecl *g_0x007f9974)(int);   // t3dDeviceSupportsResolution
extern "C" int (__cdecl *g_0x007f9978)(int, int, int);   // t3dDuplicateHierarchicalSprite
extern "C" void (__cdecl *g_0x007f997c)(int, int);   // t3dEnableAutoMipMapping
extern "C" int (__cdecl *g_0x007f9980)(void*, int);   // t3dEnumDevices
extern "C" void (__cdecl *g_0x007f9984)(int);   // t3dFastFileFinish
extern "C" int (__cdecl *g_0x007f9988)(char*, int);   // t3dFastFileInit
extern "C" float (__cdecl *g_0x007f998c)(float);   // t3dFloatCosine
extern "C" float (__cdecl *g_0x007f9990)(float);   // t3dFloatFastCosine
extern "C" float (__cdecl *g_0x007f9994)(float);   // t3dFloatFastSine
extern "C" float (__cdecl *g_0x007f9998)(float);   // t3dFloatSine
extern "C" float (__cdecl *g_0x007f999c)(float);   // t3dFloatSqrt
extern "C" void (__cdecl *g_0x007f99a0)(int);   // t3dFlushWorld
extern "C" void (__cdecl *g_0x007f99a8)(int);   // t3dFreeMemory
extern "C" void (__cdecl *g_0x007f99ac)(ReferenceList*);   // t3dFreeReferenceList
extern "C" int (__cdecl *g_0x007f99b0)(int);   // t3dGetActorCollisionVolume
extern "C" int (__cdecl *g_0x007f99b4)(int);   // t3dGetActorCollisionVolumeType
extern "C" int (__cdecl *g_0x007f99b8)(int);   // t3dGetActorDefinition
extern "C" int (__cdecl *g_0x007f99bc)(int);   // t3dGetActorDefinitionDefaultInstance
extern "C" int (__cdecl *g_0x007f99c0)(int);   // t3dGetActorDefinitionNumActions
extern "C" int (__cdecl *g_0x007f99c4)(int, int);   // t3dGetActorDefinitionNumLevelsOfDetail
extern "C" void (__cdecl *g_0x007f99c8)(int, float*);   // t3dGetActorLocation
extern "C" int (__cdecl *g_0x007f99cc)(int, int, int);   // t3dGetActorSprite
extern "C" int (__cdecl *g_0x007f99d0)(int);   // t3dGetActorUserData
extern "C" void (__cdecl *g_0x007f99d4)(int, float*);   // t3dGetCameraLocation
extern "C" float (__cdecl *g_0x007f99e0)(int);   // t3dGetCameraYon
extern "C" int (__cdecl *g_0x007f99e4)(void);   // t3dGetCPUName
extern "C" int (__cdecl *g_0x007f99e8)(void);   // t3dGetCPUSpeed
extern "C" void (__cdecl *g_0x007f99ec)(int, float*, float*, float*, float*, float*);   // t3dGetCurrentDagFrameTransform
extern "C" void (__cdecl *g_0x007f99f0)(int, char*, float*);   // t3dGetCurrentDagObjectToWorldTransform
extern "C" __declspec(dllimport) unsigned int __cdecl g_0x007f99f4(int, int);   // t3dGetDagNumCycles
extern "C" unsigned int (__cdecl *_imp__g_0x007f99f4)(int, int);   // t3dGetDagNumCycles: its slot
extern "C" __declspec(dllimport) unsigned int __cdecl g_0x007f99f8(int, int);   // t3dGetDagPendingNumCycles
extern "C" unsigned int (__cdecl *_imp__g_0x007f99f8)(int, int);   // t3dGetDagPendingNumCycles: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f99fc(int);   // t3dGetDagSprite
extern "C" int (__cdecl *_imp__g_0x007f99fc)(int);   // t3dGetDagSprite: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a00(int);   // t3dGetDagTrack
extern "C" int (__cdecl *_imp__g_0x007f9a00)(int);   // t3dGetDagTrack: its slot
extern "C" int (__cdecl *g_0x007f9a04)(int);   // t3dGetHierarchicalSpriteCollisionVolume
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a08(int, int);   // t3dGetHierarchicalSpriteDagByIndex
extern "C" int (__cdecl *_imp__g_0x007f9a08)(int, int);   // t3dGetHierarchicalSpriteDagByIndex: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a0c(int, char*);   // t3dGetHierarchicalSpriteDagByName
extern "C" int (__cdecl *_imp__g_0x007f9a0c)(int, char*);   // t3dGetHierarchicalSpriteDagByName: its slot
extern "C" int (__cdecl *g_0x007f9a10)(int);   // t3dGetHierarchicalSpriteDefinition
extern "C" float (__cdecl *g_0x007f9a14)(int);   // t3dGetHierarchicalSpriteDefinitionBoundingRadius
extern "C" int (__cdecl *g_0x007f9a18)(int);   // t3dGetHierarchicalSpriteDefinitionDefaultInstance
extern "C" int (__cdecl *g_0x007f9a1c)(int);   // t3dGetHierarchicalSpriteDefinitionNumDags
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a20(int, char*);   // t3dGetObjectTag
extern "C" int (__cdecl *_imp__g_0x007f9a20)(int, char*);   // t3dGetObjectTag: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a24(int, const char*);   // t3dGetPointerFromDictionary
extern "C" int (__cdecl *_imp__g_0x007f9a24)(int, const char*);   // t3dGetPointerFromDictionary: its slot
extern "C" void (__cdecl *g_0x007f9a28)(int, float*);   // t3dGetPointLightXYZ
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a2c(int, float*);   // t3dGetRegionFromWorldAndXYZ
extern "C" int (__cdecl *_imp__g_0x007f9a2c)(int, float*);   // t3dGetRegionFromWorldAndXYZ: its slot
extern "C" int (__cdecl *g_0x007f9a30)(int, void*);   // t3dGetRegionNumberFromWorldAndXYZ
extern "C" float (__cdecl *g_0x007f9a34)(int);   // t3dGetScaledActorBoundingRadius
extern "C" float (__cdecl *g_0x007f9a38)(int*);   // t3dGetSphereRadius
extern "C" int (__cdecl *g_0x007f9a3c)(int);   // t3dGetTrackDefaultUpdateInterval
extern "C" __declspec(dllimport) int __cdecl g_0x007f9a40(int);   // t3dGetTrackDefinition
extern "C" int (__cdecl *_imp__g_0x007f9a40)(int);   // t3dGetTrackDefinition: its slot
extern "C" __declspec(dllimport) void __cdecl g_0x007f9a44(int, int, float*, float*, float*, float*, float*);   // t3dGetTrackDefinitionTransformation
extern "C" void (__cdecl *_imp__g_0x007f9a44)(int, int, float*, float*, float*, float*, float*);   // t3dGetTrackDefinitionTransformation: its slot
extern "C" __declspec(dllimport) unsigned int __cdecl g_0x007f9a48(int);   // t3dGetTrackNumFrames
extern "C" unsigned int (__cdecl *_imp__g_0x007f9a48)(int);   // t3dGetTrackNumFrames: its slot
extern "C" int (__cdecl *g_0x007f9a4c)(int);   // t3dGetWorldNumRegions
extern "C" int (__cdecl *g_0x007f9a50)(int);   // t3dGetWorldTime
extern "C" int (__cdecl *g_0x007f9a54)(int, float*, ReferenceList*);   // t3dGetZonesContainingWorldXYZPosition
extern "C" int (__cdecl *g_0x007f9a58)(int);   // t3dGetZoneUserData
extern "C" void (__cdecl *g_0x007f9a5c)(int, int, int);   // t3dHierarchicalSpriteUpdateAllTransformations
extern "C" int (__cdecl *g_0x007f9a60)(int, int, int, int, int);   // t3dInitializeDevice
extern "C" void (__cdecl *g_0x007f9a64)(int);   // t3dSetCensorship
extern "C" void (__cdecl *g_0x007f9a68)();   // t3dInitializeLibrary
extern "C" void (__cdecl *g_0x007f9a6c)(void*, int);   // t3dInitReferenceList
extern "C" int (__cdecl *g_0x007f9a70)(int, void*, void*);   // t3dInitSky
extern "C" int (__cdecl *g_0x007f9a74)(int);   // t3dIsActorInvisible
extern "C" int (__cdecl *g_0x007f9a78)(int);   // t3dIsHierarchicalSpriteValid
extern "C" void (__cdecl *g_0x007f9a7c)(int, int, int, int*);   // t3dOverlayApply
extern "C" void (__cdecl *g_0x007f9a80)(int, int);   // t3dOverlayClear
extern "C" int (__cdecl *g_0x007f9a88)(int, int, int);   // t3dOverlayCreate
extern "C" void (__cdecl *g_0x007f9a8c)(int, int);   // t3dOverlayDestroy
extern "C" void (__cdecl *g_0x007f9a90)(int, int*, unsigned int*);   // t3dOverlayLock
extern "C" int (__cdecl *g_0x007f9a94)(int, int, int);   // t3dOverlayOpen
extern "C" void (__cdecl *g_0x007f9a98)(int);   // t3dOverlayUnlock
extern "C" void (__cdecl *g_0x007f9aa0)();   // t3dReinitializeDevice
extern "C" void (__cdecl *g_0x007f9aa4)(void);   // t3dReleaseDevice
extern "C" void (__cdecl *g_0x007f9aa8)(int, int, int, int*);   // t3dRenderPartialScene
extern "C" void (__cdecl *g_0x007f9aac)(int, int);   // t3dRestartDagFromThisTime
extern "C" void (__cdecl *g_0x007f9ab0)(const char*);   // t3dScreenCapture
extern "C" void (__cdecl *g_0x007f9ab4)(int*, int);   // t3dSet2DSpriteCurrentFrame
extern "C" void (__cdecl *g_0x007f9ab8)(int, float, int);   // t3dSetActorBoundingRadius
extern "C" __declspec(dllimport) int __cdecl g_0x007f9abc(int, int, int);   // t3dSetActorCollisionVolume
extern "C" int (__cdecl *_imp__g_0x007f9abc)(int, int, int);   // t3dSetActorCollisionVolume: its slot
extern "C" __declspec(dllimport) void __cdecl g_0x007f9ac0(int, int);   // t3dSetActorInvisible
extern "C" void (__cdecl *_imp__g_0x007f9ac0)(int, int);   // t3dSetActorInvisible: its slot
extern "C" __declspec(dllimport) int __cdecl g_0x007f9ac4(int, int, float*);   // t3dSetActorLocation
extern "C" int (__cdecl *_imp__g_0x007f9ac4)(int, int, float*);   // t3dSetActorLocation: its slot
extern "C" void (__cdecl *g_0x007f9ac8)(int, float, int);   // t3dSetActorScaleFactor
extern "C" __declspec(dllimport) int __cdecl g_0x007f9acc(int, int, int, int);   // t3dSetActorSprite
extern "C" int (__cdecl *_imp__g_0x007f9acc)(int, int, int, int);   // t3dSetActorSprite: its slot
extern "C" void (__cdecl *g_0x007f9ad0)(int, int);   // t3dSetActorSurfacePitchType
extern "C" void (__cdecl *g_0x007f9ad4)(int, int);   // t3dSetActorUserData
extern "C" void (__cdecl *g_0x007f9ad8)(int, int*, char*);   // t3dSetBlitSpriteTint
extern "C" int (__cdecl *g_0x007f9ae0)(int, float, float, float, float);   // t3dSetCameraLens
extern "C" __declspec(dllimport) int __cdecl g_0x007f9ae4(int, int, float*);   // t3dSetCameraLocation
extern "C" int (__cdecl *_imp__g_0x007f9ae4)(int, int, float*);   // t3dSetCameraLocation: its slot
extern "C" void (__cdecl *g_0x007f9ae8)(int, int*);   // t3dSetCameraRenderWindow
extern "C" int (__cdecl *g_0x007f9aec)(int);   // t3dSetColorKey
extern "C" void (__cdecl *g_0x007f9af0)(int, float, float, float, float, float*);   // t3dSetCurrentDagFrameTransformation
extern "C" __declspec(dllimport) void __cdecl g_0x007f9af4(int, int);   // t3dSetDagInterpolate
extern "C" void (__cdecl *_imp__g_0x007f9af4)(int, int);   // t3dSetDagInterpolate: its slot
extern "C" __declspec(dllimport) void __cdecl g_0x007f9af8(int, int);   // t3dSetDagOneCycle
extern "C" void (__cdecl *_imp__g_0x007f9af8)(int, int);   // t3dSetDagOneCycle: its slot
extern "C" void (__cdecl *g_0x007f9afc)(int, int);   // t3dSetDagPendingInterpolate
extern "C" void (__cdecl *g_0x007f9b00)(int, int);   // t3dSetDagPendingOneCycle
extern "C" void (__cdecl *g_0x007f9b04)(int, int);   // t3dSetDagPendingReverse
extern "C" void (__cdecl *g_0x007f9b08)(int, float);   // t3dSetDagPendingSpeed
extern "C" void (__cdecl *g_0x007f9b0c)(int, int);   // t3dSetDagReverse
extern "C" void (__cdecl *g_0x007f9b10)(int, float);   // t3dSetDagSpeed
extern "C" void (__cdecl *g_0x007f9b14)(int, int);   // t3dSetDagSprite
extern "C" int (__cdecl *g_0x007f9b18)(int);   // t3dGetDagDynamic
extern "C" __declspec(dllimport) void __cdecl g_0x007f9b1c(int, int);   // t3dSetDagDynamic
extern "C" void (__cdecl *_imp__g_0x007f9b1c)(int, int);   // t3dSetDagDynamic: its slot
extern "C" void (__cdecl *g_0x007f9b20)(int, int);   // t3dSetDagTrack
extern "C" void (__cdecl *g_0x007f9b24)(int);   // t3dSetDirectionalLightDynamicSceneInfluenceFlag
extern "C" void (__cdecl *g_0x007f9b28)(int, float*);   // t3dSetDirectionalLightNormal
extern "C" void (__cdecl *g_0x007f9b2c)(int);   // t3dSetDirectionalLightStaticSceneInfluenceFlag
extern "C" void (__cdecl *g_0x007f9b30)(int, float, float, unsigned char, unsigned char, unsigned char);   // t3dSetFog
extern "C" void (__cdecl *g_0x007f9b34)(float);   // t3dSetGammaLevel
extern "C" void (__cdecl *g_0x007f9b38)(int, float);   // t3dSetHierarchicalSpriteDefinitionBoundingRadius
extern "C" __declspec(dllimport) void __cdecl g_0x007f9b40(int, float*);   // t3dSetLightDefinitionColorIntensityList
extern "C" void (__cdecl *_imp__g_0x007f9b40)(int, float*);   // t3dSetLightDefinitionColorIntensityList: its slot
extern "C" void (__cdecl *g_0x007f9b44)(int, int, int);   // t3dSetPCloudBlitsprite
extern "C" void (__cdecl *g_0x007f9b48)(int, unsigned char*);   // t3dSetPCloudColor
extern "C" void (__cdecl *g_0x007f9b50)(int, float);   // t3dSetPCloudDensityMultiplierAndRecalc
extern "C" void (__cdecl *g_0x007f9b54)(int, int, int);   // t3dSetPCloudDuration
extern "C" void (__cdecl *g_0x007f9b58)(int, float);   // t3dSetPCloudGravity
extern "C" void (__cdecl *g_0x007f9b5c)(int, float);   // t3dSetPCloudSpawnAngle
extern "C" void (__cdecl *g_0x007f9b60)(int, int);   // t3dSetPCloudSpawnLifespan
extern "C" void (__cdecl *g_0x007f9b64)(int, float*);   // t3dSetPCloudSpawnNormal
extern "C" void (__cdecl *g_0x007f9b68)(int, float);   // t3dSetPCloudSpawnRadius
extern "C" void (__cdecl *g_0x007f9b6c)(int, int);   // t3dSetPCloudSpawnRate
extern "C" void (__cdecl *g_0x007f9b70)(int, float);   // t3dSetPCloudSpawnScale
extern "C" void (__cdecl *g_0x007f9b74)(int, float);   // t3dSetPCloudSpawnVelocity
extern "C" void (__cdecl *g_0x007f9b78)(int);   // t3dSetPointLightDynamicSceneInfluenceFlag
extern "C" void (__cdecl *g_0x007f9b80)(int);   // t3dSetPointLightStaticSceneInfluenceFlag
extern "C" void (__cdecl *g_0x007f9b84)(int, int, float*);   // t3dSetPointLightXYZ
extern "C" void (__cdecl *g_0x007f9b88)(int);   // t3dSetRainColor
extern "C" void (__cdecl *g_0x007f9b8c)(int, int);   // t3dSetRenderContextMMXEnabled
extern "C" void (__cdecl *g_0x007f9b90)(int, int, int);   // t3dSetRenderContextRGBModel
extern "C" void (__cdecl *g_0x007f9b94)(int, int);   // t3dSetRenderContextTransparentPen
extern "C" __declspec(dllimport) void __cdecl g_0x007f9b98(int, unsigned int, unsigned int);   // t3dSetRenderContextUserDefinedRenderMethod
extern "C" void (__cdecl *_imp__g_0x007f9b98)(int, unsigned int, unsigned int);   // t3dSetRenderContextUserDefinedRenderMethod: its slot
extern "C" void (__cdecl *g_0x007f9b9c)(int, int);   // t3dSetRenderContextZBuffering
extern "C" void (__cdecl *g_0x007f9ba0)(int, int);   // t3dSetSky
extern "C" void (__cdecl *g_0x007f9ba4)(int*, int);   // t3dSetSkyDualLayer
extern "C" __declspec(dllimport) void __cdecl g_0x007f9ba8(int, int, float, float, float, float, float*);   // t3dSetTrackDefinitionTransformation
extern "C" void (__cdecl *_imp__g_0x007f9ba8)(int, int, float, float, float, float, float*);   // t3dSetTrackDefinitionTransformation: its slot
extern "C" void (__cdecl *g_0x007f9bac)(int, int);   // t3dSetWorldKeepTexturePalettes
extern "C" void (__cdecl *g_0x007f9bb0)(int, int);   // t3dSetWorldTime
extern "C" void (__cdecl *g_0x007f9bb4)(int, int);   // t3dStopPCloudAndAutoDestroy
extern "C" void (__cdecl *g_0x007f9bbc)(int);   // t3dTranslateZonesToRegionEnvironmentFlags
extern "C" __declspec(dllimport) int __cdecl g_0x007f9bc0(int, int*);   // t3dUndefineBMInfo
extern "C" int (__cdecl *_imp__g_0x007f9bc0)(int, int*);   // t3dUndefineBMInfo: its slot
extern "C" void (__cdecl *g_0x007f9bc8)(int);   // t3dUpdateDisplay
extern "C" void (__cdecl *g_0x007f9bcc)(int, int, int);   // t3dUpdateTouchedRegions
extern "C" void (__cdecl *g_0x007f9bd4)(const char*, int);   // t3dSaveCachedWorld
extern "C" int (__cdecl *g_0x007f9bd8)(const char*, int);   // t3dLoadCachedWorld
extern "C" void (__cdecl *g_0x007f9bdc)(int);   // t3dWorldLoadOptimization
extern "C" int (__cdecl *g_0x007f9be0)();   // t3dGetModeCount
extern "C" void (__cdecl *g_0x007f9be4)(int, void*);   // t3dGetModeInfo
extern "C" int (__cdecl *g_0x007f9be8)(int, int, int, int);   // t3dSetMode
extern "C" void (__cdecl *g_0x007f9bec)();   // t3dInitFontManager
extern "C" void (__cdecl *g_0x007f9bf0)();   // t3dDestroyFontManager
extern "C" void (__cdecl *g_0x007f9bf4)(int);   // t3dSetCurrentLanguage
extern "C" int (__cdecl *g_0x007f9c00)(int, int);   // t3dGetCachedFontWidth
extern "C" void (__cdecl *g_0x007f9c04)(int, int*);   // t3dGetCachedFontName
extern "C" int (__cdecl *g_0x007f9c08)(int);   // t3dGetCachedFontHeight
extern "C" int (__cdecl *g_0x007f9c0c)(int, int, int);   // t3dGetCachedFontKerning
extern "C" int (__cdecl *g_0x007f9c14)();   // t3dParticleSystemCreate
extern "C" void (__cdecl *g_0x007f9c18)();   // t3dParticleSystemDestroy
extern "C" void (__cdecl *g_0x007f9c34)(int, int);   // t3dParticleSystemReplaceEmitterBinding
extern "C" void (__cdecl *g_0x007f9c40)(int);   // t3dParticleSystemDestroyTaggedEmitters
extern "C" __declspec(dllimport) char* __cdecl g_0x007f9c48(void);   // t3dParticleSystemEmitterDefData
extern "C" char* (__cdecl *_imp__g_0x007f9c48)(void);   // t3dParticleSystemEmitterDefData: its slot
extern "C" void (__cdecl *g_0x007f9c4c)(float);   // t3dParticleSystemSetNearClipPlane
#endif // EQGFX_DX8_NO_DECLARATIONS

#endif // EQGFX_DX8_H
