/* T3dbminfo.h -- the texture, and the finer textures that can be drawn over one. In a header of its own because Dib.h has an inline
   function that every C++ file with Dib.h makes a copy of. */
#ifndef T3DBMINFO_H
#define T3DBMINFO_H

#include <windows.h>

/* A bitmap: the picture a texture is made from, and that texture on the card. The struct's name is the Mac and PPC clients'
   (CDisplay::DoPoly takes it); imageData, imageDataSize, width, height and depth are named by the functions t3dGetBMInfo..., the
   other fields by us. */
typedef struct T3D_tagBMINFO {
    int type;                                   /* 0x00 always 0x1b */
    int number;                                 /* 0x04 its place in the world's list */
    char* tag;                                  /* 0x08 */
    unsigned int flags;                         /* 0x0C 1: in the dictionary, 0x20: in memory the caller gave, 0x80: another limit in the
                                                   test of its transparent points, 0x80000000: with smaller levels made on the card */
    int shareCount;                             /* 0x10 how many use it */
    void* imageData;                            /* 0x14 the picture; the whole file while it is loaded */
    unsigned int imageDataSize;                 /* 0x18 in bytes; once the texture is made, that of its first level */
    unsigned int width, height;                 /* 0x1C */
    unsigned int textureWidth, textureHeight;   /* 0x24 those of the texture on the card */
    unsigned int extraLevels;                   /* 0x2C how many levels after the first; only ever set to 0 */
    int depth;                                  /* 0x30 bits for each pixel; 0x29, 0x2B, 0x2D: DXT1, DXT3, DXT5; 0x28: a file of another
                                                   kind in a pack, 99: a file outside a pack */
    struct FastFilePack* packFile;              /* 0x34 */
    char* fileName;                             /* 0x38 a list of them (char**) when extraLevels is not 0, which it never is */
    RGBQUAD* palette;                           /* 0x3C */
    void* field_40;                             /* 0x40 goes with being in the device's list of textures on the card: only set
                                                   to 0, when it is made or leaves that list (0x10064f30, 0x10064f70); in the
                                                   Mac and PPC clients the same */
    struct IDirect3DTexture8* texture;          /* 0x44 */
    struct IDirect3DTexture8** textures;        /* 0x48 six instead of the one, for a picture too big for the card */
    struct T3DDeferredPolygon* polygons;        /* 0x4C lists of what is drawn with it in this frame (T3ddev.h) */
    struct T3DDeferredPolygon* transPolygons;   /* 0x50 */
    struct T3DDeferredPolygon* translPolygons;  /* 0x54 */
    struct _deferredTnLPoly_tag* opaquePolys;   /* 0x58 lists of what the card transforms and lights itself */
    struct _deferredTnLPoly_tag* chromaPolys;   /* 0x5C */
    struct _deferredTnLPoly_tag* alphaPolys;    /* 0x60 */
    void* field_64;                             /* 0x64 by its place a fourth such list; only ever set to 0, at the end of each
                                                   frame with the three (0x10064c80); in the Mac and PPC clients the same */
    struct T3D_tagBMINFO* nextUsed;             /* 0x68 the textures used in this frame */
    int bCached;                                /* 0x6C in the device's list of textures on the card. Only cleared: nothing here sets it to 1 */
    struct T3D_tagBMINFO* previous;             /* 0x70 its neighbours in that list */
    struct T3D_tagBMINFO* next;                 /* 0x74 */
    int bUsed;                                  /* 0x78 in this frame */
    int paletteColorCount;                      /* 0x7C */
    int detailType;                             /* 0x80 how the two go together (t3dSelectTexture 0x10064cd0): 1: this is one of a detail
                                                   palette, 2: detail is a second texture over it, 3: detail is a finer one */
    struct T3D_tagBMINFO* detail;               /* 0x84 the detail texture; for one of a detail palette, the texture it is drawn over */
    unsigned int detailScale;                   /* 0x88 how often it repeats */
    int bTintDetail;                            /* 0x8C the second texture gets the tint (t3dSelectTexture) */
    int bDetailPalette;                         /* 0x90 it has one of g_DetailPaletteInfo */
    int detailPalette;                          /* 0x94 which, or -1 */
} T3D_tagBMINFO;

typedef struct T3DDetail {                  /* a finer texture that is drawn over another, 0x4C; our name */
    char name[0x40];                        /* 0x00 its file */
    int scale;                              /* 0x40 how often it repeats; the drawing code takes it times 18 */
    int field_44;                           /* 0x44 the third part of its line (0x1000edd0), a number that no function uses, in the Mac client
                                               either; 0 to 5 in the game's world files, also different ones for the same texture */
    T3D_tagBMINFO* texture;                 /* 0x48 */
} T3DDetail;

typedef struct T3DDetailPalette {           /* the finer textures one texture chooses from, 0x514; our name */
    char name[0x40];                        /* 0x00 of the file its map is in */
    unsigned int count;                     /* 0x40 */
    T3DDetail details[16];                  /* 0x44 */
    int width, height;                      /* 0x504 of the map */
    unsigned char* map;                     /* 0x50C which of them is drawn where */
    T3D_tagBMINFO* texture;                 /* 0x510 the texture they are drawn over */
} T3DDetailPalette;

#endif
