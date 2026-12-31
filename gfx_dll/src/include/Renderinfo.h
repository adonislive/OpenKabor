/* Renderinfo.h -- how a surface is drawn: a record that several modules share. Its name is as in the Mac and PPC
   clients' symbols; the header's own name is ours. */
#ifndef RENDERINFO_H
#define RENDERINFO_H

#include "T3dxyz.h"
#include "T3drgb.h"

struct _T3D_OBJECT;                         /* Object.h's */

/* A render method, bit by bit. The words in capitals are those of the text world files (t3dScanAsciiGetToken 0x10030500, cases 334 to 470);
   what is marked "from the code" has no word there and is read from the functions that draw.
     0x00000003  all bits 0: TRANSPARENT, not drawn; 2: WIREFRAME; 3: SOLIDFILL and all with a texture. With 2 in the user's method 0 the scene
                 is drawn as lines (t3dRenderPartialScene 0x1005fa20). Solid faces with 2 that s3dProcessDMSpriteInD3DScreenSpace 0x10053b00
                 or 0x10053fb0 puts on the lists are not drawn: t3dRenderDeferredTriangleList 0x100680b0 leaves them out for their flag 1
     0x0000001C  the light its points have to begin with: 0 ZEROINTENSITY (none: black), 4 full (from the code), 8 CONSTANT (constantIntensity),
                 0x10 AMBIENT (the region's), 0x14 SCALEDAMBIENT (the region's times ambientScaler). Only t3dDeferPolygon 0x10066740 goes by it
     0x00000060  0x40 GOURAUD1, 0x60 GOURAUD2: the point lights shine on it, reckoned for each point: with one normal for the whole polygon, or
                 with each point's own. t3dDeferPolygon lets them shine on a polygon without 0x40 too
     0x00000080  TRANS: a texture with holes
     0x0000FF00  the texture: 0x100 to 0x500 TEXTURE1 to TEXTURE5; 0: none
     0x000F0000  with 0x1000000: how much it covers, in sixteenths; one more than the number with 0x100000 (from the code)
     0x00100000  with 0x1000000: added to the picture (from the code)
     0x00200000  the directional lights shine on it (from the code)
     0x01000000  can be seen through (from the code)
     0x40000000  its points have their colors already (from the code)
     0x80000000  USERDEFINED: the rest is a place in the user's own list (userDefinedRenderMethods) */

typedef struct T3D_RENDERINFO {             /* 0x50 bytes: how a surface is drawn (the Mac's RescaleUVs and AddToRenderList take one). The
                                               names are those of the t3dGet3DSpritePolygon... exports. */
    int type;                               /* 0x00 always 0x37 */
    unsigned int renderMethod;              /* 0x04 its bits: above */
    float constantIntensity;                /* 0x08 */
    float ambientScaler;                    /* 0x0C */
    unsigned int flags;                     /* 0x10 1: it has a tint, with kind 1 to 3 */
    T3D_RGB color;                          /* 0x14 the tint */
    unsigned char kind;                     /* 0x18 0: by the render method, 1: solid, 2: see-through, 3: added to the picture */
    unsigned char alpha;                    /* 0x19 how much it covers, 0 to 255, with kind 2 and 3 */
    unsigned char pen;                      /* 0x1A a color of the palette, by its place there (PEN in a text world file) */
    char pad_1B;
    struct _T3D_OBJECT* simpleSprite;       /* 0x1C the texture, or 0 */
    T3D_XYZ uvOrigin;                       /* 0x20 */
    T3D_XYZ uAxis;                          /* 0x2C */
    T3D_XYZ vAxis;                          /* 0x38 */
    float* uvList;                          /* 0x44 u and v for each vertex, or 0 */
    int field_48;                           /* 0x48 s3dProcessDMSprite 0x10050e20 copies a material's field_28 here and nothing reads it;
                                               no use found in the clients either */
    int twoSided;                           /* 0x4C */
} T3D_RENDERINFO;

#endif
