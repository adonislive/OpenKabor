/* T3ddev.h -- drawing through the 3D device. "T3ddev" is a hint from the Mac client's file list (SRC/render/t3ddev.cpp); nothing in this
   DLL names the file. Names of the data and of the functions as in the Mac client's symbols, unless marked as ours. The names of the
   records and of their members are ours, unless their comment says whose they are. */
#ifndef T3DDEV_H
#define T3DDEV_H

#include "T3ddevi.h"
#include "T3dbminfo.h"                  /* the texture (T3D_tagBMINFO) and the detail palettes */
#include "Camera.h"
#include "T3drgb.h"
extern "C" {
#include "Geom.h"
#include "RenderFunctions.h"            /* D3DTLVERTEX2 */
}
struct T3D_RENDERINFO;                  /* Renderinfo.h: how a surface is drawn */
struct WorldLight;                      /* Zoneapi.h: a T3D_POINTLIGHT or a DirectionalLight (Lightapi.h), as its type says */

struct T3DDeferredPolygon {             /* a triangle that waits */
    unsigned int flags;                 /* 0x00 how it is drawn; 0: solid; 1: wireframe (a solid triangle with it is never drawn:
                                           t3dRenderDeferredTriangleList 0x100680b0 takes only those with 0); 2: see-through; 4: added to
                                           the picture; 8 alone: with a limit for its transparent points */
    T3D_tagBMINFO* texture;             /* 0x04 */
    float details;                      /* 0x08 not 0: this is the triangle of a finer texture over another one; the bits of a
                                           T3D_DETAIL_MAKE */
    int pointCount;                     /* 0x0C always 3 */
    int field_10;                       /* 0x10 nothing in the DLL or the Mac client sets or reads it */
    unsigned short* indices;            /* 0x14 three */
    T3DDeferredPolygon* next;           /* 0x18 */
};

struct _deferredTnLPoly_tag;

struct T3DPoint {                       /* a point of a polygon that is being clipped, 0x30 bytes; our name */
    float x, y, z;                      /* 0x00 */
    float field_0C;                     /* 0x0C only copied along with the whole point; the Mac and PPC loaders leave it alone too */
    float u, v;                         /* 0x10 */
    T3D_XYZ normal;                     /* 0x18 in the world */
    int r, g, b;                        /* 0x24 */
};

struct _deferredTnLPoly_tag {           /* a triangle of _t3dRenderBuffer's */
    _deferredTnLPoly_tag* next;         /* 0x00 */
    unsigned short indices[3];          /* 0x04 */
    short kind;                         /* 0x0A -1: a second or finer texture over a triangle that is there already; -2: plants; above 0:
                                           added to the picture */
    int field_0C;                       /* 0x0C nothing in the DLL sets or reads it, nor does the Mac client's _t3dRenderDeferredTnLPolys */
};

