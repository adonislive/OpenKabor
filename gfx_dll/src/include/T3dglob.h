/* T3dglob.h -- the library's record of globals, _t3dgGlobals 0x10a47ed8 (0x7B9C bytes): tables that t3dInitializeLibrary 0x10080650 fills, then
   the 3D device. The name of the record as in the Mac client's symbols; the names of its members and types are ours. C and C++ files use it. */
#ifndef T3DGLOB_H
#define T3DGLOB_H

#include <windows.h>
#include "d3d8.h"

typedef struct T3DDeviceEntry {         /* t3dEnumDevices fills a list of these for the game */
    int type;                           /* 0x00 T3D_DEVICE_D3D (T3ddevi.h) */
    int adapter;                        /* 0x04 its number in Direct3D */
    char description[64];               /* 0x08 the card's name */
    int bCanRenderWindowed;             /* 0x48 it can draw in a window */
    GUID identifier;                    /* 0x4C of the card and its driver's version, from Direct3D */
    char field_5C[0xE4];                /* 0x5C nothing in the DLL, the game or the clients uses it */
    unsigned int resolutions;           /* 0x140 one bit for each size and color depth (t3dChangeDeviceResolution 0x1006e750 has the list) */
    int bForceSoftwareTnL;              /* 0x144 its vertices are computed in software */
    int bForceCutTextures;              /* 0x148 its textures are cut to at most 256 x 256 */
} T3DDeviceEntry;

struct T3D_tagBMINFO;                   /* T3dbminfo.h */
struct T3DDeferredPolygon;

