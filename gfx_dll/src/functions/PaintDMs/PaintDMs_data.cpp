// COMPILE_FLAGS: /O2
/* The mesh painters' data. The section name gives each zero-filled one its address; data_names.csv has the first of the others. */
#include "PaintDMs.h"
#include "Dmsprite.h"

struct WorldLight;

extern "C" {
float fStartLODDistance = 50.0f;                        /* 0x100f63e0: what s3dSetDynamicLOD 0x10047c50 sets, with the next */
float fLODMetricMultiplier = 1.0f;                      /* 0x100f63e4 */
int bPrecalcLightingOn = 1;                             /* 0x100f63e8: 1: precalculated colors even without the flags (s3dSetPrecalcLighting 0x10047cf0) */
int bSetSpriteClipFlags = 1;                            /* 0x100f63ec: 1: the view's planes are in use */
#pragma bss_seg(".datz$103a3e20")
WorldLight* pvoidDominantLightSources[64];              /* 0x103a3e20: the lights */
#pragma bss_seg(".datz$103a3f20")
S3D_PVERTEX2 s_aTempVerts[5000];                        /* 0x103a3f20: the points s3dPaintDMSprite2b 0x10052320 works out */
#pragma bss_seg(".datz$103cb020")
float fDominantLightPowers[64];                         /* 0x103cb020: the lights' strengths */
#pragma bss_seg(".datz$103cb120")
S3D_OBJECTSPACELIGHT ObjLights[64];                     /* 0x103cb120: the lights that shine on the sprite */
#pragma bss_seg(".datz$103cb820")
unsigned int unNumDominantLightSources;                 /* 0x103cb820: how many lights are kept */
#pragma bss_seg(".datz$103cb824")
int bDynamicLODOn;                                      /* 0x103cb824: 1: the detail is set by the distance */
#pragma bss_seg()
}