typedef struct _T3D_tagRENDERCONTEXT {  /* the render context, 0x614 bytes, made by t3dCreateRenderContext 0x1005ec10; the name is the Mac
                                           and PPC clients' (s3dLightWorldDMSprite2), the fields' names are ours, with the words of the exports
                                           t3dGetRenderContext... and t3dSetRenderContext.... A field with a number for a name: no code was
                                           found that shows what it is for; its line says what is done with it. The Mac client's record has the
                                           same layout; there and in the PPC client all functions were looked through, and they set, free or read
                                           these fields as ours do, but no more.
                                           pad_...: no code was found that uses it */
    char pad_000[0x108];
    void* paletteEntries;               /* 0x108 t3dSetRenderContextRGBModel: the palPalEntry of the Palette it is given; never read */
    char pad_10C[0x14];
    unsigned char* ditherTable;         /* 0x120 _t3dgGlobals.ditherTable; never read */
    char pad_124[0xC];
    int field_130, field_134;           /* 0x130 set to 0, never read */
    unsigned char* shadeTable;          /* 0x138 64 x 256 bytes: each brightness for each of 64 shades, the 32nd as it is; made by t3dSetRenderContextRGBModel
                                           0x1005f4b0 or t3dSetRenderContextHybridColorModel 0x1005f5b0; never read */
    char pad_13C[0x2C];
    int field_168;                      /* 0x168 set to 0, never read */
    void* field_16C;                    /* 0x16C set to 0, and freed with the context; nothing puts memory in it */
    char pad_170[0x14];
    unsigned int time;                  /* 0x184 in milliseconds */
    int field_188;                      /* 0x188 the camera's field_40, never read */
    void* renderBuffer;                 /* 0x18C the camera's */
    int width, height;                  /* 0x190 of the part of the screen that is drawn to */
    float scaleX;                       /* 0x198 half of width: from a direction to a place on the screen */
    float scaleY;                       /* 0x19C half of height */
    float nearZ;                        /* 0x1A0 the camera's hither */
    float scaleZ;                       /* 0x1A4 */
    float farZ;                         /* 0x1A8 the camera's yon */
    float minusCameraX, minusCameraY, minusCameraZ;     /* 0x1AC added to a place in the world: from the camera to there */
    float torchRed, torchGreen, torchBlue;      /* 0x1B8 the color of torchPointLight times its radius squared / 20; with rgbModel 0 only torchRed, from its
                                           intensity */
    struct T3D_POINTLIGHT* torchPointLight; /* 0x1C4 the light of the actor the camera goes with, 0: none. The _t3dLoadClipVert...Gouraud functions
                                           leave it out of the lights they go through, s3dLightWorldDMSpriteInWorldSpace 0x1004d1b0
                                           does not */
    int type;                           /* 0x1C8 always 0x37 */
    char pad_1CC[0x4C];
    int bClearRenderBuffer;             /* 0x218 this one and the next three are set and handed out, and nothing else reads them */
    unsigned char backgroundPen;        /* 0x21C a color's number in the palette, as transparentPen */
    T3D_RGB backgroundRGB;              /* 0x21D */
    unsigned char transparentPen;       /* 0x221 */
    char pad_222[2];
    float worldToEye[3][3];             /* 0x224 from the world's directions to the camera's; column 2 is the one it looks along */
    float worldToClipX[3];              /* 0x248 column 0 times the cotangent of the view's half angle: gives x so that a point in view has
                                           -z <= x <= z */
    float worldToClipY[3];              /* 0x254 column 1 times that and the camera's aspectRatio, the same for y */
    float worldToScreenX[3];            /* 0x260 worldToClipX times scaleX: gives x on the screen, times z, from the middle
                                           (t3dWorldSpaceToScreenSpace 0x1005f8d0) */
    float worldToScreenY[3];            /* 0x26C worldToClipY times scaleY */
    int maxPolygonPoints;               /* 0x278 0x400 */
    T3D_XYZ* polygonPoints;             /* 0x27C as many places; t3dDeferPolygon 0x10066740 takes a polygon's points from here by
                                           number. No code was found that fills it */
    int field_280;                      /* 0x280 set to 0, never read */
    void* field_284;                    /* 0x284 set to 0, and freed with the context; nothing puts memory in it */
    int field_288;                      /* 0x288 set to 0, and nothing sets it to anything else; not 0: _t3dPaint2DSprite 0x10046c00 draws every sprite
                                           with light method 0x400 */
    int polygonCount;                   /* 0x28C drawn since the frame began (t3dGetPolygonCount 0x1005f8b0), without those the
                                           card turns; "SW Polys" in t3dDoFPSOverlay */
    int regionCount;                    /* 0x290 drawn since the frame began (t3dGetRegionCount 0x1005f8c0) */
    float ambientIntensity;             /* 0x294 the region's light, when rgbModel is 0 */
    float ambientRed, ambientGreen, ambientBlue;        /* 0x298 the region's light, when it is not */
    unsigned int lightCount;            /* 0x2A4 */
    struct WorldLight** lights;         /* 0x2A8 the region's (T3D_REGIONDYNAMICINFO) */
    T3D_XYZ normal;                     /* 0x2AC of the polygon that is being drawn */
    unsigned int maxClipVertices;       /* 0x2B8 how many points the clipping lists hold (_t3dCreateClippingLists 0x10042140) */
    void* clipDistances;                /* 0x2BC 6 floats for each: how far each point is inside each plane of the view */
    T3DPoint* clipVertA;                /* 0x2C0 the points turned into the camera's directions; the Mac's _t3dLoadClipVertA... fill it */
    T3DPoint* clipVertB;                /* 0x2C4 the other list the clipping works in */
    T3DPoint* clipVertWorld;            /* 0x2C8 the points in the world */
    char pad_2CC[0x74];
    T3D_XYZ cameraPosition;             /* 0x340 in the world: minus minusCameraX, Y, Z */
    T3D_XYZ* spriteVertices;            /* 0x34C s3dPaintRegionDMSprite 0x10049f70: the points of the DM sprite being drawn */
    T3D_XYZ* spriteNormals;             /* 0x350 the same: their normals */
    char pad_354[0x70];
    int field_3C4;                      /* 0x3C4 set to 1, never read */
    char pad_3C8[8];
    int levelOfDetail;                  /* 0x3D0 of the actor that is being drawn */
    struct T3D_HIERARCHICALSPRITEINSTANCE* sprite;       /* 0x3D4 the sprite that is being drawn; it can be of any type, not only of this one */
    unsigned int numUserDefinedRenderMethods;   /* 0x3D8 how many userDefinedRenderMethods has; a render method with 0x80000000 set is a place in it */
    unsigned int* userDefinedRenderMethods;     /* 0x3DC each 7 at first */
    int fogControl;                     /* 0x3E0 0, 1 or 2; this one and the next five are kept, but nothing is drawn by them:
                                           the fog that is seen is t3dSetFog's 0x1006bed0 */
    float noFogDistance;                /* 0x3E4 */
    float maxFogDistance;               /* 0x3E8 */
    float inverseMaxFogDistance;        /* 0x3EC 1 / maxFogDistance */
    float sixteenthMaxFogDistance;      /* 0x3F0 maxFogDistance / 16 */
    float fogStartDistance;             /* 0x3F4 noFogDistance with fogControl 2, else 0 (t3dRenderPartialScene 0x1005fa20) */
    int regionClipFlags;                /* 0x3F8 the planes of the view the region crosses; clipFlags goes back to it after each sprite */
    int clipFlags;                      /* 0x3FC the planes that what is being drawn crosses (the Mac's _t3dSetSpriteClipFlags 0x10047a60): 1, 2
                                           below and above, 4, 8 left and right, 0x10 near, 0x20 far */
    float viewSlopeX, viewSlopeY;       /* 0x400 the slopes of the view's sides, against x and y */
    float clipRadiusFactorX, clipRadiusFactorY; /* 0x408 the squares of these + 1: a radius squared times it is the bound for a ball's distance */
    int maxDrawItems;                   /* 0x410 how many drawItems has room for */
    int numDrawItems;                   /* 0x414 */
    int drawItemIndex;                  /* 0x418 the one that is being drawn; s3dProcessDMSprite 0x10050e20 keeps it and puts it back */
    void* drawItems;                    /* 0x41C the region's actors that are to be drawn, 0x14 bytes each (t3dRenderPartialScene) */
    int field_420;                      /* 0x420 neither set nor read */
    int field_424;                      /* 0x424 set to 1, never read; perhaps, by its place, how many the next two have room for */
    void* field_428;                    /* 0x428 0xC bytes of memory, made and freed with the context, never used */
    void* field_42C;                    /* 0x42C 4 bytes of memory, the same: never used */
    int maxDagStackEntries;             /* 0x430 0x40 */
    void* dagStack;                     /* 0x434 as many entries of 8 bytes (_t3dCreateDagStack 0x10043b10) */
    int bZBuffering;                    /* 0x438 set, never read */
    int field_43C;                      /* 0x43C set to 0 with each frame, never read */
    char pad_440[0x20];
    float viewCotangentY;               /* 0x460 the camera's, as the next four */
    float viewCotangentX;               /* 0x464 */
    float viewCotangentProduct;         /* 0x468 */
    float inverseCotangentXSquared;     /* 0x46C */
    float inverseCotangentYSquared;     /* 0x470 */
    int bMipMapsEnabled;                /* 0x474 nothing in the DLL sets it (t3dGetRenderContextMipMapsEnabled 0x1005f250 gives it) */
    float mipMapSharpness;              /* 0x478 the same (t3dGetRenderContextMipMapSharpness 0x1005f260) */
    char pad_47C[0x20];
    int field_49C;                      /* 0x49C set to 0, never read */
    char pad_4A0[0xC];
    int bMMXEnabled;                    /* 0x4AC set and handed out; nothing else reads it */
    int rgbModel;                       /* 0x4B0 0: a light has one brightness (ambientIntensity, torchRed), else a red, a green and a blue part */
    int field_4B4;                      /* 0x4B4 set to 0, also by t3dSetRenderContextRGBModel; never read */
    char pad_4B8[0xC];
    int field_4C4, field_4C8, field_4CC;        /* 0x4C4 set to 0, never read */
    int hybridColorModel;               /* 0x4D0 set, never read */
    int bTessellation;                  /* 0x4D4 this one and the next three about tessellation are set and never read */
    int field_4D8;                      /* 0x4D8 set to 0, never read */
    float tessellationIntensityThreshold;       /* 0x4DC */
    float tessellationAngleThreshold;   /* 0x4E0 its cosine; -1 for none */
    int bTessellationMultiPolygon;      /* 0x4E4 */
    int field_4E8;                      /* 0x4E8 set to 0, never read */
    float solidFillDistance;            /* 0x4EC nearZ and texture2TexturedProportion of the way from there to farZ (t3dRenderPartialScene) */
    float texture2Texture4Area;         /* 0x4F0 texture2Texture4Proportion of width x height (the same) */
    float texture2TexturedProportion;   /* 0x4F4 1 - the Texture2SolidFillProportion */
    float texture2Texture4Proportion;   /* 0x4F8 */
    int bTexture2Proportions;           /* 0x4FC 1 when one of the two proportions is above 0 */
    void* memory;                       /* 0x500 t3dCreateRenderContext's; the record starts at the next 32 */
    int field_504;                      /* 0x504 set to 0, never read */
    float left;                         /* 0x508 the camera's renderWindowLeft */
    float top;                          /* 0x50C the camera's renderWindowTop */
    float cotangentX, cotangentY;       /* 0x510 the camera's */
    Frustum frustum;                    /* 0x518 the space the camera sees (t3dSetCameraFrustum 0x10041df0) */
    int maxPoints;                      /* 0x5F0 how many points the buffers below hold (s3dReallocateDMSpriteRenderContextPools 0x10050c80); 0 at first, though
                                           t3dCreateRenderContext makes them for 1000 */
    int maxFaces;                       /* 0x5F4 how many faces faceSides holds, 1000 at first */
    T3D_XYZ* points;                    /* 0x5F8 of the mesh that is being drawn, as the camera sees them */
    T3D_RGBUNION* colors;               /* 0x5FC of the points of the mesh that is being drawn */
    T3D_RGBUNION* specularColors;       /* 0x600 the same, before the tint of their material (s3dPaintSkinDMSprite2 0x1004a940);
                                           s3dTransformDMSpriteToD3DScreenSpace2 0x10053560 hands them on as the points' second colors */
    unsigned char* faceSides;           /* 0x604 for each of its faces: 0 not to be seen, 1 seen from the front, 2 from behind */
    unsigned char* pointsInView;        /* 0x608 for each of its points: 1 when a face that is seen uses it */
    void* pointClipFlags;               /* 0x60C for each of its points: the planes it is outside of, as clipFlags
                                           (s3dSetDMSpriteClipFlagsInEyeSpace 0x10050770) */
    void* pointVertexIndexes;           /* 0x610 for each of its points: which vertex of the vertex buffer it became
                                           (s3dTransformDMSpriteToD3DScreenSpace 0x10052b50) */
} T3D_RENDERCONTEXT;

