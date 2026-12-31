// COMPILE_FLAGS: /O2
/* T3ddev.cpp's data. The section name gives each zero-filled one its address; the others follow each other from 0x100f8500 on, and
   data_names.csv has the first. Names as in the Mac client's symbols, unless T3ddev.h says otherwise. */
#include "T3ddev.h"

/* no code of the DLL uses these four, and the Mac and PPC clients' data doesn't have them: they keep their addresses for names */
float g_0x100f8500[41] = {  /* 0x100f8500 */
    60.0f, 60.0f, 68.0f, 76.0f, 84.0f, 92.0f, 100.0f, 108.0f, 116.0f, 124.0f,
    132.0f, 140.0f, 148.0f, 156.0f, 164.0f, 172.0f, 180.0f, 188.0f, 196.0f, 204.0f,
    212.0f, 220.0f, 228.0f, 236.0f, 244.0f, 252.0f, 260.0f, 268.0f, 276.0f, 284.0f,
    292.0f, 300.0f, 308.0f, 316.0f, 324.0f, 332.0f, 340.0f, 348.0f, 356.0f, 364.0f,
    372.0f,
};
float g_0x100f85a4 = 6.0f;  /* 0x100f85a4 */
float g_0x100f85a8 = 320.0f;  /* 0x100f85a8 */
float g_0x100f85ac = 195.0f;  /* 0x100f85ac */
/* these three are used */
int rainRed = 96;  /* 0x100f85b0 */
int rainGreen = 96;  /* 0x100f85b4 */
int rainBlue = 96;  /* 0x100f85b8 */
/* 0x100f85bc; no code uses these either, so the same goes for them. One variable, or the zeros would not be here */
int g_0x100f85bc[5] = { 0, 25000000, 0, 1, 0 };

