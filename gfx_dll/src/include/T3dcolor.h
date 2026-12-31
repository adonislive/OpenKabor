/* T3dcolor.h -- a light's color. The struct's name is the Mac and PPC clients' (s3dCulledPointLightSourceEffect_C and the two
   functions for directional lights take it); that a light definition's colors are the same struct is by use. */
#ifndef T3DCOLOR_H
#define T3DCOLOR_H

typedef struct T3D_COLOR {
    float red, green, blue;                 /* 0x00 0x04 0x08 */
} T3D_COLOR;

#endif