/* as RGBA_MAKE in DirectX's d3dtypes.h */
#define T3D_RGBA_MAKE(r, g, b, a) ((D3DCOLOR)(((a) << 24) | ((r) << 16) | ((g) << 8) | (b)))

/* T3DDeferredPolygon's details: the palette, from 1, and for each point the number of the finer texture; with 0x80 it
   shows there, less with the distance, without it not at all */
#define T3D_DETAIL_MAKE(palette, a, b, c) ((((palette) & 0x7F) << 24) | ((BYTE)(a) << 16) | ((BYTE)(b) << 8) | (BYTE)(c))      /* our name */

#define D3DFVF_T3D (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_SPECULAR | D3DFVF_TEX1)     /* our name */

struct T3DTnLVertex {                   /* a point in the world, as D3DFVF_T3D_TNL says; our name */
    float x, y, z;                      /* 0x00 */
    D3DCOLOR diffuse;                   /* 0x0C */
    float u, v;                         /* 0x10 */
};

#define D3DFVF_T3D_TNL (D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1)      /* our name */

class CD3DFont;                         /* d3dfont.h */

struct T3D_FONT {                       /* 0xD8 bytes; the name is the Mac and PPC clients' (CDisplay::WriteTextHD takes it) */
    union {
        CD3DFont* d3dFont;
        HFONT hFont;                    /* with bGDI */
    };
    char name[200];                     /* 0x04 */
    DWORD height;                       /* 0xCC */
    DWORD flags;                        /* 0xD0 */
    int bGDI;                           /* 0xD4 a font of Windows; for texts on overlays */
};

