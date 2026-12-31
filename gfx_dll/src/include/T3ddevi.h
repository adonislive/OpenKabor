/* T3ddevi.h -- the 3D device. "T3ddevi" is a hint from the Mac client's file list (SRC/render/t3ddevi.cpp); nothing in this DLL names the
   file. Names of the data and of the functions as in the Mac client's symbols, unless marked as ours; the records' names and those of
   their members are ours. */
#ifndef T3DDEVI_H
#define T3DDEVI_H

#include <windows.h>
#include "d3d8.h"
#include "T3dglob.h"

#define T3D_DEVICE_D3D 1                /* T3DDevice.type and T3DDeviceEntry.type; our name */

/* what a video card can do, 15 bytes: for each of three color formats whether the card has it, with which depth buffers (of 16, 24 and
   32 bits), and whether it can draw in a window with it */
struct T3DDeviceInfo {
    bool b32Bit, b32BitD16, b32BitD24, b32BitD32, b32BitWindowed;   /* 0x00 32 bits a pixel */
    bool b565, b565D16, b565D24, b565D32, b565Windowed;             /* 0x05 16 bits: 5 red, 6 green, 5 blue */
    bool b1555, b1555D16, b1555D24, b1555D32, b1555Windowed;        /* 0x0A 16 bits: 1 not used, 5 red, 5 green, 5 blue */
};

extern "C" {
/* the textures loaded (_t3dLoadBMInfo 0x1000f9d0), shown by t3dDoFPSOverlay 0x10069b70: their bytes, then how many. All of them count as
   global; those of the zone and of the interface (UI) are counted a second time on their own */
extern int g_iMemoryUsedForGlobalTextures;          /* 0x10637944 */
extern int g_iMemoryUsedForZoneTextures;            /* 0x10637948 */
extern int g_iMemoryUsedForUITextures;              /* 0x1063794c */
extern int g_iNumberOfTexturesGlobal;               /* 0x10637950 */
extern int g_iNumberOfTexturesZone;                 /* 0x10637954 */
extern int g_iNumberOfTexturesUI;                   /* 0x10637958 */

extern T3DDeviceInfo g_aDeviceInfo[16];             /* 0x10638010: one for each video card, by its adapter number */
extern T3DDeviceEntry* device_table;                /* 0x10638100: the list t3dEnumDevices was given */
extern int device_count;                            /* 0x10638124: how many cards are in it */
extern int g_bUseSVP;                               /* 0x10638104: 1: points that are in screen coordinates already go through the software
                                                       vertex processing, as the card can't clip them (no D3DPMISCCAPS_CLIPTLVERTS); only
                                                       with s_bAllowATISVPChange */
extern bool s_bAllowATISVPChange;                   /* 0x10638108: the last card t3dEnumDevices found is an ATI or a Matrox */
extern int g_bSoftwareTnL;                          /* 0x1063810c: 1 when the card failed to start with hardware for vertices */
extern int g_bDoProperTinting;                      /* 0x10638110: DoProperTinting of eqclient.ini: 1: where a second, tinted texture lies over
                                                       the first one, only the second is tinted; else both are */
extern int g_bUseD3DCompressedTextures;             /* 0x1063811c: 1: the texture of a BMP file of at least 4 x 4 pixels goes to the card as DXT3 */
extern int g_iDesiredDepthBits;                     /* 0x100f891c: DepthBufferBits of eqclient.ini, -1 for none */
extern int g_bUseTnL;                               /* 0x100f9238: 1: the device turns the points into the picture (UseTnL of eqclient.ini) */
extern int g_bUseUmbra;                             /* 0x100f923c: 1: the visibility library is in use (UseUmbra of eqclient.ini) */

int t3dSwitchD3DVideoMode(void);                    /* 0x1006ebe0 */
int t3dD3DSetDefaultRenderState(void);              /* 0x1006f010 */
int t3dClearDevTextureCache(T3DDevice* device);     /* 0x10064f70 */
int stfdebug(const char* format, ...);              /* 0x10080f60 */
void t3dInitDevTextureCacheLinks(void);             /* 0x10064f60 */
void t3dInitDevRFrameLinks(void);                   /* 0x10064c60 */
void t3dInitD3DBuffers(void);                       /* 0x10064570 */
void t3dReleaseD3DBuffers(void);                    /* 0x10064750 */
void t3dDestroyFPSOverlay(void);                    /* 0x10069af0 */
void t3dMemoryLeakCheckOnExit(void);                /* 0x100813b0; an export, but not one of the Mac client's symbols */
void _t3dInvalidateFonts(void);                     /* 0x1006b0d0 */
void _t3dRestoreFonts(void);                        /* 0x1006b100 */
void _t3dParticleSystemSetDevice(IDirect3DDevice8* device);     /* 0x1005a3e0 */
int _t3dParticleSystemCreateBuffers(void);          /* 0x1005a3f0 */
void _t3dParticleSystemReleaseBuffers(void);        /* 0x1005a420 */
}

void _t3dInvalidateCachedFonts();                   /* 0x10070e60 */
void _t3dRestoreCachedFonts();                      /* 0x10070e70 */
D3DFORMAT _t3dGetDepthBits(int depth, T3DDeviceInfo* info, int desiredDepthBits);           /* 0x10070590 */
#endif