#pragma bss_seg(".datz$103cce90")
unsigned int deferred_polygon_count;  /* 0x103cce90 */
#pragma bss_seg(".datz$103cce94")
unsigned int d3d_trans_line_vertex_count;  /* 0x103cce94 */
#pragma bss_seg(".datz$103cce98")
unsigned int deferred_trans_polygon_count;  /* 0x103cce98 */
#pragma bss_seg(".datz$103cce9c")
unsigned int d3d_render_vertex_index_count;  /* 0x103cce9c */
#pragma bss_seg(".datz$103ccea0")
BITMAPINFOHEADER bmi;  /* 0x103ccea0 */
#pragma bss_seg(".datz$103cced0")
T3DDeferredOverlay g_aDeferredOverlay[1000];  /* 0x103cced0 */
#pragma bss_seg(".datz$103d7ab0")
_deferredTnLPoly_tag g_aOpaqueTnLPolys[5000];  /* 0x103d7ab0 */
#pragma bss_seg(".datz$103eb330")
T3D_FONT* paActiveFonts[32]; /* 0x103eb330 */
#pragma bss_seg(".datz$103eb3b0")
T3DDeferredText* s_firstDeferredOverlay;  /* 0x103eb3b0 */
#pragma bss_seg(".datz$103eb3b4")
unsigned int d3d_vertex_index_count;  /* 0x103eb3b4 */
#pragma bss_seg(".datz$103eb3b8")
D3DTLVERTEX2 d3d_trans_point_vertex_table[5000];          /* 0x103eb3b8 */
#pragma bss_seg(".datz$104124b8")
T3DDeferredPolygon deferred_polygon_table[15000];  /* 0x104124b8 */
#pragma bss_seg(".datz$10478d58")
unsigned int d3d_additive_point_vertex_count;  /* 0x10478d58 */
#pragma bss_seg(".datz$10478d60")
D3DTLVERTEX2 d3d_opaque_line_vertex_table[5000];          /* 0x10478d60 */
#pragma bss_seg(".datz$1049fe60")
D3DTLVERTEX2 d3d_additive_line_vertex_table[5000];          /* 0x1049fe60 */
#pragma bss_seg(".datz$104c6f60")
unsigned int d3d_trans_vertex_count;  /* 0x104c6f60 */
#pragma bss_seg(".datz$104c6f68")
D3DTLVERTEX2 d3d_opaque_point_vertex_table[5000];          /* 0x104c6f68 */
#pragma bss_seg(".datz$104ee068")
T3DDeferredText s_aDeferredOverlays[800];  /* 0x104ee068 */
#pragma bss_seg(".datz$104f9be8")
T3DDeferredText s_aDeferredText[800];  /* 0x104f9be8 */
#pragma bss_seg(".datz$10503e68")
unsigned short d3d_trans_vertex_index_table[60000];  /* 0x10503e68 */
#pragma bss_seg(".datz$10521328")
unsigned int d3d_additive_line_vertex_count;  /* 0x10521328 */
#pragma bss_seg(".datz$10521330")
_deferredTnLPoly_tag g_aWorldAlphaTnLPolys[10000];  /* 0x10521330 */
#pragma bss_seg(".datz$10548430")
unsigned int d3d_opaque_line_vertex_count;  /* 0x10548430 */
#pragma bss_seg(".datz$10548434")
unsigned int d3d_opaque_point_vertex_count;  /* 0x10548434 */
#pragma bss_seg(".datz$10548438")
T3DDeferredPolygon deferred_trans_polygon_table[15000];  /* 0x10548438 */
#pragma bss_seg(".datz$105aecd8")
unsigned int d3d_trans_vertex_index_count;  /* 0x105aecd8 */
#pragma bss_seg(".datz$105aece0")
D3DTLVERTEX2 d3d_trans_line_vertex_table[5000];          /* 0x105aece0 */
#pragma bss_seg(".datz$105d5de0")
_deferredTnLPoly_tag g_aChromaTnLPolys[5000];  /* 0x105d5de0 */
#pragma bss_seg(".datz$105e9660")
unsigned int d3d_vertex_count;  /* 0x105e9660 */
#pragma bss_seg(".datz$105e9668")
D3DTLVERTEX2 d3d_additive_point_vertex_table[5000];          /* 0x105e9668 */
#pragma bss_seg(".datz$10610768")
unsigned int d3d_trans_point_vertex_count;  /* 0x10610768 */
#pragma bss_seg(".datz$1061076c")
unsigned short d3d_vertex_index_table[60000];  /* 0x1061076c */
#pragma bss_seg(".datz$1062dc30")
T3DDeferred2DItem g_aDeferred2DItems[5000];  /* 0x1062dc30 */
#pragma bss_seg(".datz$10637870")
int g_iNumDeferred2DItems;  /* 0x10637870 */
#pragma bss_seg(".datz$10637874")
int g_bForceClear;  /* 0x10637874 */
#pragma bss_seg(".datz$10637878")
int g_bRenderSceneCalled;  /* 0x10637878 */
#pragma bss_seg(".datz$1063787c")
int g_iNumTnLtriangles;  /* 0x1063787c */
#pragma bss_seg(".datz$10637880")
int g_iNumTnLtrianglesOpaque;  /* 0x10637880 */
#pragma bss_seg(".datz$10637884")
int g_iNumTnLtrianglesChroma;  /* 0x10637884 */
#pragma bss_seg(".datz$10637888")
int g_iNumTnLtrianglesAlpha;  /* 0x10637888 */
#pragma bss_seg(".datz$1063788c")
int g_iNumTnLtrianglesFlora;  /* 0x1063788c */
#pragma bss_seg(".datz$10637890")
T3D_FONT* pFPSOverlay; /* 0x10637890 */
#pragma bss_seg(".datz$10637898")
IDirect3DIndexBuffer8* g_pIndexBuffer;  /* 0x10637898 */
#pragma bss_seg(".datz$106378a0")
IDirect3DVertexBuffer8* g_pOpaqueVertexBuffer;  /* 0x106378a0 */
#pragma bss_seg(".datz$106378a4")
T3DTnLVertex* g_pOpaqueVertexBufferData;  /* 0x106378a4 */
#pragma bss_seg(".datz$106378a8")
bool g_bOpaqueVertexBufferLocked;  /* 0x106378a8 */
#pragma bss_seg(".datz$106378ac")
int g_iNumOpaqueVertices;  /* 0x106378ac */
#pragma bss_seg(".datz$106378b0")
IDirect3DVertexBuffer8* g_pChromaVertexBuffer;  /* 0x106378b0 */
#pragma bss_seg(".datz$106378b4")
T3DTnLVertex* g_pChromaVertexBufferData;  /* 0x106378b4 */
#pragma bss_seg(".datz$106378b8")
bool g_bChromaVertexBufferLocked;  /* 0x106378b8 */
#pragma bss_seg(".datz$106378bc")
int g_iNumChromaVertices;  /* 0x106378bc */
#pragma bss_seg(".datz$106378c0")
IDirect3DVertexBuffer8* g_pWorldAlphaVertexBuffer;  /* 0x106378c0 */
#pragma bss_seg(".datz$106378c4")
T3DTnLVertex* g_pWorldAlphaVertexBufferData;  /* 0x106378c4 */
#pragma bss_seg(".datz$106378c8")
bool g_bWorldAlphaVertexBufferLocked;  /* 0x106378c8 */
#pragma bss_seg(".datz$106378cc")
int g_iNumWorldAlphaVertices;  /* 0x106378cc */
#pragma bss_seg(".datz$106378d4")
int g_iNumChrAlphaVertices;  /* 0x106378d4 */
#pragma bss_seg(".datz$106378d8")
int g_iNumDeferredOpaquePolys;  /* 0x106378d8 */
#pragma bss_seg(".datz$106378dc")
int g_iNumDeferredChromaPolys;  /* 0x106378dc */
#pragma bss_seg(".datz$106378e0")
int g_iNumDeferredWorldAlphaPolys;  /* 0x106378e0 */
#pragma bss_seg(".datz$106378e8")
IDirect3DIndexBuffer8* g_pD3DIndexBuffer;  /* 0x106378e8 */
#pragma bss_seg(".datz$106378ec")
unsigned int g_iNumD3DIndices;  /* 0x106378ec */
#pragma bss_seg(".datz$106378f0")
IDirect3DVertexBuffer8* g_pD3DVertexBuffer;  /* 0x106378f0 */
#pragma bss_seg(".datz$106378fc")
unsigned int g_iNumD3DVertices;  /* 0x106378fc */
#pragma bss_seg(".datz$10637900")
IDirect3DIndexBuffer8* g_pD3DTransIndexBuffer;  /* 0x10637900 */
#pragma bss_seg(".datz$10637904")
unsigned int g_iNumD3DTransIndices;  /* 0x10637904 */
#pragma bss_seg(".datz$10637908")
IDirect3DVertexBuffer8* g_pD3DTransVertexBuffer;  /* 0x10637908 */
#pragma bss_seg(".datz$10637914")
unsigned int g_iNumD3DTransVertices;  /* 0x10637914 */
#pragma bss_seg(".datz$10637918")
int g_bDoDetailNow;  /* 0x10637918 */
#pragma bss_seg(".datz$1063791c")
int g_bDoSingleDetailNow;  /* 0x1063791c */
#pragma bss_seg(".datz$10637920")
int g_bTintSecondLayer;  /* 0x10637920 */
#pragma bss_seg(".datz$10637924")
float g_fCurrSingleDetailScale;  /* 0x10637924 */
#pragma bss_seg(".datz$10637928")
int d3d_fog_enabled_mode;  /* 0x10637928 */
#pragma bss_seg(".datz$10637944")
int g_iMemoryUsedForGlobalTextures;  /* 0x10637944 */
#pragma bss_seg(".datz$10637948")
int g_iMemoryUsedForZoneTextures;  /* 0x10637948 */
#pragma bss_seg(".datz$1063794c")
int g_iMemoryUsedForUITextures;  /* 0x1063794c */
#pragma bss_seg(".datz$10637950")
int g_iNumberOfTexturesGlobal;  /* 0x10637950 */
#pragma bss_seg(".datz$10637954")
int g_iNumberOfTexturesZone;  /* 0x10637954 */
#pragma bss_seg(".datz$10637958")
int g_iNumberOfTexturesUI;  /* 0x10637958 */
#pragma bss_seg(".datz$10637960")
char szFrameRate[128];  /* 0x10637960 */
#pragma bss_seg(".datz$106379e0")
char szCounter[128];  /* 0x106379e0 */
#pragma bss_seg(".datz$10637a60")
char szCounter2[128];  /* 0x10637a60 */
#pragma bss_seg(".datz$10637ae0")
char szTex[128];  /* 0x10637ae0 */
#pragma bss_seg(".datz$10637b60")
char szTex1[128];  /* 0x10637b60 */
#pragma bss_seg(".datz$10637be0")
char szTex2[128];  /* 0x10637be0 */
#pragma bss_seg(".datz$10637c60")
char szTex3[128];  /* 0x10637c60 */
#pragma bss_seg(".datz$10637ce0")
char szPolyTable0[128];  /* 0x10637ce0 */
#pragma bss_seg(".datz$10637d60")
char szPolyTable1[128];  /* 0x10637d60 */
#pragma bss_seg(".datz$10637de0")
char szPolyTable2[128];  /* 0x10637de0 */
#pragma bss_seg(".datz$10637e60")
char szPolyTable3[128];  /* 0x10637e60 */
#pragma bss_seg(".datz$10637ee0")
char szPolyTable4[128];  /* 0x10637ee0 */
#pragma bss_seg(".datz$10637f60")
char szPolyTable5[128];  /* 0x10637f60 */
#pragma bss_seg(".datz$10637fe0")
unsigned int unFrameCounter;  /* 0x10637fe0 */
#pragma bss_seg(".datz$10637fec")
unsigned int timeStart;  /* 0x10637fec */
#pragma bss_seg(".datz$10637ff0")
int g_iNumDeferredOverlays;  /* 0x10637ff0 */
#pragma bss_seg(".datz$10637ff4")
int s_iNumDeferredText;  /* 0x10637ff4 */
#pragma bss_seg(".datz$10637ff8")
int s_iNumDeferredOverlays;  /* 0x10637ff8 */
#pragma bss_seg(".datz$10637ffc")
HDC scratchDC;  /* 0x10637ffc */
#pragma bss_seg(".datz$10638000")
HBITMAP scratchBitmap;  /* 0x10638000 */
#pragma bss_seg(".datz$10638004")
unsigned int* pBitmapBits;  /* 0x10638004 */
#pragma bss_seg(".datz$1063800c")
int iNumActiveFonts;  /* 0x1063800c */
#pragma bss_seg()