typedef struct T3D_tagOVERLAY {         /* a picture in front of the 3D view, 0x18 bytes; the name is the Mac and PPC clients'
                                           (CDisplay::DrawOverlay takes it) */
    int width, height;                  /* 0x00 */
    int flags;                          /* 0x08 1: only sets field_28 of a T3DDeferredOverlay, which nothing reads; 2: the texture belongs
                                           to somebody else */
    IDirect3DTexture8* texture;         /* 0x0C */
    IDirect3DTexture8** textures;       /* 0x10 six instead of the one */
    T3D_tagBMINFO* source;              /* 0x14 the texture it was opened with */
} T3D_OVERLAY;

struct T3DDeferredOverlay {             /* 0x2C bytes */
    IDirect3DTexture8* texture;         /* 0x00 */
    IDirect3DTexture8** textures;       /* 0x04 */
    int x, y;                           /* 0x08 where on the screen */
    float width, height;                /* 0x10 */
    RECT part;                          /* 0x18 what is drawn of it */
    int field_28;                       /* 0x28 1 if the overlay has flag 1, else 0; nothing reads it, in the DLL or the Mac client. The game
                                           makes its overlays with flag 1 (CDisplay::LoadOverlay 0x004a9756) */
};

struct T3DDeferredText {                /* 0x34 bytes */
    T3D_OVERLAY* overlay;               /* 0x00 what the text is written on, if it is */
    T3DDeferredText* next;              /* 0x04 the texts on overlays, those of one overlay together */
    T3D_FONT* font;                     /* 0x08 */
    T3D_XYZ point;                      /* 0x0C */
    int field_18[3];                    /* 0x18 no function uses it; the clients' t3dDeferTextW leaves it alone too */
    D3DCOLOR color;                     /* 0x24 */
    DWORD flags;                        /* 0x28 */
    int length;                         /* 0x2C */
    wchar_t* text;                      /* 0x30 */
};

struct T3DDeferred2DItem {              /* in the order of drawing; our name */
    int type;                           /* 0x00 1: a line, rectangle or square (2dpoly.h), 2: an overlay, 3: a text, 4: a cached text,
                                           5: a cached name tag, -1: drawn already */
    int index;                          /* 0x04 in the list of its type */
};

