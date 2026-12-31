// COMPILE_FLAGS: /O2
/* 2dpoly.c's data; the section name gives each zero-filled one its address; data_names.csv has the first of the others. Names as in the
   Mac client's symbols, but for the four that only t3dDefer2DQuadA uses. */
#include "2dpoly.h"

int s_iLast2DPrimVS = -1;  /* 0x100f5f8c */
const char* grassTags[124] = {       /* 0x100f5f90: the tags of the grass textures, by the number a piece of grass has */
    "LWEED1.DDS", "LWEED2.DDS", "LGRASS1.DDS", "LGRASS2.DDS", "LGRASS3.DDS", "LGRASS4.DDS", "LFLOWR1.DDS", "LFLOWR2.DDS",              /* 0 */
    "LCORN1.DDS", "LCORN2.DDS", "LGRASS1.DDS", "LGRASS2.DDS", "LGRASS3.DDS", "LGRASS4.DDS", "LPLANT1.DDS", "LPLANT2.DDS",              /* 8 */
    "RPLANT1.DDS", "RPLANT2.DDS", "RPLANT3.DDS", "RPLANT4.DDS", "TALLPLT1.DDS", "TALLPLT2.DDS", "BRAMBLE1.DDS", "BRAMBLE2.DDS",        /* 16 */
    "BRAMBLE3.DDS", "BRAMBLE4.DDS", "BRAMBLE5.DDS", "BRAMBLE6.DDS", "LPLANT1.DDS", "LPLANT2.DDS", "RPLANT1.DDS", "RPLANT2.DDS",        /* 24 */
    "RPLANT3.DDS", "RPLANT4.DDS", "BIRCH1.DDS", "BIRCH2.DDS", "BIRCH3.DDS", "LGRASS1.DDS", "LGRASS2.DDS", "LGRASS3.DDS",               /* 32 */
    "LGRASS4.DDS", "RPLANT1.DDS", "RPLANT2.DDS", "RPLANT3.DDS", "RPLANT4.DDS", "PINKFLOWER.DDS", "PINKFLOWER1.DDS", "PINKFLOWER2.DDS", /* 40 */
    "PINKFLOWER3.DDS", "TALLPLT1.DDS", "TALLPLT2.DDS", "LPLANT1.DDS", "LPLANT2.DDS", "RPLANT1.DDS", "RPLANT2.DDS", "RPLANT3.DDS",      /* 48 */
    "RPLANT4.DDS", "VINE2.DDS", "LFLOWR1.DDS", "LFLOWR2.DDS", "BIRCH1.DDS", "BIRCH2.DDS", "BIRCH3.DDS", "BRAMBLE1.DDS",                /* 56 */
    "BRAMBLE2.DDS", "BRAMBLE3.DDS", "BRAMBLE4.DDS", "BRAMBLE5.DDS", "BRAMBLE6.DDS", "RPLANT1.DDS", "RPLANT2.DDS", "RPLANT3.DDS",      /* 64 */
    "RPLANT4.DDS", "BIRCH1.DDS", "BIRCH2.DDS", "BIRCH3.DDS", "TALLPLT1.DDS", "TALLPLT2.DDS", "THGRASS1.DDS", "THGRASS2.DDS",          /* 72 */
    "THGRASS3.DDS", "THGRASS4.DDS", "BRAMBLE1.DDS", "BRAMBLE2.DDS", "BRAMBLE3.DDS", "BRAMBLE4.DDS", "BRAMBLE5.DDS", "BRAMBLE6.DDS",   /* 80 */
    "VINE2.DDS", "LCORN1.DDS", "LCORN2.DDS", "THGRASS1.DDS", "THGRASS2.DDS", "THGRASS3.DDS", "THGRASS4.DDS", "LGRASS1.DDS",           /* 88 */
    "LGRASS2.DDS", "LGRASS3.DDS", "LGRASS4.DDS", "RPLANT1.DDS", "RPLANT2.DDS", "RPLANT3.DDS", "RPLANT4.DDS", "BIRCH1.DDS",            /* 96 */
    "BIRCH2.DDS", "BIRCH3.DDS", "THGRASS1.DDS", "THGRASS2.DDS", "THGRASS3.DDS", "THGRASS4.DDS", "BRAMBLE1.DDS", "BRAMBLE2.DDS",       /* 104 */
    "BRAMBLE3.DDS", "BRAMBLE4.DDS", "BRAMBLE5.DDS", "BRAMBLE6.DDS", "LPLANT1.DDS", "LPLANT2.DDS", "BIRCH1.DDS", "BIRCH2.DDS",         /* 112 */
    "BIRCH3.DDS", "TALLPLT1.DDS", "TALLPLT2.DDS", "LWEED2.DDS",                                                                        /* 120 */
};

#pragma bss_seg(".datz$10209b70")
T3DDeferred2DPrimA s_aDeferred2DItemA[6000];  /* 0x10209b70 */
#pragma bss_seg(".datz$10221270")
D3DTLVERTEX2 s_aD3DVert[24000];          /* 0x10221270 */
#pragma bss_seg(".datz$102dca70")
T3DDeferred2DPrim s_aDeferred2DItem[4000];  /* 0x102dca70 */
#pragma bss_seg(".datz$102e85f0")
D3DTLVERTEX2 s_aD3DVertA[24000];          /* 0x102e85f0 */
#pragma bss_seg(".datz$103a3df0")
int s_iNumD3DVerts;  /* 0x103a3df0 */
#pragma bss_seg(".datz$103a3df4")
int s_iNumDeferred2DItems;  /* 0x103a3df4 */
#pragma bss_seg(".datz$103a3df8")
IDirect3DBaseTexture8* s_pLast2DPrimTex;  /* 0x103a3df8 */
#pragma bss_seg(".datz$103a3dfc")
float g_fFloraCenterX;  /* 0x103a3dfc */
#pragma bss_seg(".datz$103a3e00")
float g_fFloraCenterY;  /* 0x103a3e00 */
#pragma bss_seg(".datz$103a3e04")
float g_fFloraCenterZ;  /* 0x103a3e04 */
#pragma bss_seg(".datz$103a3e08")
float g_fFloraRadiusSquared;  /* 0x103a3e08 */
#pragma bss_seg(".datz$103a3e0c")
T3DFloraObject* g_pFloraObjects;  /* 0x103a3e0c */
#pragma bss_seg(".datz$103a3e10")
int g_iFloraCount;  /* 0x103a3e10 */
#pragma bss_seg(".datz$103a3e14")
int s_iNumD3DVertsA;  /* 0x103a3e14 */
#pragma bss_seg(".datz$103a3e18")
int s_iNumDeferred2DItemsA;  /* 0x103a3e18 */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$103a3e1c")
int g_0x103a3e1c;            /* 0x103a3e1c */
#pragma bss_seg()