#pragma bss_seg(".datz$10646830")
int HInt;  /* 0x10646830: t3dDoFPSOverlay shows it, but nothing in the DLL sets it: always 0 */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours. The
   Mac client's symbols name none of them; for most of the single numbers they leave a gap of the same size at the same place. So they
   keep their addresses for names */
#pragma bss_seg(".datz$103cc850")
char g_0x103cc850[1600];           /* 0x103cc850 */
#pragma bss_seg(".datz$103ccec8")
char g_0x103ccec8[8];              /* 0x103ccec8 */
#pragma bss_seg(".datz$104f82e8")
char g_0x104f82e8[6400];           /* 0x104f82e8 */
#pragma bss_seg(".datz$10637894")
int g_0x10637894;                  /* 0x10637894 */
#pragma bss_seg(".datz$1063789c")
int g_0x1063789c;                  /* 0x1063789c */
#pragma bss_seg(".datz$106378d0")
int g_0x106378d0;                  /* 0x106378d0 */
#pragma bss_seg(".datz$106378e4")
int g_0x106378e4;                  /* 0x106378e4 */
#pragma bss_seg(".datz$106378f4")
int g_0x106378f4[2];               /* 0x106378f4 */
#pragma bss_seg(".datz$1063790c")
int g_0x1063790c[2];               /* 0x1063790c */
#pragma bss_seg(".datz$1063792c")
int g_0x1063792c[5];               /* 0x1063792c */
#pragma bss_seg(".datz$10637940")
extern "C" { int bBars; }           /* 0x10637940: exported by this name */
#pragma bss_seg(".datz$10637fe4")
int g_0x10637fe4[2];               /* 0x10637fe4 */
#pragma bss_seg(".datz$10638008")
int g_0x10638008;                  /* 0x10638008 */
#pragma bss_seg()
#pragma bss_seg(".datz$1063795c")
int g_0x1063795c;            /* 0x1063795c: by its place next to g_iNumberOfTexturesUI perhaps the Mac client's tempFirst; no code shows it */
#pragma bss_seg()