extern "C" {
extern int g_iNumDeferred2DItems;           /* 0x10637870 */
extern T3DDeferred2DItem g_aDeferred2DItems[5000];  /* 0x1062dc30 */
extern T3DDeferredOverlay g_aDeferredOverlay[1000]; /* 0x103cced0 */
extern T3D_FONT* paActiveFonts[32];         /* 0x103eb330 */
extern T3DDeferredText* s_firstDeferredOverlay;     /* 0x103eb3b0: the first text on an overlay */
extern T3DDeferredText s_aDeferredOverlays[800];    /* 0x104ee068; our name */
extern int s_iNumDeferredOverlays;          /* 0x10637ff8 */
extern T3D_FONT* pFPSOverlay;               /* 0x10637890 */
/* t3dDoFPSOverlay's own: */
extern char szFrameRate[128];               /* 0x10637960 */
extern char szCounter[128];                 /* 0x106379e0 */
extern char szCounter2[128];                /* 0x10637a60 */
extern char szTex[128];                     /* 0x10637ae0 */
extern char szTex1[128];                    /* 0x10637b60 */
extern char szTex2[128];                    /* 0x10637be0 */
extern char szTex3[128];                    /* 0x10637c60 */
extern char szPolyTable0[128];              /* 0x10637ce0 */
extern char szPolyTable1[128];              /* 0x10637d60 */
extern char szPolyTable2[128];              /* 0x10637de0 */
extern char szPolyTable3[128];              /* 0x10637e60 */
extern char szPolyTable4[128];              /* 0x10637ee0 */
extern char szPolyTable5[128];              /* 0x10637f60 */
extern unsigned int unFrameCounter;         /* 0x10637fe0 */
extern unsigned int timeStart;              /* 0x10637fec */

extern HDC scratchDC;                       /* 0x10637ffc */
extern int iNumActiveFonts;                 /* 0x1063800c */
extern int g_bForceClear;                   /* 0x10637874 */
extern int g_bRenderSceneCalled;            /* 0x10637878: the 2D items of this frame are drawn already */
extern BITMAPINFOHEADER bmi;                /* 0x103ccea0 */
extern HBITMAP scratchBitmap;               /* 0x10638000 */
extern unsigned int* pBitmapBits;           /* 0x10638004 */
extern float sphere_points[12][3];          /* 0x100f85d8; this name and the next are ours */
extern int sphere_triangles[20][3];         /* 0x100f8668 */
extern int g_iNumTnLtriangles;              /* 0x1063787c */
extern int g_iNumTnLtrianglesOpaque;        /* 0x10637880 */
extern int g_iNumTnLtrianglesChroma;        /* 0x10637884 */
extern int g_iNumTnLtrianglesAlpha;         /* 0x10637888 */
extern int g_iNumTnLtrianglesFlora;         /* 0x1063788c */
extern IDirect3DIndexBuffer8* g_pIndexBuffer;               /* 0x10637898 */
extern IDirect3DVertexBuffer8* g_pOpaqueVertexBuffer;       /* 0x106378a0 */
extern T3DTnLVertex* g_pOpaqueVertexBufferData;             /* 0x106378a4 */
extern bool g_bOpaqueVertexBufferLocked;                    /* 0x106378a8 */
extern int g_iNumOpaqueVertices;                            /* 0x106378ac */
extern IDirect3DVertexBuffer8* g_pChromaVertexBuffer;       /* 0x106378b0 */
extern T3DTnLVertex* g_pChromaVertexBufferData;             /* 0x106378b4 */
extern bool g_bChromaVertexBufferLocked;                    /* 0x106378b8 */
extern int g_iNumChromaVertices;                            /* 0x106378bc */
extern IDirect3DVertexBuffer8* g_pWorldAlphaVertexBuffer;   /* 0x106378c0 */
extern T3DTnLVertex* g_pWorldAlphaVertexBufferData;         /* 0x106378c4 */
extern bool g_bWorldAlphaVertexBufferLocked;                /* 0x106378c8 */
extern int g_iNumWorldAlphaVertices;                        /* 0x106378cc */
extern int g_iNumChrAlphaVertices;                          /* 0x106378d4 */
extern _deferredTnLPoly_tag g_aOpaqueTnLPolys[5000];        /* 0x103d7ab0 */
extern _deferredTnLPoly_tag g_aChromaTnLPolys[5000];        /* 0x105d5de0 */
extern _deferredTnLPoly_tag g_aWorldAlphaTnLPolys[10000];   /* 0x10521330 */
extern int g_iNumDeferredOpaquePolys;                       /* 0x106378d8 */
extern int g_iNumDeferredChromaPolys;                       /* 0x106378dc */
extern int g_iNumDeferredWorldAlphaPolys;                   /* 0x106378e0 */
extern IDirect3DIndexBuffer8* g_pD3DIndexBuffer;            /* 0x106378e8 */
extern unsigned int g_iNumD3DIndices;                       /* 0x106378ec */
extern IDirect3DVertexBuffer8* g_pD3DVertexBuffer;          /* 0x106378f0 */
extern unsigned int g_iNumD3DVertices;                      /* 0x106378fc */
extern IDirect3DIndexBuffer8* g_pD3DTransIndexBuffer;       /* 0x10637900 */
extern unsigned int g_iNumD3DTransIndices;                  /* 0x10637904 */
extern IDirect3DVertexBuffer8* g_pD3DTransVertexBuffer;     /* 0x10637908 */
extern unsigned int g_iNumD3DTransVertices;                 /* 0x10637914 */
extern int g_bDoDetailNow;                  /* 0x10637918 */
extern int g_bDoSingleDetailNow;            /* 0x1063791c */
extern int g_bTintSecondLayer;              /* 0x10637920 */
extern float g_fCurrSingleDetailScale;      /* 0x10637924 */
extern T3DDetailPalette g_DetailPaletteInfo[16];            /* 0x10203808 */
extern int d3d_fog_enabled_mode;            /* 0x10637928 */
extern int g_iRTDTLAlphaRef;                /* 0x100f85d4: only points with more alpha are drawn of a texture with holes: 0xB0 at
                                               first, then 0x10 for a texture with flag 0x80, 0xC0 for others */
extern int iLastRef;                        /* 0x100f8758: _t3dRenderBuffer's own */
extern D3DTLVERTEX2 d3d_trans_point_vertex_table[5000];             /* 0x103eb3b8 */
extern D3DTLVERTEX2 d3d_opaque_line_vertex_table[5000];             /* 0x10478d60 */
extern D3DTLVERTEX2 d3d_additive_line_vertex_table[5000];           /* 0x1049fe60 */
extern D3DTLVERTEX2 d3d_opaque_point_vertex_table[5000];            /* 0x104c6f68 */
extern D3DTLVERTEX2 d3d_trans_line_vertex_table[5000];              /* 0x105aece0 */
extern D3DTLVERTEX2 d3d_additive_point_vertex_table[5000];          /* 0x105e9668 */
extern int g_nParticlesRendered;            /* 0x103cb834 */
extern int g_iNumPClouds;                   /* 0x103cc83c */
extern int g_iNumPCloudSprites;             /* 0x103cc840 */
extern int g_iNumPCloudsRendered;           /* 0x103cc844 */
extern int HInt;                            /* 0x10646830: t3dDoFPSOverlay shows it; nothing in the DLL sets it, so it is 0 */
extern int rainRed;                         /* 0x100f85b0 */
extern int rainGreen;                       /* 0x100f85b4 */
extern int rainBlue;                        /* 0x100f85b8 */
extern int g_iNumDeferredOverlays;          /* 0x10637ff0 */
extern int s_iNumDeferredText;              /* 0x10637ff4 */
extern T3DDeferredText s_aDeferredText[800];        /* 0x104f9be8 */
extern T3DDeferredPolygon deferred_polygon_table[15000];        /* 0x104124b8 */
extern T3DDeferredPolygon deferred_trans_polygon_table[15000];  /* 0x10548438 */
extern unsigned short d3d_vertex_index_table[60000];            /* 0x1061076c */
extern unsigned short d3d_trans_vertex_index_table[60000];      /* 0x10503e68 */
extern unsigned int deferred_polygon_count;          /* 0x103cce90 */
extern unsigned int d3d_trans_line_vertex_count;     /* 0x103cce94 */
extern unsigned int deferred_trans_polygon_count;    /* 0x103cce98 */
extern unsigned int d3d_render_vertex_index_count;   /* 0x103cce9c */
extern unsigned int d3d_vertex_index_count;          /* 0x103eb3b4 */
extern unsigned int d3d_additive_point_vertex_count; /* 0x10478d58 */
extern unsigned int d3d_trans_vertex_count;          /* 0x104c6f60 */
extern unsigned int d3d_additive_line_vertex_count;  /* 0x10521328 */
extern unsigned int d3d_opaque_line_vertex_count;    /* 0x10548430 */
extern unsigned int d3d_opaque_point_vertex_count;   /* 0x10548434 */
extern unsigned int d3d_trans_vertex_index_count;    /* 0x105aecd8 */
extern unsigned int d3d_vertex_count;                /* 0x105e9660 */
extern unsigned int d3d_trans_point_vertex_count;    /* 0x10610768 */

void _t3dRenderDeferred2DItems(int bFirst);          /* 0x1006b7f0 */
void convertFloatToInt(float x, int* to);            /* 0x1007be00; our name */
int t3dSelectTexture(T3D_tagBMINFO* texture);       /* 0x10064cd0 */
void t3dD3DEnableFog(int bEnable);                  /* 0x1006c1a0 */
int t3dDeferPoint(T3D_RENDERCONTEXT* context, T3D_XYZ* point, T3D_RGB* color, unsigned int flags);        /* 0x10065e60 */
int t3dClipLine(T3D_RENDERCONTEXT* context, T3D_XYZ* a, T3D_XYZ* b);       /* 0x10065720 */
int t3dRenderDeferredTriangleList(T3DDeferredPolygon* list);        /* 0x100680b0 */
int t3dRenderTransDeferredTriangleList(T3DDeferredPolygon* list);   /* 0x10069680 */
void _t3dInitTnLBuffers(void);                      /* 0x1006c700 */
void _t3dClearDeferred2DPrims(void);                /* 0x10040ff0 */
void _RenderD3DXMeshes(int kind);                   /* 0x10080370 */
void _t3dRenderBuffer(int kinds);                  /* 0x1006d820 */
void t3dRenderDeferredPolygons(void);               /* 0x10065070 */
void t3dRenderTransDeferredPolygons(void);          /* 0x10065180 */
void t3dRenderTranslDeferredPolygons(void);         /* 0x100652c0 */
int t3dReleaseCachedTexture(T3D_tagBMINFO* texture);   /* 0x10064f30 */
void _t3dRenderDeferred2DPrim(int index);           /* 0x10040ef0 */
void _t3dPrepareDeferredText(void);                 /* 0x1006b4a0 */
void _t3dRenderDeferredText(int index);             /* 0x1006b6f0 */
void _t3dRenderDeferredOverlay(int index);          /* 0x1006a820 */
int t3dDeferPolygon(T3D_RENDERCONTEXT* context, T3D_POLYGON* polygon, int count, T3D_RENDERINFO* renderInfo, unsigned int flags);     /* 0x10066740 */
/* the names of these are the Mac client's */
int _t3dLoadClipVertAWithXYZ(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_POLYGON* polygon);                           /* 0x10042280 */
int _t3dLoadClipVertAWithUV(T3D_RENDERCONTEXT* context, int count);                                                          /* 0x100422e0 */
int _t3dLoadClipVertAWithXYZUV(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_POLYGON* polygon, void* uv);               /* 0x10042330 */
int _t3dClipPolygonXYZUV(T3D_RENDERCONTEXT* context, int count, T3DPoint** points);                                          /* 0x100423a0 */
int _t3dClipPolygonXYZIRGB(T3D_RENDERCONTEXT* context, int count, T3DPoint** points);                                        /* 0x10042c10 */
int _t3dClipPolygonXYZUVIRGB(T3D_RENDERCONTEXT* context, int count, T3DPoint** points);                                      /* 0x10043030 */
/* 0x10044800 */
int _t3dLoadClipVertAWithXYZGouraud1RGB(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_XYZ* world, T3D_POLYGON* polygon, int r, int g, int b);
/* 0x10044bd0 */
int _t3dLoadClipVertAWithXYZGouraud2RGB(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_XYZ* world, T3D_POLYGON* polygon, int r, int g, int b);
int _t3dLoadClipVertAWithGouraud1RGB(T3D_RENDERCONTEXT* context, int count, T3D_XYZ* normal, int r, int g, int b);           /* 0x10044f80 */
int _t3dLoadClipVertAWithGouraud2RGB(T3D_RENDERCONTEXT* context, int count, int r, int g, int b, unsigned int flags);        /* 0x100452d0 */
int _t3dLoadClipVertAWithXYZUVGouraud1RGB(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_XYZ* world, T3D_POLYGON* polygon, void* uv, int r,
    int g, int b);                                                                                                           /* 0x10045810 */
int _t3dLoadClipVertAWithXYZUVGouraud2RGB(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_XYZ* world, T3D_POLYGON* polygon, void* uv, int r,
    int g, int b);                                                                                                           /* 0x10045be0 */
int _t3dLoadClipVertAWithUVGouraud1RGB(T3D_RENDERCONTEXT* context, int count, T3D_XYZ* normal, int r, int g, int b);         /* 0x10045fa0 */
int _t3dLoadClipVertAWithUVGouraud2RGB(T3D_RENDERCONTEXT* context, int count, int r, int g, int b, unsigned int flags);      /* 0x10046300 */
int _t3dCalculateVertexIntensityTorchGouraud1RGB(T3D_RENDERCONTEXT* context, T3DPoint* points, int count, T3D_XYZ* normal);          /* 0x10046850 */
int _t3dCalculateVertexIntensityTorchGouraud2RGB(T3D_RENDERCONTEXT* context, T3DPoint* points, int count);       /* 0x10046a00 */
int renderCollisionSphere(void* world, T3D_RENDERCONTEXT* context, T3D_XYZ* center, float radius);       /* 0x1006c1d0; our name */
int _t3dSetSpriteClipFlags(T3D_RENDERCONTEXT* context, float x, float y, float z, float radius);       /* 0x10047a60 */
T3D_FONT* t3dCreateFont(const char* name, int height, DWORD flags, int bGDI);       /* 0x1006af50 */
int t3dGetNumDPVSRegions(void);                     /* 0x1007daa0 */
int t3dGetNumDPVSActors(void);                      /* 0x1007dab0 */
int t3dGetNumDPVSObjectsVisible(void);              /* 0x1007dac0 */
const char* t3dGetDLLVersionString(void);           /* 0x100805a0 */
void t3dFreeMemory(void* memory);                   /* 0x100813a0 */
void* t3dAllocateMemory(unsigned int size);         /* 0x10081140 */
int t3dUndefineBMInfo(void* world, T3D_tagBMINFO** handle);   /* 0x10010680 */
void t3dOverlayClear(T3D_OVERLAY* overlay, COLORREF color);     /* 0x1006ad00 */
void t3dDeferTextW(const wchar_t* text, T3D_FONT* font, T3D_XYZ* point, D3DCOLOR color, DWORD flags);       /* 0x1006b230 */
}

