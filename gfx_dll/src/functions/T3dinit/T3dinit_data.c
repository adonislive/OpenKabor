/* COMPILE_FLAGS: /O2 */
/* The start-up code's data: what it finds out about the processor (Cpuid.h), and the objects that stand for "no sprite" and "no volume" and
   for the three collision volumes that are only a type. The section name gives each zero-filled one its
   address; data_names.csv has the others. Names as in the Mac symbols, but for szIntelName, szAMDName, bSSE, bSSE2, bCensorship,
   debugRenderFlags and cpuFeatures, which are ours; those that are addresses have no use in the DLL. */
#include "Cpuid.h"
#include "Volume.h"

char szPName[6] = "     ";                                  /* 0x100f92ec: the processor's name; t3dGetCPUName returns it */
char szIntelName[6] = "INTEL";                              /* 0x100f92f4 */
char szPOName[6] = "OTHER";                                 /* 0x100f92fc */
char szAMDName[6] = " AMD ";                                /* 0x100f9304 */
char szCName[6] = "CYRIX";                                  /* 0x100f930c */
Volume t3dgnSpriteVolumeOnlyDataType = { 0x2E };            /* 0x100f9314: the volume of the sprite the actor shows */
Volume t3dgnSpriteDefPolyhedronDataType = { 0x52 };         /* 0x100f9318: that sprite's mesh */
Volume t3dgnDAGCollisionsDataType = { 0x54 };               /* 0x100f931c: that hierarchical sprite's parts */

#pragma bss_seg(".datz$10a47ea8")
int bMMX;                                                   /* 0x10a47ea8: 1 with MMX; nothing reads it */
#pragma bss_seg(".datz$10a47eac")
int bSSE;                                                   /* 0x10a47eac: 1 with feature bit 25 (SSE); nothing reads it */
#pragma bss_seg(".datz$10a47eb0")
int bSSE2;                                                  /* 0x10a47eb0: 1 with feature bit 26 (SSE2); nothing reads it */
#pragma bss_seg(".datz$10a47eb8")
int bIntel;                                                 /* 0x10a47eb8: 1 on an Intel processor of family 5 or later, and on AMD without 3DNow! */
#pragma bss_seg(".datz$10a47ec0")
int bAMDK3D;                                                /* 0x10a47ec0: 1 on AMD with 3DNow! */
#pragma bss_seg(".datz$10a47ec4")
int bCyrixX;                                                /* 0x10a47ec4: t3dInitializeLibrary sets it to 0; nothing reads it */
#pragma bss_seg(".datz$10a47ec8")
int nSpeed;                                                 /* 0x10a47ec8: the processor's speed in MHz; t3dGetCPUSpeed returns it */
#pragma bss_seg(".datz$10a47ed0")
Volume t3dgnNullDataType;                                   /* 0x10a47ed0: type 0: stands for no sprite and for no volume; name as in the Mac symbols */
#pragma bss_seg(".datz$10a4fa74")
int bCensorship;                                            /* 0x10a4fa74: censorship on (t3dSetCensorship) */
#pragma bss_seg(".datz$10a4fa7c")
int debugRenderFlags;                                       /* 0x10a4fa7c: what t3dSetDebugRenderFlags was given; nothing else reads it */
#pragma bss_seg()
unsigned int cpuFeatures;                                   /* 0x10a50f24: the processor's feature bits (Intel); nothing reads it */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$10a4fa78")
int g_0x10a4fa78;                                           /* 0x10a4fa78 */
#pragma bss_seg()

#include "T3dglob.h"
#pragma bss_seg(".datz$10a47ed8")
T3DGlobals _t3dgGlobals;                                    /* 0x10a47ed8; exported */
#pragma bss_seg()
#pragma bss_seg(".datz$10a47eb4")
int g_0x10a47eb4;                                           /* 0x10a47eb4 */
#pragma bss_seg(".datz$10a47ebc")
int g_0x10a47ebc;                                           /* 0x10a47ebc */
#pragma bss_seg(".datz$10a47ecc")
int g_0x10a47ecc;                                           /* 0x10a47ecc */
#pragma bss_seg()
