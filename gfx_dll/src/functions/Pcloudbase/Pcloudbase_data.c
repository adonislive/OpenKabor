/* COMPILE_FLAGS: /O2 */
/* The particle clouds' data. The section name gives each zero-filled one its address; data_names.csv has the first of the others.
   Names as in the Mac symbols, but for the two that are addresses. */
#include "Pcloudbase.h"

int __cdecl t3dEvaluateInheritedXYZ_T3D(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_INHERITED_XYZ* inherited);               /* 0x1005af10 */
int __cdecl t3dComputeLinearParticleCollision_T3D(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle);           /* 0x1005c6f0 */
int __cdecl t3dUpdateSpawnMatrix_T3D(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, float* matrix);                                 /* 0x1005b000 */

float g_0x100f69fc = 0.001f;                /* 0x100f69fc: no code of the DLL uses it */
float g_fPCloudDensityMultiplier = 1.0f;    /* 0x100f6a00 */
int (__cdecl *t3dEvaluateInheritedXYZ)(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_INHERITED_XYZ* inherited) =
    t3dEvaluateInheritedXYZ_T3D;            /* 0x100f6a04 */
int (__cdecl *t3dComputeLinearParticleCollision)(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, T3D_PARTICLE* particle) =
    t3dComputeLinearParticleCollision_T3D;  /* 0x100f6a08 */
int (__cdecl *t3dUpdateSpawnMatrix)(T3D_PARTICLECLOUDINSTANCE_BASE* cloud, float* matrix) =
    t3dUpdateSpawnMatrix_T3D;               /* 0x100f6a0c */
float fOneOneThousandth = 0.001f;           /* 0x100f6a10 */
float g_0x100f6a14[60] = {                  /* 0x100f6a14: no code of the DLL uses it */
    0.5f, 0.58f, 0.58f, 0.62f, 0.62f, 0.74f, 0.74f, 0.78f, 0.78f, 0.84f,
    0.84f, 0.92f, 0.92f, 1.0f, 1.0f, 0.96f, 0.92f, 0.92f, 0.92f, 0.84f,
    0.84f, 0.78f, 0.78f, 0.78f, 0.7f, 0.7f, 0.6f, 0.54f, 0.54f, 0.54f,
    0.44f, 0.4f, 0.38f, 0.38f, 0.3f, 0.28f, 0.24f, 0.2f, 0.18f, 0.14f,
    0.1f, 0.08f, 0.04f, 0.02f, 0.0f, 0.02f, 0.04f, 0.08f, 0.1f, 0.14f,
    0.18f, 0.2f, 0.28f, 0.28f, 0.38f, 0.38f, 0.38f, 0.44f, 0.44f, 0.5f,
};
#pragma bss_seg(".datz$103cb83c")
float fLookupBy1024[1024];                  /* 0x103cb83c: n / 1024 */
#pragma bss_seg(".datz$103cc83c")
int g_iNumPClouds;                          /* 0x103cc83c: this and the next two are what t3dDoFPSOverlay shows */
#pragma bss_seg(".datz$103cc840")
int g_iNumPCloudSprites;                    /* 0x103cc840 */
#pragma bss_seg(".datz$103cc844")
int g_iNumPCloudsRendered;                  /* 0x103cc844 */
#pragma bss_seg()
T3D_XYZ brownian_table[32];                 /* 0x10a50f60: points on a circle of radius 0.5 */
#pragma bss_seg()