void _t3dClearDeferredCachedText(void);             /* 0x10070e40 */
void _t3dClearDeferredCachedNameTagText(void);      /* 0x10070e50 */
void _t3dRenderDeferredTnLPolys(_deferredTnLPoly_tag* polygons, int unused);       /* 0x1006d6c0 */
void _t3dClearCached2DPrimSettings(void);           /* 0x10040ed0 */
void _t3dRenderDeferredCachedText(int index);       /* 0x10070ca0 */
void _t3dRenderDeferredCachedNameTagText(int index);        /* 0x10070d80 */
void _t3dSetDiscard(void);                          /* 0x10070e20 */
extern "C" void t3dDetachBMInfoFromCachedChain(T3D_tagBMINFO* texture); /* 0x10064fc0 */

/* the whole of t3dMarkTextureAsUsedThisFrame (0x10065030), expanded in t3dSelectTexture */
static __inline void mark_texture_as_used(T3D_tagBMINFO* texture)
{
    if (!texture->bUsed) {
        _t3dgGlobals.device.textureMemoryUsed += texture->imageDataSize;
        texture->bUsed = TRUE;
        texture->nextUsed = _t3dgGlobals.device.usedTextures;
        _t3dgGlobals.device.usedTextures = texture;
    }
}

/* t3dClearDeferred2DItems (0x1006bc30) without the name tags, expanded in t3dInitD3DBuffers and t3dReleaseD3DBuffers */
static __inline void clear_deferred_2d_items(void)
{
    int i;

    _t3dClearDeferred2DPrims();
    for (i = 0; i < s_iNumDeferredText; i++) {
        if (s_aDeferredText[i].text) {
            t3dFreeMemory(s_aDeferredText[i].text);
            s_aDeferredText[i].text = NULL;
        }
    }
    s_iNumDeferredText = 0;
    g_iNumDeferredOverlays = 0;
    _t3dClearDeferredCachedText();
    _t3dSetDiscard();
    g_iNumDeferred2DItems = 0;
}