typedef struct T3DDevice {              /* _t3dgGlobals + 0x7888, 0x10a4f760 */
    int type;                           /* 0x000 T3D_DEVICE_D3D once t3dInitializeDevice has made a device, and still after
                                           t3dReleaseDevice; before that 0 */
    int bFullScreen;                    /* 0x004 1: full screen, 0: in a window */
    int bWantFullScreen;                /* 0x008 what the game asked for; without bCanRenderWindowed it is full screen anyway */
    int bCanRenderWindowed;             /* 0x00C the card can draw in a window at this color depth */
    int bFPSEnabled;                    /* 0x010 t3dFPSEnable */
    HWND hWnd;                          /* 0x014 the game's window */
    T3DDeviceEntry entry;               /* 0x018 the video card it is on */
    int bFogEnabled;                    /* 0x164 this and the next three are what t3dSetFog was given */
    unsigned int fogColor;              /* 0x168 */
    float fogStartDistance;             /* 0x16C */
    float fogEndDistance;               /* 0x170 */
    IDirect3D8* pD3D8;                  /* 0x174 */
    int deviceColorKey;                 /* 0x178 colorKey in the screen's format; t3dSetColorKey sets it, nothing reads it */
    int desktopDepth;                   /* 0x17C 16 or 32: the desktop's, from t3dEnumDevices; t3dInitializeDevice sets it to the wanted
                                           color depth when the card can draw in a window at it. A window is kept only at this depth */
    unsigned int desktopWidth;          /* 0x180 the desktop's size and refresh rate, from t3dEnumDevices */
    unsigned int desktopHeight;         /* 0x184 */
    unsigned int desktopRefresh;        /* 0x188 */
    int bDXT1;                          /* 0x18C the card takes textures in this format; the same for the next two. Nothing reads bDXT1 */
    int bDXT3;                          /* 0x190 */
    int bA4R4G4B4;                      /* 0x194 */
    int depth;                          /* 0x198 color depth, 16 or 32 */
    int b565;                           /* 0x19C at 16 bits: 1: green has 6 of them, 0: all three have 5 */
    unsigned int width;                 /* 0x1A0 the picture's size in pixels */
    unsigned int height;                /* 0x1A4 */
    unsigned int refresh;               /* 0x1A8 the refresh rate for full screen; 0: the card's own choice */
    unsigned int resolutions;           /* 0x1AC entry's */
    float gamma;                        /* 0x1B0 the brightness, 1.0 at the start; t3dSetGammaLevel */
    int bMipMap;                        /* 0x1B4 the card can have smaller copies of a texture for far away */
    int bTrilinear;                     /* 0x1B8 it can blend two of those copies; nothing reads it */
    int bAutoMipMap;                    /* 0x1BC t3dEnableAutoMipMapping */
    struct T3D_tagBMINFO* firstTexture; /* 0x1C0 the textures on the card */
    struct T3D_tagBMINFO* lastTexture;  /* 0x1C4 */
    struct T3D_tagBMINFO* usedTextures; /* 0x1C8 those used in this frame */
    IDirect3DDevice8* pD3DDevice8;      /* 0x1CC */
    D3DVIEWPORT8 viewport;              /* 0x1D0 */
    IDirect3DSurface8* pBackBuffer;     /* 0x1E8 */
    D3DCAPS8 caps;                      /* 0x1EC */
    int swaps;                          /* 0x2C0 "swaps" in t3dDoFPSOverlay; nothing counts it up */
    unsigned int textureMemory;         /* 0x2C4 the bytes free for textures when the device was started or its mode last changed */
    int textureMemoryUsed;              /* 0x2C8 "txmem" in t3dDoFPSOverlay: the bytes of this frame's textures */
    int deviceFogColor;                 /* 0x2CC fogColor in the screen's format; nothing reads it */
    float fogStart;                     /* 0x2D0 what t3dSetFog was given, made ready for use */
    float fogScale;                     /* 0x2D4 */
    int field_2D8, field_2DC, field_2E0, field_2E4;     /* 0x2D8 t3dInitializeDevice sets them to 0; nothing reads them, in the Mac
                                           and PPC clients either */
    int bDisableAlphaFog;               /* 0x2E8 no fog on what one can see through; the DLL only ever sets it to 0 */
    int renderNumber;                   /* 0x2EC goes up with each frame and each search for visible actors; an actor's lastRenderNumber */
    int field_2F0;                      /* 0x2F0 set to 0 for each frame; nothing reads it, in the clients either */
    unsigned int colorKey;              /* 0x2F4 the color that means see-through, 0xBBGGRR (COLORREF); magenta, 0xFF00FF, at the start */
    struct T3DDeferredPolygon* polygons;        /* 0x2F8 lists of what is drawn without a texture, as T3D_tagBMINFO's */
    struct T3DDeferredPolygon* translPolygons;  /* 0x2FC those one can see through */
    struct T3DDeferredPolygon* field_300;       /* 0x300 by its place a third such list; only ever set to NULL, in the clients too */
    int trianglesDrawn;                 /* 0x304 t3dRenderTransDeferredTriangleList counts here, its callers add it to one of the next */
    int opaqueTriangles;                /* 0x308 "Opaque", "Chroma" and "Alpha" in t3dDoFPSOverlay, those the DLL turned itself */
    int chromaTriangles;                /* 0x30C */
    int alphaTriangles;                 /* 0x310 */
} T3DDevice;

typedef struct T3DGlobals {
    int field_0000, field_0004;         /* 0x00 no use found, in the clients either. GetDataAddresses 0x100805b0 hands out the record's address,
                                           but the game reads only hWnd, the color format and the size of the screen from it */
    unsigned char blendTable[8][32][32];    /* 0x10a47ee0: [n - 1][a][b]: n sixteenths of a and the rest of b, 5-bit values; nothing reads it */
    unsigned char additiveTable[16][32][32]; /* 0x10a49ee0: [n - 1][a][b]: a plus n sixteenths of b, at most 31; nothing reads it */
    unsigned char ditherTable[64];      /* 0x10a4dee0: a dither pattern of 8 by 8; each render context has its address, nothing reads it */
    float colorToFloat[256];            /* 0x10a4df20: 0 to 255 as parts of 1 */
    float intToFloat[1024];             /* 0x10a4e320: i as a float, for each i */
    float normalToFloat[256];           /* 0x10a4f320: a normal's part, 0..15 and -15..0 over 15; the other 224 are not used */
    float pointScale[16];               /* 0x10a4f720: 1, 1/2, 1/4 ...: the scales of s3dDefineDMSprite2's packed points */
    T3DDevice device;                   /* 0x10a4f760 */
} T3DGlobals;

#ifdef __cplusplus
extern "C" {
#endif
extern T3DGlobals _t3dgGlobals;         /* 0x10a47ed8 */
#ifdef __cplusplus
}
#endif

#endif