/* the whole of t3dClearDeferred2DItems (0x1006bc30), expanded in _t3dRenderDeferred2DItems */
static __inline void clear_all_deferred_2d_items(void)
{
    int i;

    _t3dClearDeferred2DPrims();
    for (i = 0; i < s_iNumDeferredText; i++) {
        if (s_aDeferredText[i].text) {
            t3dFreeMemory(s_aDeferredText[i].text);
            s_aDeferredText[i].text = NULL;
        }
    }
    s_iNumDeferredText = 0;
    g_iNumDeferredOverlays = 0;
    _t3dClearDeferredCachedNameTagText();
    _t3dClearDeferredCachedText();
    _t3dSetDiscard();
    g_iNumDeferred2DItems = 0;
}

/* the whole of t3dDestroyFont (0x1006b130), expanded in t3dDestroyFPSOverlay; needs d3dfont.h */
#define DESTROY_FONT(font) \
    if (font) { \
        int i; \
\
        for (i = 0; i < 32; i++) { \
            if (paActiveFonts[i] == font) \
                break; \
        } \
        paActiveFonts[i] = NULL; \
        if (font->d3dFont && !font->bGDI) { \
            font->d3dFont->InvalidateDeviceObjects(); \
            font->d3dFont->DeleteDeviceObjects(); \
            delete font->d3dFont; \
            font->d3dFont = NULL; \
        } else { \
            DeleteObject(font->hFont); \
        } \
        t3dFreeMemory(font); \
    }

/* the whole of t3dAddDeferred2DItem (0x1006b7c0), expanded in the functions that use it */
static __inline void add_deferred_2d_item(int type, int index)
{
    if (g_iNumDeferred2DItems < 5000) {
        g_aDeferred2DItems[g_iNumDeferred2DItems].type = type;
        g_aDeferred2DItems[g_iNumDeferred2DItems].index = index;
        g_iNumDeferred2DItems++;
    }
}

/* the whole of t3dD3DEnableFog (0x1006c1a0), expanded in t3dSetFog */
static __inline void enable_fog(int bEnable)
{
    if (d3d_fog_enabled_mode != bEnable) {
        _t3dgGlobals.device.pD3DDevice8->SetRenderState(D3DRS_FOGENABLE, bEnable);
        d3d_fog_enabled_mode = bEnable;
    }
}

/* a color for a screen with 16 bits a point */
#define T3D_565(r, g, b) ((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3))      /* our names */
#define T3D_1555(r, g, b) ((((r) & 0xF8) << 7) | (((g) & 0xF8) << 2) | ((b) >> 3))

/* the whole of t3dClearBackBuffer (0x1006c4b0) and of t3dUpdateDisplay (0x1006bca0), expanded in t3dClearDisplayBuffers */
static __inline void clear_back_buffer(D3DVIEWPORT8* old)
{
    _t3dgGlobals.device.pD3DDevice8->GetViewport(old);
    _t3dgGlobals.device.pD3DDevice8->SetViewport(&_t3dgGlobals.device.viewport);
    if (_t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET | D3DCLEAR_ZBUFFER, 0xFF000000, 1.0f, 0))
        _t3dgGlobals.device.pD3DDevice8->Clear(0, NULL, D3DCLEAR_TARGET, 0xFF000000, 1.0f, 0);
    _t3dgGlobals.device.pD3DDevice8->SetViewport(old);
}

static __inline void update_display(void)
{
    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        _t3dgGlobals.device.swaps = 0;
        _t3dgGlobals.device.textureMemoryUsed = 0;
        if (!g_bRenderSceneCalled && g_iNumDeferred2DItems > 0) {
            _t3dgGlobals.device.pD3DDevice8->BeginScene();
            _t3dRenderDeferred2DItems(0);
            _t3dgGlobals.device.pD3DDevice8->EndScene();
        }
        if (_t3dgGlobals.device.pD3DDevice8->Present(NULL, NULL, NULL, NULL) == D3DERR_DEVICELOST)
            t3dSwitchD3DVideoMode();
        g_bRenderSceneCalled = 0;
        break;
    }
}

/* the whole of t3dOverlayLock (0x1006aca0) and t3dOverlayUnlock (0x1006ace0), expanded in t3dOverlayClear */
static __inline void overlay_lock(T3D_OVERLAY* overlay, void** bits, int* pitch)
{
    D3DLOCKED_RECT locked;

    if (overlay->texture) {
        overlay->texture->LockRect(0, &locked, NULL, 0);
        *bits = locked.pBits;
        *pitch = locked.Pitch;
    }
}

static __inline void overlay_unlock(T3D_OVERLAY* overlay)
{
    if (overlay->texture)
        overlay->texture->UnlockRect(0);
}

#define RELEASE(p) if (p) { (p)->Release(); (p) = NULL; }       /* our name */
#endif
